#if !defined(BAROQUE_BRQ_FADE_H)
#define BAROQUE_BRQ_FADE_H

#include "baroque/sys.h"
#include "baroque/bright.h"
#include "baroque/brq_input.h"
#include "baroque/brq_hud.h"

/*
 * Screen fade-in and fade-out color offset controller.
 */

#define BRQ_FADE_BLACK   0xFF00U
#define BRQ_FADE_CLEAR   0x0000U
#define BRQ_FADE_STEP    16U

extern void brq_fade_in_step(void);
extern void brq_start_fade_out(void);
extern void brq_fade_out_step(void);
extern void brq_show_first_frame(void);

#endif /* BAROQUE_BRQ_FADE_H */
