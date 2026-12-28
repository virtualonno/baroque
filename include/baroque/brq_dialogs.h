#if !defined(BAROQUE_BRQ_DIALOGS_H)
#define BAROQUE_BRQ_DIALOGS_H

#include "baroque/bright.h"

/*
 * Movie and disc prompt dialogs and string tables.
 */

extern Uint8 g_brq_movie_choice_title[];
extern Uint8 g_brq_movie_choice_bottom[];
extern Uint8 g_brq_movie_choice_top[];
extern Uint8 g_brq_movie_confirm_title[];
extern Uint8 g_brq_movie_confirm_text[];
extern Uint8 g_brq_movie_notice_b[];
extern Uint8 g_brq_movie_notice_a[];
extern Uint8 g_brq_movie_notice_c[];

extern Uint16 g_brq_movie_delay;
extern Uint16 g_brq_movie_choice;

void brq_draw_movie_choice_dialog(void);
void brq_draw_movie_confirm_dialog(void);
void brq_draw_movie_notice_a(void);
void brq_draw_movie_notice_b(void);
void brq_draw_movie_notice_c(void);

#endif /* BAROQUE_BRQ_DIALOGS_H */
