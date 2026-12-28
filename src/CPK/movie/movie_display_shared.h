#if !defined(CPK_MOVIE_DISPLAY_SHARED_H)
#define CPK_MOVIE_DISPLAY_SHARED_H

#include "saturn/types.h"
#include "saturn/hw.h"
#include "baroque/cpk_movie.h"

#define MOVIE_VDP1(reg) (*(volatile Uint16 *)(VDP1_REG_BASE + (reg)))
/* Fixed high-WRAM link address used by the alternate rotation parameter block. */
#define MOVIE_ALT_WORK ((MovieRotationParams *)BAROQUE_MOVIE_ALT_WORK_ADDR)
#define ROTATION_PARAMS ((MovieRotationParams *)g_cpk_rotation_work)

enum {
    CPK_DISPLAY_FRAME_AUTO = 0,
    CPK_DISPLAY_FRAME_INTERVAL = 1,
    CPK_DISPLAY_FRAME_WAIT = 2,
    CPK_DISPLAY_FRAME_FIELD = 3,

    CPK_DISPLAY_CHANGE_IDLE = 0,
    CPK_DISPLAY_CHANGE_INTERVAL = 1,
    CPK_DISPLAY_CHANGE_WAIT = 2,
    CPK_DISPLAY_CHANGE_FIELD = 3,
    CPK_DISPLAY_CHANGE_IMMEDIATE = 4,

    CPK_DISPLAY_UPDATE_IDLE = 0,
    CPK_DISPLAY_UPDATE_SCROLL = 1,
    CPK_DISPLAY_UPDATE_FRAME = 2,
    CPK_DISPLAY_UPDATE_WINDOW = 3,
    CPK_DISPLAY_UPDATE_PRIORITY = 4,
    CPK_DISPLAY_UPDATE_SPRITE = 5,
    CPK_DISPLAY_UPDATE_BACKGROUND = 6,
    CPK_DISPLAY_UPDATE_OFFSET = 7,

    CPK_COLOR_TRANSITION_IDLE = 0,
    CPK_COLOR_TRANSITION_RAM = 1,
    CPK_COLOR_TRANSITION_RATIO = 2,
    CPK_COLOR_TRANSITION_OFFSET = 3
};

typedef struct MovieVdp2Regs {
    Uint16 control[8];
    Uint16 cycle[8];
    Uint16 layer[4];
} MovieVdp2Regs;

typedef struct MovieScrollRegs {
    Uint32 scroll[8];
    Uint16 control[6];
    Uint32 table[4];
    Uint32 back_screen;
} MovieScrollRegs;

typedef struct MovieDisplayCopy {
    Uint16 *dst;
    const Uint16 *src;
} MovieDisplayCopy;

typedef struct MovieDirtyFlags {
    unsigned int sprite : 1;
    unsigned int priority : 1;
    unsigned int background : 1;
    unsigned int sprite_ratio : 1;
    unsigned int background_ratio : 1;
    unsigned int offset : 1;
} MovieDirtyFlags;

typedef struct MovieMapRegs {
    Uint16 control[12];
    Uint16 map_offset[8];
    Uint16 rotation_map[16];
} MovieMapRegs;

typedef struct MovieRotationRegs {
    Uint16 control[6];
    Uint32 address;
} MovieRotationRegs;

typedef struct MovieWindowRegs {
    Uint16 coords[12];
    Uint32 line[2];
} MovieWindowRegs;

typedef struct MovieRotationParams {
    Fixed32 start_x, start_y, start_z;
    Fixed32 line_x, line_y, delta_x, delta_y;
    Fixed32 a, b, c, d, e, f;
    Sint16 viewpoint_x, viewpoint_y, viewpoint_z, viewpoint_pad;
    Sint16 center_x, center_y, center_z, center_pad;
    Uint32 x, y;
    Fixed32 scale_x, scale_y;
    Fixed32 coefficient_start, coefficient_line, coefficient_delta;
    Uint32 tail[2];
} MovieRotationParams;

typedef struct MovieMatrix {
    Fixed32 a, b, c, d, e, f, g, h, i;
} MovieMatrix;

typedef struct MovieDisplayState {
    Uint16 mode, interval, frames;
    Uint16 erase_color, erase_x, erase_y, erase_width, erase_height;
} MovieDisplayState;

extern MovieVdp2Regs g_cpk_vdp2_regs;
extern MovieScrollRegs g_cpk_scroll_regs;
extern MovieDisplayCopy g_cpk_display_copy_a;
extern MovieDisplayCopy g_cpk_display_copy_b;
extern MovieDirtyFlags g_cpk_display_dirty;
extern MovieMapRegs g_cpk_map_regs;
extern MovieRotationRegs g_cpk_rotation_regs;
extern MovieWindowRegs g_cpk_window_regs;
extern Uint16 g_cpk_frame_mode;
extern volatile Sint32 g_cpk_frame_auto_change;
extern volatile Sint32 g_cpk_frame_interval;
extern volatile Sint32 g_cpk_frame_counter;
extern volatile Sint32 g_cpk_frame_wait;
extern volatile Sint32 g_cpk_frame_busy;
extern Sint32 g_cpk_frame_reset_state;
extern Uint32 g_cpk_active_surface;
extern Uint16 g_cpk_display_update_mode;
extern MovieRotationParams *g_cpk_rotation_work;
extern Uint16 g_cpk_alt_rotation_enabled;
extern MovieRotationParams g_cpk_rotation_storage[2];
extern Uint16 g_cpk_frame_control;
extern Uint16 g_cpk_frame_field, g_cpk_vdp1_tv_mode;
extern Uint16 g_cpk_vdp1_mode_state;
extern Uint16 g_cpk_screen_height, g_cpk_screen_width;
extern Uint32 g_cpk_plane_tilt[2];
extern Uint32 g_cpk_plane_roll[2];
extern Uint32 g_cpk_rotation_depth[2];
extern Uint16 g_cpk_coefficient_dirty[2];
extern Uint16 g_cpk_tilt_axis[2];
extern Uint32 g_cpk_coefficient_dest[2];
extern Sint32 g_cpk_coefficient_offset[2];
extern Uint32 g_cpk_rotation_table_address;
extern Uint16 g_cpk_display_copy_count_a;
extern Uint16 g_cpk_display_copy_count_b;
extern Uint32 g_cpk_priority_work[8];
extern Uint32 g_cpk_priority_reset_state;
extern Uint8 g_cpk_transition_mode;
extern Uint16 g_cpk_sprite_priorities[4];
extern Uint16 g_cpk_bg_priorities[3];
extern Uint16 g_cpk_sprite_ratios[4];
extern Uint16 g_cpk_bg_ratios[4];
extern Uint16 g_cpk_color_offset_regs[8];
extern Uint16 g_cpk_sprite_control[8];
extern Uint16 g_cpk_tv_mode_bits[16];
extern Uint16 *g_cpk_sprite_control_dest;
extern Uint16 *g_cpk_sprite_priority_dest;
extern Uint16 *g_cpk_bg_priority_dest;
extern Uint16 *g_cpk_sprite_ratio_dest;
extern Uint16 *g_cpk_bg_ratio_dest;
extern Uint16 *g_cpk_color_offset_port;
extern Uint32 g_cpk_coefficient_sizes[2];
extern Uint16 g_cpk_coefficient_buffers[2][820];
extern Fixed32 g_cpk_rotation_angle[2];
extern Uint32 g_cpk_frame_change_pending;
extern Uint16 g_cpk_rotation_mode;
extern Uint32 g_cpk_transition_surface, g_cpk_transition_tick, g_cpk_transition_color_count, g_cpk_transition_color_start, g_cpk_transition_interval;
extern Uint8 g_cpk_transition_channels[6][256];
extern Uint8 g_cpk_current_ratio, g_cpk_ratio_increasing, g_cpk_target_ratio;
extern Sint16 g_cpk_remaining_red, g_cpk_green_step, g_cpk_remaining_green, g_cpk_remaining_blue, g_cpk_blue_step, g_cpk_red_step;
extern Uint16 g_cpk_offset_red, g_cpk_offset_green, g_cpk_offset_blue;
extern Fixed32 g_cpk_rotation_center_x[2], g_cpk_rotation_center_y[2];
extern Uint8 g_cpk_rotation_plane_a, g_cpk_rotation_plane_b;
extern Uint16 g_cpk_rotation_table_count;
extern Uint32 g_cpk_extra_surface_color_mode;
extern Uint16 g_cpk_erase_color;
extern Uint16 g_cpk_erase_x;
extern Uint16 g_cpk_erase_y;
extern Uint16 g_cpk_erase_width;
extern Uint16 g_cpk_erase_height;
extern Uint16 g_cpk_erase_8bit;
extern Sint16 g_cpk_frame_sizes[8][2];
extern Uint32 g_cpk_frame_height, g_cpk_frame_width;
extern Uint16 g_cpk_erase_upper_left, g_cpk_erase_lower_right;

/* Display declarations shared by the split movie display translation units. */
extern Sint32 MTH_SinQuadrant(Sint32 angle);
extern Sint32 MTH_CosQuadrant(Sint32 angle);
extern void cpk_copy_halfwords(Uint16 *dst, const Uint16 *src, Uint32 bytes);
extern void cpk_write_color_offset(Uint32 bank, Sint16 red, Sint16 green, Sint16 blue);
extern void cpk_rotate_plane_z(Fixed32 angle);
extern void cpk_update_rotation_angle(Fixed32 angle);
extern void cpk_set_layer_bits(Uint32 enabled, Uint32 layers, Uint8 *control, Uint8 set, Uint8 clear);
extern void cpk_flush_display_updates(void);
extern void cpk_init_priority_state(void);
extern void cpk_reset_vdp2_regs(void);
extern void cpk_flush_scroll_regs(void);
extern void cpk_flush_priority_regs(void);
extern void cpk_reset_sprite_control(void);
extern void cpk_reset_sprite_priorities(void);
extern void cpk_reset_bg_priorities(void);
extern void cpk_reset_sprite_ratios(void);
extern void cpk_reset_bg_ratios(void);
extern void cpk_reset_color_offsets(void);
extern Uint32 cpk_get_surface_color_mode(Uint32 surface);
extern void cpk_tick_color_transition(void);
extern void cpk_update_rotation_matrix(Fixed32 x, Fixed32 y, Fixed32 z);
extern Fixed32 cpk_cos_degrees(Fixed32 angle);
extern void cpk_rotate_plane_x(Fixed32 angle);
extern void cpk_rotate_plane_y(Fixed32 angle);
extern void cpk_set_vdp1_interlace(Sint32 enabled);
extern Uint32 cpk_display_get_mask(void);
extern void cpk_display_set_mask(Uint32 mask);
extern void cpk_display_write_sr(Uint32 sr);
extern Uint32 cpk_display_read_sr(void);

#endif /* CPK_MOVIE_DISPLAY_SHARED_H */
