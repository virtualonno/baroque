/*
 * Monitor brightness calibration overlay: script VM, cooperative task
 * scheduler, auto/manual calibration flows, visual tasks, and RTC-seeded RNG.
 */

#include "saturn/types.h"
#include "saturn/sh2.h"
#include "saturn/vdp1.h"
#include "saturn/vdp2.h"
#include "saturn/scl.h"
#include "saturn/smpc.h"
#include "baroque/sys.h"
#include "baroque/bright.h"
#include "bright_models.inc"

/* Script VM opcodes */
#define BRIGHT_OP_CALL      0UL
#define BRIGHT_OP_JUMP      1UL
#define BRIGHT_OP_BRANCH    2UL
#define BRIGHT_OP_CALL_WAIT 3UL
#define BRIGHT_OP_END       4UL

/* Forward declarations for internal functions */
static void bright_vblank_in(void);
static void script_init(void);
static void script_update(void);
static void script_op_call(void);
static void script_op_jump(void);
static void script_op_branch(void);
static void script_op_call_wait(void);
static void script_op_end(void);
static void task_update_all(void);
static BrightTask *task_spawn(void (*update)(BrightTask *task));
static void task_kill(BrightTask *task);
static void task_clear_all(void);
static void start_fade_in(void);
static void task_fade_in(BrightTask *task);
static void start_fade_out(void);
static void task_fade_out(BrightTask *task);
static void apply_brightness(void);
static void draw_main_menu(void);
static void start_main_menu_input(void);
static void task_main_menu_input(BrightTask *task);
static void init_auto_calib(void);
static void draw_auto_calib_text(void);
static void start_auto_calib_input(void);
static void auto_calib_step(Uint16 choice);
static void task_auto_calib_input(BrightTask *task);
static void init_manual_calib(void);
static void start_manual_calib_input(void);
static void task_manual_calib_input(BrightTask *task);
static void draw_confirm_menu(void);
static void start_confirm_input(void);
static void task_confirm_input(BrightTask *task);
static void start_target_quad(void);
static void task_draw_target_quad(BrightTask *task);
static void start_slider_bar(void);
static void task_draw_slider_bar(BrightTask *task);
static void start_corridor_scene(void);
static void task_draw_corridor_scene(BrightTask *task);
static void start_brightness_digits(void);
static void task_draw_brightness_digits(BrightTask *task);
static void rng_seed_from_rtc(void);
static Uint32 rng_next(void);

/* Initialized data tables and sprite quads */

static LoadListEntry s_load_list[6] = {
    { 3U,            1U, BRIGHT_ASSET_U8(0x0000UL) },
    { 4U,            0U, BRIGHT_ASSET_U8(0x42E0UL) },
    { 129U,          0U, (Uint8 *)BAROQUE_LWRAM_PALETTE },
    { 88U,           0U, (Uint8 *)BAROQUE_LWRAM_FONT_2BPP },
    { 19U,           0U, (Uint8 *)BAROQUE_LWRAM_UNPACK_BUF },
    { LOAD_LIST_END, 0U, NULL }
};

static ScriptOpHandler s_script_ops[5] = {
    script_op_call,
    script_op_jump,
    script_op_branch,
    script_op_call_wait,
    script_op_end
};

/* UI slider and brightness readout sprite quads */
static Quad2S s_quad_bar_bg = {
    { {  68, 176 }, {  75, 176 }, {  75, 191 }, {  68, 191 } }
};

static Quad2S s_quad_bar_fill = {
    { {  76, 176 }, {  76, 176 }, {  76, 191 }, {  76, 191 } }
};

static Quad2S s_quad_bar_knob = {
    { {  76, 176 }, {  83, 176 }, {  83, 191 }, {  76, 191 } }
};

static Quad2S s_quad_bar_tick = {
    { { 173, 190 }, { 180, 190 }, { 180, 197 }, { 173, 197 } }
};

static Quad2S s_quad_digit_sign = {
    { { 152, 200 }, { 159, 200 }, { 159, 207 }, { 152, 207 } }
};

static Quad2S s_quad_digit_0 = {
    { { 160, 200 }, { 167, 200 }, { 167, 207 }, { 160, 207 } }
};

static Quad2S s_quad_digit_dot = {
    { { 168, 200 }, { 175, 200 }, { 175, 207 }, { 168, 207 } }
};

static Quad2S s_quad_digit_1 = {
    { { 176, 200 }, { 183, 200 }, { 183, 207 }, { 176, 207 } }
};

static Quad2S s_quad_digit_2 = {
    { { 184, 200 }, { 191, 200 }, { 191, 207 }, { 184, 207 } }
};

static BrightSprColor s_spr_color_bar[4] = {
    { 0xC210U, { 0U, 0U, 0U } },
    { 0xC210U, { 0U, 0U, 0U } },
    { 0xC210U, { 0U, 0U, 0U } },
    { 0xC210U, { 0U, 0U, 0U } }
};

static BrightSprColor s_spr_color_num[4] = {
    { 0xB18CU, { 0U, 0U, 0U } },
    { 0xB18CU, { 0U, 0U, 0U } },
    { 0xB18CU, { 0U, 0U, 0U } },
    { 0xB18CU, { 0U, 0U, 0U } }
};

/* 3D target and camera vectors */
static Vec3Fx s_target_scale = { 0x00010000L, 0x00010000L, 0x00010000L };
static Vec3Fx s_target_pos   = { 0x00000000L, (Fixed32)0xFFC00000L, 0x02800000L };
static Vec3Fx s_cam_pos      = { 0x00000000L, 0x00330000L, 0x00000000L };
static Vec3Fx s_cam_target   = { 0x00000000L, 0x00000000L, 0x00000000L };

/* Zero-initialized overlay state; declared early so s_bright_script can bind selectors. */

static BrightTask      s_tasks[BRIGHT_MAX_TASKS];
static PadState        s_pad;
static Uint16          s_script_wait;
static Uint16          s_script_yield;
static Uint16          s_exit_flag;
static Uint16          s_main_menu_sel;
static Uint16          s_sub_sel;
static Uint16          s_auto_steps_left;
static Uint32         *s_script_pc;
static Uint32          s_rng_state;
static Uint32          s_saved_brightness;
static Uint32          s_calib_lo;
static Uint32          s_cur_brightness;
static Uint32          s_calib_hi;
static Uint16          s_target_side;
static Uint16          s_repeat_timer;
static BaroqueWorkRam *s_work_ram;

/* Calibration flow bytecode program */
static Uint32 s_bright_script[102] = {
    /* [0] Main menu */
    BRIGHT_OP_CALL,      (Uint32)draw_main_menu,
    BRIGHT_OP_CALL_WAIT, (Uint32)start_fade_in,
    BRIGHT_OP_CALL_WAIT, (Uint32)start_main_menu_input,
    BRIGHT_OP_CALL_WAIT, (Uint32)start_fade_out,
    BRIGHT_OP_CALL,      (Uint32)task_clear_all,
    BRIGHT_OP_BRANCH,    (Uint32)&s_main_menu_sel,
        (Uint32)&s_bright_script[15],
        (Uint32)&s_bright_script[56],
        (Uint32)&s_bright_script[101],

    /* [15] Auto calibration setup */
    BRIGHT_OP_CALL,      (Uint32)init_auto_calib,
    BRIGHT_OP_CALL,      (Uint32)apply_brightness,
    BRIGHT_OP_CALL,      (Uint32)draw_auto_calib_text,
    BRIGHT_OP_JUMP,      (Uint32)&s_bright_script[23],

    /* [23] Auto calibration step loop */
    BRIGHT_OP_CALL,      (Uint32)start_target_quad,
    BRIGHT_OP_CALL_WAIT, (Uint32)start_fade_in,
    BRIGHT_OP_CALL_WAIT, (Uint32)start_auto_calib_input,
    BRIGHT_OP_CALL_WAIT, (Uint32)start_fade_out,
    BRIGHT_OP_CALL,      (Uint32)task_clear_all,
    BRIGHT_OP_CALL,      (Uint32)apply_brightness,
    BRIGHT_OP_BRANCH,    (Uint32)&s_sub_sel,
        (Uint32)&s_bright_script[40],
        (Uint32)&s_bright_script[23],
        (Uint32)&s_bright_script[0],

    /* [40] Auto calibration confirm */
    BRIGHT_OP_CALL,      (Uint32)draw_confirm_menu,
    BRIGHT_OP_CALL,      (Uint32)start_corridor_scene,
    BRIGHT_OP_CALL_WAIT, (Uint32)start_fade_in,
    BRIGHT_OP_CALL_WAIT, (Uint32)start_confirm_input,
    BRIGHT_OP_CALL_WAIT, (Uint32)start_fade_out,
    BRIGHT_OP_CALL,      (Uint32)task_clear_all,
    BRIGHT_OP_BRANCH,    (Uint32)&s_sub_sel,
        (Uint32)&s_bright_script[0],
        (Uint32)&s_bright_script[96],

    /* [56] Manual calibration flow */
    BRIGHT_OP_CALL,      (Uint32)init_manual_calib,
    BRIGHT_OP_CALL,      (Uint32)start_corridor_scene,
    BRIGHT_OP_CALL,      (Uint32)start_slider_bar,
    BRIGHT_OP_CALL,      (Uint32)start_brightness_digits,
    BRIGHT_OP_CALL,      (Uint32)apply_brightness,
    BRIGHT_OP_CALL_WAIT, (Uint32)start_fade_in,
    BRIGHT_OP_CALL_WAIT, (Uint32)start_manual_calib_input,
    BRIGHT_OP_BRANCH,    (Uint32)&s_sub_sel,
        (Uint32)&s_bright_script[80],
        (Uint32)&s_bright_script[74],

    /* [74] Manual cancel -> return to main menu */
    BRIGHT_OP_CALL_WAIT, (Uint32)start_fade_out,
    BRIGHT_OP_CALL,      (Uint32)task_clear_all,
    BRIGHT_OP_JUMP,      (Uint32)&s_bright_script[0],

    /* [80] Manual confirm */
    BRIGHT_OP_CALL,      (Uint32)task_clear_all,
    BRIGHT_OP_CALL,      (Uint32)draw_confirm_menu,
    BRIGHT_OP_CALL,      (Uint32)start_corridor_scene,
    BRIGHT_OP_CALL_WAIT, (Uint32)start_confirm_input,
    BRIGHT_OP_CALL_WAIT, (Uint32)start_fade_out,
    BRIGHT_OP_CALL,      (Uint32)task_clear_all,
    BRIGHT_OP_BRANCH,    (Uint32)&s_sub_sel,
        (Uint32)&s_bright_script[0],
        (Uint32)&s_bright_script[96],

    /* [96] Retry current calibration mode */
    BRIGHT_OP_BRANCH,    (Uint32)&s_main_menu_sel,
        (Uint32)&s_bright_script[15],
        (Uint32)&s_bright_script[56],
        (Uint32)&s_bright_script[101],

    /* [101] Exit applet */
    BRIGHT_OP_END
};

void bright_main(void)
{
    SclConfig scl_cfg;
    Uint16 i;

    /* Reset Saturn video/DMA/input hardware and stage calibration assets into LWRAM. */
    s_work_ram = (BaroqueWorkRam *)BAROQUE_WORK_RAM_ADDR;
    sh2_set_imask(0);

    DMA_ScuInit();
    INT_InitScu();
    SCL_Vdp2Init();
    SCL_SetDisplayMode(SCL_NON_INTER, SCL_224LINE, SCL_NORMAL_B);
    SPR_Initial();
    SPR_InitSlaveSH();
    SPR_2Initial();
    SPR_2SetTvMode(0, 0, 0, 351, 223);
    aaa_init_3d_system();
    PER_InitPeripherals();
    aaa_load_file_list(s_load_list);
    CSH_Init();
    INT_SetScuFunc(bright_vblank_in, 0, 2);

    /* Upload VDP1 sprite patterns: 0..1 target quads, 2..5 slider bar, 10..22 digits, 30+ corridor textures. */
    SPR_2SetChar(0U, BRIGHT_ASSET_CONST(0x0000UL), 8U, 128U, 128U);
    SPR_2SetChar(1U, BRIGHT_ASSET_CONST(0x2000UL), 8U, 128U, 128U);
    SPR_2SetPalette(0U, BRIGHT_ASSET_PAL(0x4000UL), 1U);

    SPR_2SetChar(2U, BRIGHT_ASSET_CONST(0x4020UL), 8U, 8U, 16U);
    SPR_2SetChar(3U, BRIGHT_ASSET_CONST(0x4060UL), 8U, 8U, 16U);
    SPR_2SetChar(4U, BRIGHT_ASSET_CONST(0x40A0UL), 8U, 8U, 16U);
    SPR_2SetChar(5U, BRIGHT_ASSET_CONST(0x40E0UL), 8U, 8U, 8U);
    SPR_2SetPalette(1U, BRIGHT_ASSET_PAL(0x4100UL), 1U);

    SPR_2SetChar(10U, BRIGHT_ASSET_CONST(0x4120UL), 8U, 8U, 8U);
    SPR_2SetChar(11U, BRIGHT_ASSET_CONST(0x4140UL), 8U, 8U, 8U);
    SPR_2SetChar(12U, BRIGHT_ASSET_CONST(0x4160UL), 8U, 8U, 8U);
    SPR_2SetChar(13U, BRIGHT_ASSET_CONST(0x4180UL), 8U, 8U, 8U);
    SPR_2SetChar(14U, BRIGHT_ASSET_CONST(0x41A0UL), 8U, 8U, 8U);
    SPR_2SetChar(15U, BRIGHT_ASSET_CONST(0x41C0UL), 8U, 8U, 8U);
    SPR_2SetChar(16U, BRIGHT_ASSET_CONST(0x41E0UL), 8U, 8U, 8U);
    SPR_2SetChar(17U, BRIGHT_ASSET_CONST(0x4200UL), 8U, 8U, 8U);
    SPR_2SetChar(18U, BRIGHT_ASSET_CONST(0x4220UL), 8U, 8U, 8U);
    SPR_2SetChar(19U, BRIGHT_ASSET_CONST(0x4240UL), 8U, 8U, 8U);
    SPR_2SetChar(20U, BRIGHT_ASSET_CONST(0x4260UL), 8U, 8U, 8U);
    SPR_2SetChar(21U, BRIGHT_ASSET_CONST(0x4280UL), 8U, 8U, 8U);
    SPR_2SetChar(22U, BRIGHT_ASSET_CONST(0x42A0UL), 8U, 8U, 8U);
    SPR_2SetPalette(2U, BRIGHT_ASSET_PAL(0x42C0UL), 1U);

    for (i = 0U; i < g_bright_tex_header.tex_count; i++) {
        SPR_2SetChar((Uint16)(i + 30U),
                     (const Uint8 *)(BAROQUE_LWRAM_UNPACK_BUF + g_bright_tex_entries[i].offset),
                     8U,
                     g_bright_tex_entries[i].width,
                     g_bright_tex_entries[i].height);
    }

    SPR_2SetPalette(30U,
                    (const Rgb15 *)(BAROQUE_LWRAM_UNPACK_BUF + g_bright_tex_header.palette_offset),
                    g_bright_tex_header.palette_count);

    /* Configure 352x224 3D frustum, fog depth, and VDP2 NBG0 text plane starting faded to black. */
    aaa_set_screen_center(176, 112);
    aaa_set_clip_x(-176, 175);
    aaa_set_clip_y(-112, 111);
    aaa_set_proj_scale_x((Fixed32)0xFFF735C3L, (Fixed32)0x0008CA3DL);
    aaa_set_proj_scale_y((Fixed32)0xFFFA0000L, (Fixed32)0x00060000L);
    aaa_set_camera_offset(0, 0, (Fixed32)0xFFECF28DL);
    aaa_set_shading_mode(0);
    aaa_set_z_range(0, 0x02800000L);
    aaa_set_fog_depth(0x02800000L, 3);
    aaa_set_light_pos(0, (Fixed32)0xFFCD0000L, 0);
    aaa_set_camera_rot(0, 0, 0);
    aaa_set_camera_vectors(0, &s_cam_target, &s_cam_pos);

    SCL_SetColRamMode(0);
    SCL_SetColRam(0, (const Rgb15 *)BAROQUE_LWRAM_PALETTE, 16, 1);
    SCL_SetBack(0, 0);

    SCL_InitConfigTb(&scl_cfg);
    scl_cfg.dispenbl = 1U;
    scl_cfg.platesize = 0U;
    scl_cfg.bmpsize = 1U;
    scl_cfg.coltype = 1U;
    scl_cfg.datatype = 0U;
    for (i = 0U; i < 4U; i++) {
        scl_cfg.plate_addr[i] = VDP2_VRAM_B0;
    }
    SCL_SetConfig(SCL_NBG0, &scl_cfg);
    SCL_SetPosition(SCL_NBG0, 0, 0);
    SCL_SetPriority(SCL_NBG0, 7U);
    SCL_DisableColMix(SCL_NBG0 | SCL_NBG1 | SCL_NBG2);
    SCL_SetColOffsetA(0xFF00U, 0xFF00U, 0xFF00U);
    SCL_SetColOffset(SCL_NBG0 | SCL_SP0, 0U);

    text_init();
    SCL_SetCycleTable();
    text_clear_rect(0U, 0U, 63U, 63U);
    text_reset_glyph_cursor(0U);
    SCL_SetPosition(SCL_NBG0, 0, 0);
    SCL_DisplayFrame();

    rng_seed_from_rtc();
    task_clear_all();
    script_init();

    s_main_menu_sel = BRIGHT_MENU_AUTO;
    s_sub_sel = BRIGHT_SUB_ACCEPT;
    s_exit_flag = 0U;
    /* Scale saved Q16 brightness into integer 23..223 calibration units (midpoint 123). */
    s_saved_brightness = s_cur_brightness =
        (Uint32)((MTH_Mul(s_work_ram->brightness, 0x00640000L) + 0x00008000L) & 0xFFFF0000UL);
    s_calib_lo = BRIGHT_VAL_MIN;
    s_calib_hi = BRIGHT_VAL_MAX;
    s_work_ram->status = 4U;
    g_aaa_vblank_flag = 0U;
    PER_IntInit(0x00008003UL);

    while (s_exit_flag == 0U) {
        PER_WaitVblank();
        aaa_sound_update(0x0000FFFFUL);
        PER_DecodePad(PER_GetRawPad(g_aaa_pad_work, 0), &s_pad);

        /* Fold 3D Control Pad analog stick directions into the D-pad bitmask. */
        if (s_pad.pad_id == PER_ID_DIGITAL || s_pad.pad_id == PER_ID_ANALOG) {
            if (s_pad.pad_id == PER_ID_ANALOG) {
                s_pad.held = ((s_pad.analog_dir_held << 12) & ~0x0FFF) | (s_pad.held & 0x0FFF);
                s_pad.trigger = ((s_pad.analog_dir_trig << 12) & ~0x0FFF) | (s_pad.trigger & 0x0FFF);
                s_pad.release = ((s_pad.analog_dir_rel << 12) & ~0x0FFF) | (s_pad.release & 0x0FFF);
            }
        } else {
            s_pad.held = s_pad.trigger = s_pad.release = 0U;
        }

        SPR_2OpenCommand();
        SPR_2SysClip(255, 351, 223);
        SPR_2UserClip(254, 0, 0, 351, 223);
        SPR_2LocalCoord(253, 176, 112);

        script_update();
        aaa_begin_3d_frame();
        task_update_all();
        aaa_end_3d_frame();
        SPR_2CloseCommand();

        /* A+B+C held with Start triggers soft reset back to the movie/title overlay. */
        if ((s_pad.held & 0x0700U) == 0x0700U && (s_pad.trigger & 0x0800U)) {
            s_exit_flag = 1U;
            SCL_SetFrameInterval();
            PER_WaitVblank();
            s_work_ram->status = 2U;
        }
    }

    /* Persist brightness back to Q16 (1/100 scale = 0x028F) and return to movie/title overlay. */
    g_aaa_vblank_flag = 1U;
    *(Uint16 *)BAROQUE_OVERLAY_SEL_ADDR = BAROQUE_OVERLAY_CPK;
    s_work_ram->brightness = MTH_Mul((Fixed32)s_saved_brightness, 0x028FL);
    aaa_shutdown_overlay();
    sh2_set_imask(15);
}

static void bright_vblank_in(void)
{
    CSH_Init();
    SCL_VblankStart();
}

static void script_init(void)
{
    s_script_wait = 0U;
    s_script_yield = 0U;
    s_script_pc = s_bright_script;
}

static void script_update(void)
{
    Uint32 op;

    if (s_script_wait == 0U) {
        while (s_script_yield == 0U) {
            op = *s_script_pc;
            s_script_pc++;
            s_script_ops[op]();
        }
        s_script_yield = 0U;
    }
}

static void script_op_call(void)
{
    void (*fn)(void);

    fn = (void (*)(void))*s_script_pc;
    s_script_pc++;
    fn();
}

static void script_op_jump(void)
{
    s_script_pc = (Uint32 *)*s_script_pc;
}

static void script_op_branch(void)
{
    Uint16 *sel;

    sel = (Uint16 *)*s_script_pc;
    s_script_pc++;
    s_script_pc = (Uint32 *)s_script_pc[*sel];
}

static void script_op_call_wait(void)
{
    void (*fn)(void);

    fn = (void (*)(void))*s_script_pc;
    s_script_pc++;
    fn();
    s_script_wait = 1U;
    s_script_yield = 1U;
}

static void script_op_end(void)
{
    s_script_wait = 1U;
    s_script_yield = 1U;
    s_exit_flag = 1U;
}

static void task_update_all(void)
{
    BrightTask *task;
    Uint16 i;

    task = s_tasks;
    for (i = BRIGHT_MAX_TASKS; i != 0U; i--) {
        if (task->update != (void (*)(BrightTask *))0) {
            task->update(task);
        }
        task++;
    }
}

static BrightTask *task_spawn(void (*update)(BrightTask *task))
{
    BrightTask *task;
    Uint16 i;

    task = s_tasks;
    for (i = BRIGHT_MAX_TASKS; i != 0U; i--) {
        if (task->update == (void (*)(BrightTask *))0) {
            task->update = update;
            return task;
        }
        task++;
    }
    return (BrightTask *)0;
}

static void task_kill(BrightTask *task)
{
    task->update = (void (*)(BrightTask *))0;
}

static void task_clear_all(void)
{
    BrightTask *task;
    Uint16 i;

    task = s_tasks;
    for (i = BRIGHT_MAX_TASKS; i != 0U; i--) {
        task_kill(task);
        task++;
    }
}

static void start_fade_in(void)
{
    BrightTask *task;

    task = task_spawn(task_fade_in);
    task->fade_level = -256;
    SCL_SetColOffsetA(0xFF00U, 0xFF00U, 0xFF00U);
    SCL_SetColOffset(SCL_NBG0 | SCL_SP0, 0U);
}

static void task_fade_in(BrightTask *task)
{
    task->fade_level += 16;
    if ((task->fade_level & 0xFF) != 0) {
        SCL_SetColOffsetA((Uint16)task->fade_level,
                          (Uint16)task->fade_level,
                          (Uint16)task->fade_level);
    } else {
        s_script_wait = 0U;
        task_kill(task);
    }
}

static void start_fade_out(void)
{
    BrightTask *task;

    task = task_spawn(task_fade_out);
    task->fade_level = 0;
    SCL_SetColOffsetA(0U, 0U, 0U);
    SCL_SetColOffset(SCL_NBG0 | SCL_SP0, 0U);
}

static void task_fade_out(BrightTask *task)
{
    task->fade_level -= 16;
    if ((task->fade_level & 0xFF) != 0) {
        SCL_SetColOffsetA((Uint16)task->fade_level,
                          (Uint16)task->fade_level,
                          (Uint16)task->fade_level);
    } else {
        s_script_wait = 0U;
        task_kill(task);
    }
}

static void apply_brightness(void)
{
    Fixed32 scale;

    scale = MTH_Mul((Fixed32)s_cur_brightness, 0x028FL);
    aaa_set_brightness_curve(scale, scale, scale, 0x00012666L, 0, 76, 0x00800000L);
    s_script_yield = 1U;
}

static void draw_main_menu(void)
{
    Uint16 auto_attr;
    Uint16 manual_attr;
    Uint16 exit_attr;
    Uint8 *desc;

    text_clear_rect(0U, 0U, 63U, 63U);
    text_reset_glyph_cursor(0U);

    exit_attr = 0U;
    manual_attr = 0U;
    auto_attr = 0U;
    desc = BRIGHT_STR_DESC_AUTO;

    switch (s_main_menu_sel) {
    case BRIGHT_MENU_AUTO:
        auto_attr = 0x1000U;
        break;
    case BRIGHT_MENU_MANUAL:
        manual_attr = 0x1000U;
        desc = BRIGHT_STR_DESC_MANUAL;
        break;
    case BRIGHT_MENU_EXIT:
        exit_attr = 0x1000U;
        desc = BRIGHT_STR_DESC_EXIT;
        break;
    }

    text_draw_string(BRIGHT_STR_TITLE, 14U, 2U, 0U, 0U);
    text_draw_string(BRIGHT_STR_OPT_AUTO, 17U, 6U, auto_attr, 0U);
    text_draw_string(BRIGHT_STR_OPT_MANUAL, 17U, 8U, manual_attr, 0U);
    text_draw_string(BRIGHT_STR_OPT_EXIT, 17U, 10U, exit_attr, 0U);
    text_draw_string(desc, 5U, 14U, 0U, 0U);
    text_flush_vram();
}

static void start_main_menu_input(void)
{
    task_spawn(task_main_menu_input);
}

static void task_main_menu_input(BrightTask *task)
{
    if (s_pad.trigger & PAD_UP) {
        if (s_main_menu_sel != BRIGHT_MENU_AUTO) {
            s_main_menu_sel--;
        } else {
            s_main_menu_sel = BRIGHT_MENU_EXIT;
        }
        aaa_play_sfx(BRIGHT_SFX_CURSOR, 0, 0);
        draw_main_menu();
    } else if (s_pad.trigger & PAD_DOWN) {
        if (s_main_menu_sel < BRIGHT_MENU_EXIT) {
            s_main_menu_sel++;
        } else {
            s_main_menu_sel = BRIGHT_MENU_AUTO;
        }
        aaa_play_sfx(BRIGHT_SFX_CURSOR, 0, 0);
        draw_main_menu();
    } else if (s_pad.trigger & (PAD_A | PAD_C | PAD_START)) {
        task_kill(task);
        s_script_wait = 0U;
        aaa_play_sfx(BRIGHT_SFX_CONFIRM, 0, 0);
    } else if (s_pad.trigger & PAD_B) {
        s_main_menu_sel = BRIGHT_MENU_EXIT;
        task_kill(task);
        s_script_wait = 0U;
        aaa_play_sfx(BRIGHT_SFX_CANCEL, 0, 0);
    }
}

static void init_auto_calib(void)
{
    s_auto_steps_left = 8U;
    s_cur_brightness = BRIGHT_VAL_DEFAULT;
    s_calib_lo = BRIGHT_VAL_MIN;
    s_calib_hi = BRIGHT_VAL_MAX;
}

static void draw_auto_calib_text(void)
{
    text_clear_rect(0U, 0U, 63U, 63U);
    text_reset_glyph_cursor(0U);
    text_draw_string(BRIGHT_STR_AUTO_LINE0, 5U, 2U, 0U, 0U);
    text_draw_string(BRIGHT_STR_AUTO_LINE1, 5U, 4U, 0U, 0U);
    text_draw_string(BRIGHT_STR_AUTO_LINE2, 5U, 6U, 0U, 0U);
    text_draw_string(BRIGHT_STR_AUTO_PROMPT, 9U, 24U, 0U, 0U);
    text_flush_vram();
}

static void start_auto_calib_input(void)
{
    task_spawn(task_auto_calib_input);
}

static void auto_calib_step(Uint16 choice)
{
    if (s_target_side == choice) {
        s_calib_hi = s_cur_brightness;
    } else {
        s_calib_lo = s_cur_brightness;
    }

    s_cur_brightness = ((((s_calib_hi - s_calib_lo) >> 1) + s_calib_lo) + 0x0147UL) & 0xFFFF0000UL;
    if (s_cur_brightness > BRIGHT_VAL_MAX) {
        s_cur_brightness = BRIGHT_VAL_MAX;
    }
    if (s_cur_brightness < BRIGHT_VAL_MIN) {
        s_cur_brightness = BRIGHT_VAL_MIN;
    }
}

static void task_auto_calib_input(BrightTask *task)
{
    if (s_pad.trigger & PAD_A) {
        auto_calib_step(0U);
        s_auto_steps_left--;
        if (s_auto_steps_left != 0U) {
            s_sub_sel = BRIGHT_SUB_CONTINUE;
        } else {
            s_sub_sel = BRIGHT_SUB_ACCEPT;
        }
        aaa_play_sfx(BRIGHT_SFX_CONFIRM, 0, 0);
        task_kill(task);
        s_script_wait = 0U;
    } else if (s_pad.trigger & PAD_B) {
        auto_calib_step(1U);
        s_auto_steps_left--;
        if (s_auto_steps_left != 0U) {
            s_sub_sel = BRIGHT_SUB_CONTINUE;
        } else {
            s_sub_sel = BRIGHT_SUB_ACCEPT;
        }
        aaa_play_sfx(BRIGHT_SFX_CONFIRM, 0, 0);
        task_kill(task);
        s_script_wait = 0U;
    } else if (s_pad.trigger & PAD_C) {
        auto_calib_step(2U);
        s_auto_steps_left--;
        if (s_auto_steps_left != 0U) {
            s_sub_sel = BRIGHT_SUB_CONTINUE;
        } else {
            s_sub_sel = BRIGHT_SUB_ACCEPT;
        }
        aaa_play_sfx(BRIGHT_SFX_CONFIRM, 0, 0);
        task_kill(task);
        s_script_wait = 0U;
    } else if (s_pad.trigger & PAD_START) {
        task_kill(task);
        aaa_play_sfx(BRIGHT_SFX_CANCEL, 0, 0);
        s_script_wait = 0U;
        s_sub_sel = BRIGHT_SUB_CANCEL;
    }
}

static void init_manual_calib(void)
{
    text_clear_rect(0U, 0U, 63U, 63U);
    text_reset_glyph_cursor(0U);
    text_draw_string(BRIGHT_STR_MANUAL_PROMPT, 7U, 2U, 0U, 0U);
    text_flush_vram();
    s_cur_brightness = s_saved_brightness;
}

static void start_manual_calib_input(void)
{
    task_spawn(task_manual_calib_input);
    s_repeat_timer = 15U;
}

static void task_manual_calib_input(BrightTask *task)
{
    Uint16 no_left;

    if ((s_pad.held & PAD_LEFT) && !(s_pad.held & PAD_RIGHT)) {
        if (s_repeat_timer != 0U) {
            s_repeat_timer--;
        }
    }
    if ((s_pad.release & PAD_LEFT) && !(s_pad.held & PAD_RIGHT)) {
        s_repeat_timer = 15U;
    }
    no_left = !(s_pad.held & PAD_LEFT);
    if (no_left && (s_pad.held & PAD_RIGHT)) {
        if (s_repeat_timer != 0U) {
            s_repeat_timer--;
        }
    }
    if ((s_pad.release & PAD_RIGHT) && !(s_pad.held & PAD_LEFT)) {
        s_repeat_timer = 15U;
    }

    if ((s_pad.trigger & PAD_LEFT) || (s_repeat_timer == 0U && (s_pad.held & PAD_LEFT))) {
        if (s_cur_brightness >= BRIGHT_VAL_MIN + 0x00010000UL) {
            s_cur_brightness -= 0x00010000UL;
            if (s_pad.trigger & PAD_LEFT) {
                aaa_play_sfx(BRIGHT_SFX_CURSOR, 0, 0);
            }
        }
        if (s_cur_brightness < BRIGHT_VAL_MIN) {
            s_cur_brightness = BRIGHT_VAL_MIN;
        }
        apply_brightness();
    }

    if ((s_pad.trigger & PAD_RIGHT) || (s_repeat_timer == 0U && (s_pad.held & PAD_RIGHT))) {
        if (s_cur_brightness < BRIGHT_VAL_MAX) {
            s_cur_brightness += 0x00010000UL;
            if (s_pad.trigger & PAD_RIGHT) {
                aaa_play_sfx(BRIGHT_SFX_CURSOR, 0, 0);
            }
        }
        if (s_cur_brightness > BRIGHT_VAL_MAX) {
            s_cur_brightness = BRIGHT_VAL_MAX;
        }
        apply_brightness();
    }

    if (s_pad.trigger & (PAD_A | PAD_C | PAD_START)) {
        task_kill(task);
        aaa_play_sfx(BRIGHT_SFX_CONFIRM, 0, 0);
        s_script_wait = 0U;
        s_sub_sel = BRIGHT_SUB_ACCEPT;
    } else if (s_pad.trigger & PAD_B) {
        task_kill(task);
        aaa_play_sfx(BRIGHT_SFX_CANCEL, 0, 0);
        s_script_wait = 0U;
        s_sub_sel = BRIGHT_SUB_CONTINUE;
    }
}

static void draw_confirm_menu(void)
{
    Uint16 yes_attr;
    Uint16 no_attr;

    text_clear_rect(0U, 0U, 63U, 63U);
    text_reset_glyph_cursor(0U);

    no_attr = 0U;
    yes_attr = 0U;
    switch (s_sub_sel) {
    case BRIGHT_CONFIRM_YES:
        yes_attr = 0x1000U;
        break;
    case BRIGHT_CONFIRM_NO:
        no_attr = 0x1000U;
        break;
    }

    text_draw_string(BRIGHT_STR_CONFIRM_PROMPT, 9U, 2U, 0U, 0U);
    text_draw_string(BRIGHT_STR_CONFIRM_YES, 18U, 4U, yes_attr, 0U);
    text_draw_string(BRIGHT_STR_CONFIRM_NO, 18U, 6U, no_attr, 0U);
    text_flush_vram();
}

static void start_confirm_input(void)
{
    s_sub_sel = BRIGHT_CONFIRM_YES;
    task_spawn(task_confirm_input);
}

static void task_confirm_input(BrightTask *task)
{
    if (s_pad.trigger & PAD_UP) {
        if (s_sub_sel != BRIGHT_CONFIRM_YES) {
            s_sub_sel--;
            aaa_play_sfx(BRIGHT_SFX_CURSOR, 0, 0);
        }
        draw_confirm_menu();
    } else if (s_pad.trigger & PAD_DOWN) {
        if (s_sub_sel == BRIGHT_CONFIRM_YES) {
            s_sub_sel++;
            aaa_play_sfx(BRIGHT_SFX_CURSOR, 0, 0);
        }
        draw_confirm_menu();
    } else if (s_pad.trigger & (PAD_A | PAD_C | PAD_START)) {
        if (s_sub_sel == BRIGHT_CONFIRM_YES) {
            s_saved_brightness = s_cur_brightness;
            s_work_ram->status = 1U;
        }
        task_kill(task);
        aaa_play_sfx(BRIGHT_SFX_CONFIRM, 0, 0);
        s_script_wait = 0U;
    } else if (s_pad.trigger & PAD_B) {
        s_sub_sel = BRIGHT_CONFIRM_NO;
        task_kill(task);
        aaa_play_sfx(BRIGHT_SFX_CANCEL, 0, 0);
        s_script_wait = 0U;
    }
}

static void start_target_quad(void)
{
    BrightTask *task;

    s_target_side = (Uint16)((rng_next() >> 5) & 1U);
    task = task_spawn(task_draw_target_quad);
    if (s_target_side != 0U) {
        task->param = 1;
    } else {
        task->param = 0;
    }
}

static void task_draw_target_quad(BrightTask *task)
{
    aaa_submit_model(0, &g_bright_target_mesh_0, 0,
                     &s_target_pos, &s_target_scale, task->param, 0, 0, 0);
}

static void start_slider_bar(void)
{
    task_spawn(task_draw_slider_bar);
}

static void task_draw_slider_bar(BrightTask *task)
{
    Sint16 offset;

    SPR_2SysClip(126, 351, 223);
    SPR_2UserClip(126, 0, 0, 351, 223);
    SPR_2LocalCoord(126, 0, 0);

    offset = MTH_FixedToInt((Fixed32)(s_cur_brightness - 0x00160000UL));

    s_quad_bar_knob.pt[0].x = s_quad_bar_bg.pt[0].x + offset + 8;
    s_quad_bar_knob.pt[1].x = s_quad_bar_bg.pt[1].x + offset + 8;
    s_quad_bar_knob.pt[2].x = s_quad_bar_bg.pt[2].x + offset + 8;
    s_quad_bar_knob.pt[3].x = s_quad_bar_bg.pt[3].x + offset + 8;

    s_quad_bar_fill.pt[1].x = s_quad_bar_fill.pt[0].x + offset;
    s_quad_bar_fill.pt[2].x = s_quad_bar_fill.pt[3].x + offset;

    SPR_2DistSpr(125, 0, 0x0088, 1, 3U, &s_quad_bar_fill, s_spr_color_bar);
    SPR_2DistSpr(125, 0, 0x0088, 1, 5U, &s_quad_bar_tick, s_spr_color_bar);
}

static void start_corridor_scene(void)
{
    task_spawn(task_draw_corridor_scene);
}

static void task_draw_corridor_scene(BrightTask *task)
{
    Vec3Fx pos;
    Uint16 i;

    pos.x = pos.y = pos.z = 0;

    for (i = 0U; i < 6U; i++) {
        aaa_submit_scene(0, &g_bright_scene, 0, &pos, 0, 30, 30, 0);
        pos.z += 0x00800000L;
    }
}

static void start_brightness_digits(void)
{
    task_spawn(task_draw_brightness_digits);
}

static void task_draw_brightness_digits(BrightTask *task)
{
    Sint16 val;
    Sint16 digit;

    val = MTH_FixedToInt((Fixed32)(s_cur_brightness - BRIGHT_VAL_DEFAULT));

    if (val > 0) {
        SPR_2DistSpr(125, 0, 0x0088, 2, 20U, &s_quad_digit_sign, s_spr_color_num);
    } else if (val < 0) {
        SPR_2DistSpr(125, 0, 0x0088, 2, 21U, &s_quad_digit_sign, s_spr_color_num);
        val = -val;
    }

    SPR_2DistSpr(125, 0, 0x0088, 2, 22U, &s_quad_digit_dot, s_spr_color_num);

    digit = val % 10;
    SPR_2DistSpr(125, 0, 0x0088, 2, (Uint16)(digit + 10), &s_quad_digit_2, s_spr_color_num);
    val /= 10;
    digit = val % 10;
    SPR_2DistSpr(125, 0, 0x0088, 2, (Uint16)(digit + 10), &s_quad_digit_1, s_spr_color_num);
    val /= 10;
    digit = val % 10;
    SPR_2DistSpr(125, 0, 0x0088, 2, (Uint16)(digit + 10), &s_quad_digit_0, s_spr_color_num);
}

static void rng_seed_from_rtc(void)
{
    Uint8 *p;

    PER_WaitVblank();
    p = g_smpc_rtc_ptr;
    s_rng_state = ((Uint32)p[0] << 24);
    s_rng_state |= ((Uint32)p[1] << 16);
    s_rng_state |= ((Uint32)p[2] << 8);
    s_rng_state |= (Uint32)p[3];
}

static Uint32 rng_next(void)
{
    s_rng_state = s_rng_state * 0x0019660DUL + 0x3C6EF35FUL;
    return s_rng_state;
}
