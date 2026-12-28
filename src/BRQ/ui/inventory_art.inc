/* Inventory schema: VDP2 tile indices for row-major frames/tabs, decimal
 * rows, stat labels, and class-specific menu-text command pointer arrays. */
#include "baroque/brq_items.h"

Uint16 g_brq_inventory_top_left[16] = {
    0x0026, 0x0027, 0x0028, 0x0028, 0x0029, 0x0000, 0x002a, 0x002b,
    0x0036, 0x0037, 0x0038, 0x0038, 0x0039, 0x0000, 0x003a, 0x003b
};
Uint16 g_brq_inventory_tall_digits[BRQ_DECIMAL_DIGIT_COUNT][2] = {
    { 0x0080, 0x0090 },
    { 0x0081, 0x0091 },
    { 0x0082, 0x0092 },
    { 0x0083, 0x0093 },
    { 0x0084, 0x0094 },
    { 0x0085, 0x0095 },
    { 0x0086, 0x0096 },
    { 0x0087, 0x0097 },
    { 0x0088, 0x0098 },
    { 0x0089, 0x0099 }
};
Uint16 g_brq_inventory_level_frame[20] = {
    0x0020, 0x0021, 0x0022, 0x0023, 0x0024, 0x0025, 0x0022, 0x0023, 0x0020, 0x0021,
    0x0030, 0x0031, 0x0032, 0x0033, 0x0034, 0x0035, 0x0032, 0x0033, 0x0030, 0x0031
};
Uint16 g_brq_inventory_top_right[16] = {
    0x0002, 0x0003, 0x0004, 0x0005, 0x0006, 0x0007, 0x0008, 0x0009,
    0x0012, 0x0013, 0x0014, 0x0015, 0x0016, 0x0017, 0x0018, 0x0019
};
Uint16 g_brq_inventory_level_label[3] = { 0x00a8, 0x00a9, 0x00aa };
Uint16 g_brq_inventory_hp_label[2] = { 0x0067, 0x006f };
Uint16 g_brq_inventory_vt_label[2] = { 0x0075, 0x0073 };
Uint16 g_brq_inventory_attack_label[3] = { 0x0060, 0x0073, 0x006a };
Uint16 g_brq_inventory_defense_label[3] = { 0x0063, 0x0064, 0x0065 };
Uint16 g_brq_inventory_stat_divider[4] = { 0x007a, 0x007a, 0x007a, 0x007a };
Uint16 g_brq_inventory_large_digits[BRQ_DECIMAL_DIGIT_COUNT][4] = {
    { 0x0040, 0x0041, 0x0050, 0x0051 },
    { 0x0042, 0x0043, 0x0052, 0x0053 },
    { 0x0044, 0x0045, 0x0054, 0x0055 },
    { 0x0046, 0x0047, 0x0056, 0x0057 },
    { 0x0048, 0x0049, 0x0058, 0x0059 },
    { 0x004a, 0x004b, 0x005a, 0x005b },
    { 0x004c, 0x004d, 0x005c, 0x005d },
    { 0x004e, 0x004f, 0x005e, 0x005f },
    { 0x002c, 0x002d, 0x003c, 0x003d },
    { 0x002e, 0x002f, 0x003e, 0x003f }
};
Uint16 g_brq_inventory_small_digits[BRQ_DECIMAL_DIGIT_COUNT] = { 0x008a, 0x008b, 0x008c, 0x008d, 0x008e, 0x008f, 0x009a, 0x009b, 0x009c, 0x009d };
Uint16 g_brq_inventory_blank_tile[1] = { 0x0000 };
Uint16 g_brq_inventory_stat_symbols[1] = { 0x007b };
Uint16 g_brq_inventory_negative_bonus[1] = { 0x007c };
Uint16 g_brq_inventory_class_12_level_mark[1] = { 0x007d };
Uint16 g_brq_inventory_attribute_level_mark[1] = { 0x007e };
Uint16 g_brq_inventory_row_symbols[1] = { 0x007f };
Uint16 g_brq_inventory_weapon_stat[1] = { 0x009e };
Uint16 g_brq_inventory_armor_stat[1] = { 0x009f };
Uint16 g_brq_inventory_level_divider[1] = { 0x007a };
Uint16 g_brq_inventory_left_tab[4] = { 0x000a, 0x000b, 0x001a, 0x001b };
Uint16 g_brq_inventory_right_tab[4] = { 0x000c, 0x000d, 0x001c, 0x001d };
Uint16 g_brq_inventory_row_icon_a[4] = { 0x000e, 0x000f, 0x001e, 0x001f };
Uint16 g_brq_inventory_row_icon_b[4] = { 0x00a0, 0x00a1, 0x00b0, 0x00b1 };
Uint16 g_brq_inventory_row_icon_c[4] = { 0x00a2, 0x00a3, 0x00b2, 0x00b3 };
Uint16 g_brq_inventory_left_arrow[4] = { 0x00a4, 0x00a5, 0x00b4, 0x00b5 };
Uint16 g_brq_inventory_right_arrow[4] = { 0x00a6, 0x00a7, 0x00b6, 0x00b7 };
Uint16 g_brq_inventory_blank_icon[4] = { 0x0000, 0x0000, 0x0000, 0x0000 };

/* Class names and the command labels for use, throw and drop. */
Uint8 *g_brq_inventory_item_names[13] = {
    BRQ_MENU_TEXT(0x0586), NULL, BRQ_MENU_TEXT(0x098a),
    BRQ_MENU_TEXT(0x0c58), BRQ_MENU_TEXT(0x0ea4), BRQ_MENU_TEXT(0x0f2c),
    BRQ_MENU_TEXT(0x0fe2), BRQ_MENU_TEXT(0x1596), BRQ_MENU_TEXT(0x19a0),
    BRQ_MENU_TEXT(0x1d68), BRQ_MENU_TEXT(0x21c2), BRQ_MENU_TEXT(0x260a),
    BRQ_MENU_TEXT(0x29ea)
};
Uint8 g_brq_inventory_stat_separator[4] = "\xfc\xff";
Uint8 *g_brq_inventory_equipment_commands[4] = {
    BRQ_MENU_TEXT(0x0538), BRQ_MENU_TEXT(0x056c), BRQ_MENU_TEXT(0x0572),
    BRQ_MENU_TEXT(0x053e)
};
Uint8 *g_brq_inventory_commands_5_6[3] = { BRQ_MENU_TEXT(0x0542), BRQ_MENU_TEXT(0x056c), BRQ_MENU_TEXT(0x0572) };
Uint8 *g_brq_inventory_commands_7[3] = { BRQ_MENU_TEXT(0x0548), BRQ_MENU_TEXT(0x056c), BRQ_MENU_TEXT(0x0572) };
Uint8 *g_brq_inventory_commands_8[3] = { BRQ_MENU_TEXT(0x054c), BRQ_MENU_TEXT(0x056c), BRQ_MENU_TEXT(0x0572) };
Uint8 *g_brq_inventory_commands_9[3] = { BRQ_MENU_TEXT(0x0552), BRQ_MENU_TEXT(0x056c), BRQ_MENU_TEXT(0x0572) };
Uint8 *g_brq_inventory_commands_10[3] = { BRQ_MENU_TEXT(0x0556), BRQ_MENU_TEXT(0x056c), BRQ_MENU_TEXT(0x0572) };
Uint8 *g_brq_inventory_commands_11[3] = { BRQ_MENU_TEXT(0x055a), BRQ_MENU_TEXT(0x056c), BRQ_MENU_TEXT(0x0580) };
Uint8 *g_brq_inventory_commands_12[3] = { BRQ_MENU_TEXT(0x0560), BRQ_MENU_TEXT(0x056c), BRQ_MENU_TEXT(0x0572) };
Uint8 *g_brq_inventory_commands_13[3] = { BRQ_MENU_TEXT(0x0564), BRQ_MENU_TEXT(0x056c), BRQ_MENU_TEXT(0x0572) };
Uint8 *g_brq_inventory_commands_14[3] = { BRQ_MENU_TEXT(0x057c), BRQ_MENU_TEXT(0x056c), BRQ_MENU_TEXT(0x0572) };
Uint8 * *g_brq_inventory_commands_by_class[14] = {
    g_brq_inventory_equipment_commands, g_brq_inventory_equipment_commands, g_brq_inventory_equipment_commands, g_brq_inventory_equipment_commands,
    g_brq_inventory_commands_5_6, g_brq_inventory_commands_5_6, g_brq_inventory_commands_7, g_brq_inventory_commands_8,
    g_brq_inventory_commands_9, g_brq_inventory_commands_10, g_brq_inventory_commands_11, g_brq_inventory_commands_12,
    g_brq_inventory_commands_13, g_brq_inventory_commands_14
};
