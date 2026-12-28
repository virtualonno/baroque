#if !defined(CPK_MOVIE_DISPLAY_H)
#define CPK_MOVIE_DISPLAY_H

#include "movie_display_shared.h"

extern Sint32 MTH_SinQuadrant(Sint32 angle);
extern Sint32 MTH_CosQuadrant(Sint32 angle);
extern void cpk_write_color_offset(Uint32 bank, Sint16 red, Sint16 green, Sint16 blue);
extern void cpk_rotate_plane_z(Fixed32 angle);
extern void cpk_update_rotation_angle(Fixed32 angle);
extern void cpk_set_layer_bits(Uint32 enabled, Uint32 layers, Uint8 *control, Uint8 set, Uint8 clear);
extern void cpk_flush_display_updates(void);
extern void cpk_flush_scroll_regs(void);
extern void cpk_flush_priority_regs(void);
extern void cpk_reset_sprite_control(void);
extern void cpk_reset_sprite_priorities(void);
extern void cpk_reset_bg_priorities(void);
extern void cpk_reset_sprite_ratios(void);
extern void cpk_reset_bg_ratios(void);
extern void cpk_reset_color_offsets(void);
extern Uint32 cpk_get_surface_color_mode(Uint32 surface);
extern Fixed32 cpk_cos_degrees(Fixed32 angle);
extern void cpk_rotate_plane_x(Fixed32 angle);
extern void cpk_rotate_plane_y(Fixed32 angle);
extern void cpk_set_vdp1_interlace(Sint32 enabled);
extern Uint32 cpk_display_get_mask(void);
extern void cpk_display_set_mask(Uint32 mask);
extern void cpk_display_write_sr(Uint32 sr);
extern Uint32 cpk_display_read_sr(void);

#endif /* CPK_MOVIE_DISPLAY_H */
