/* Launch, impact and periodic inventory handlers. */
#include "baroque/brq_items.h"

extern void brq_apply_thrown_weapon(BrqObject *object);
extern void brq_apply_object_equipment(BrqObject *object);
extern void brq_roll_equipment_effect(BrqObject *object);
extern void brq_copy_item_effect(BrqObject *object);
extern void brq_choose_item_variant(BrqObject *object);
extern void brq_check_special_item(BrqObject *object);
extern void brq_copy_item_flags(BrqObject *object);
extern void brq_tick_status_item(BrqInventorySlot *slot);
extern void brq_check_proximity_item(BrqInventorySlot *slot);
extern void brq_tick_absorb_item(BrqInventorySlot *source);
extern void brq_tick_alarm_item(BrqInventorySlot *slot);
extern void brq_tick_item_transform(BrqInventorySlot *source);
extern void brq_dispatch_area_item(BrqObject *item, BrqObject *target);
extern void brq_apply_item_action(BrqObject *item, BrqObject *target);
extern void brq_dispatch_item_hit(BrqObject *item, BrqObject *target);
extern void brq_healing_hit(BrqObject *item, BrqObject *target);
extern void brq_dispatch_item_power(BrqObject *item, BrqObject *target);
extern void brq_consume_item(BrqObject *item, BrqObject *target);
extern void brq_dispatch_thrown_trap(BrqObject *item, BrqObject *target);

/* Class numbers start at one: launch_item uses a base one pointer earlier. */
BrqObjectFn g_brqLaunchSetup[14] = {
    brq_apply_thrown_weapon, NULL,
    brq_apply_object_equipment, brq_roll_equipment_effect,
    brq_copy_item_effect, brq_copy_item_effect,
    NULL, NULL,
    NULL, NULL,
    brq_choose_item_variant, brq_check_special_item,
    brq_copy_item_flags, NULL
};
Uint16 g_brq_item_hit_sounds[14] = {
    0x0105, 0x0106, 0x0107, 0x0107, 0x0108, 0x0108, 0x0109,
    0x010a, 0x0109, 0x010b, 0x0107, 0x010c, 0x010d, 0x0105
};
BrqItemAction g_brq_item_hit_actions[14] = {
    brq_dispatch_item_hit, brq_item_hit,
    brq_item_hit, brq_item_hit,
    brq_item_hit, brq_healing_hit,
    brq_dispatch_item_power, brq_consume_item,
    brq_item_hit, brq_dispatch_area_item,
    brq_item_hit, brq_apply_item_action,
    brq_dispatch_thrown_trap, brq_item_hit
};

/* Palette selectors and the number of items eligible per class. */
Sint16 g_brqItemPaletteBase = 0;
Sint16 g_brq_item_palette_pairs[14][2] = {
    { 0, 0 }, { 0, 0 }, { 1, 0 }, { 0, 0 },
    { 2, 0 }, { 3, 0 }, { 0, 0 }, { 0, 0 },
    { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
    { 0, 0 }, { 0, 0 }
};
Uint16 g_brq_item_class_counts[15] = { 0, 29, 1, 19, 14, 3, 4, 27, 25, 22, 25, 22, 25, 24, 0 };

BrqItemTick g_brq_item_ticks[6] = {
    { 0x011b, brq_tick_status_item },
    { 0x030e, brq_check_proximity_item },
    { 0x0715, (BrqItemTickFn)brq_tick_absorb_item },
    { 0x0716, brq_tick_alarm_item },
    { 0x0717, brq_tick_item_transform },
    { 0, NULL }
};
