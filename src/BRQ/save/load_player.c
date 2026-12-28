#include "baroque/brq_internal.h"
#include "baroque/brq_save.h"

/* 06087ba8 */
Uint16 brq_load_player(BrqPlayerWork *player)
{
    BrqSaveWork *work = BRQ_SAVE;
    BrqOptions *options = &work->options;
    Uint8 *dst, *src;
    Uint16 count;

    g_aaa_per_samples = 0;
    g_aaa_mono_bgm = work->options.mono_bgm;
    g_aaa_effects_volume = work->options.effects_volume;
    g_aaa_bgm_enabled = work->options.bgm_enabled;
    aaa_audio_recreate_bgm_stream();
    aaa_audio_apply_volumes(0);
    if (work->flags & 0xff00) {
        player->buttons[0] = work->options.buttons[0];
        player->buttons[1] = work->options.buttons[1];
        player->buttons[2] = work->options.buttons[2];
        player->buttons[3] = work->options.buttons[3];
        player->buttons[4] = work->options.buttons[4];
        if (work->options.cursor_mode) {
            player->flags = 0;
        } else {
            player->flags = 0x200000;
        }
        if (work->flags & 0x100) {
            work->flags &= ~0x100;
            return 0x100;
        }
    }
    src = (Uint8 *)&work->data.player;
    dst = (Uint8 *)player;
    count = sizeof(*player);
    do {
        *dst++ = *src++;
    } while (--count);
    player->buttons[0] = options->buttons[0];
    player->buttons[1] = options->buttons[1];
    player->buttons[2] = options->buttons[2];
    player->buttons[3] = options->buttons[3];
    player->buttons[4] = options->buttons[4];
    if (options->cursor_mode) {
        player->flags &= ~0x200000;
    } else {
        player->flags |= 0x200000;
    }
    g_aaa_per_samples = 0;
    if (work->data.restart) {
        work->data.restart = 0;
        player->hp = 0;
        return 64;
    }
    if (work->system.status == 64) {
        work->data.restart = 0;
        player->hp = 0;
        return 64;
    }
    if (work->data.resume_mode == 0x800) {
        work->data.resume_mode = 0;
        return 0x800;
    }
    return 0;
}
