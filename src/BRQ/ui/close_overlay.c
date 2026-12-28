#include "baroque/brq_internal.h"
#include "baroque/brq_hud.h"
#include "baroque/bright.h"

void brq_init_text_overlay(void);

/* 0605c6e0 */
void brq_start_text_overlay(Uint16 page)
{
    g_brq_overlay_state.update = brq_init_text_overlay;
    g_brq_overlay_state.state.text.frame = 0;
    g_brq_overlay_state.state.text.index = page * 3;
}

/* 0605c70c */
void brq_init_text_overlay(void)
{
    text_clear_and_flush(0, 0, 63, 63);
    g_brq_overlay_state.update = brq_update_overlay_text;
}

/* 0605c738 */
void brq_clear_text_overlay(void)
{
    text_clear_and_flush(0, 0, 63, 63);
    g_brq_overlay_state.update = NULL;
}
