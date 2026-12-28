#include "baroque/brq_internal.h"
#include "baroque/bright.h"
#include "baroque/brq_items.h"

#define ATTRIBUTE_PAGE (*(Uint8 *)&g_brq_item_cycle_delay)

enum {
    BRQ_INVENTORY_MODE_ATTRIBUTE = 0x4000,
    BRQ_INVENTORY_MODE_ITEM_PAIR = 0x8000,
    BRQ_INVENTORY_PALETTE_SECOND = 0x1000,
    BRQ_INVENTORY_PALETTE_THIRD = 0x2000,
    BRQ_INVENTORY_KEY_WEAPON_TARGET_A = 0x0108,
    BRQ_INVENTORY_KEY_WEAPON_TARGET_B = 0x0109,
    BRQ_INVENTORY_KEY_WEAPON_TARGET_C = 0x010a,
    BRQ_INVENTORY_KEY_ARMOR_TARGET_A = 0x0307,
    BRQ_INVENTORY_KEY_ARMOR_TARGET_B = 0x0308,
    BRQ_INVENTORY_KEY_ARMOR_TARGET_C = 0x0309,
    BRQ_INVENTORY_KEY_ATTRIBUTE_HP = 0x0d05,
    BRQ_INVENTORY_KEY_ATTRIBUTE_VITALITY = 0x0d06,
    BRQ_INVENTORY_KEY_ATTRIBUTE_ATTACK = 0x0d07,
    BRQ_INVENTORY_KEY_ATTRIBUTE_DEFENSE = 0x0d08,
    BRQ_INVENTORY_KEY_ATTRIBUTE_LUCK = 0x0d09,
    BRQ_INVENTORY_KEY_ATTRIBUTE_EMBEDDED = 0x0d18
};

/* 060755c4 */
void brq_blit_inventory_tiles(const Uint16 *tiles, Uint16 x, Uint16 y, Uint16 width, Uint16 height)
{
    Uint16 palette, base;

    switch (height & 0x3000) {
    case BRQ_HUD_GAUGE_FILL:
        palette = 0x3000;
        break;
    case BRQ_INVENTORY_PALETTE_SECOND:
        palette = 0x4000;
        break;
    case BRQ_INVENTORY_PALETTE_THIRD:
        palette = 0x5000;
        break;
    default:
        palette = 0x6000;
        break;
    }
    height &= 0xcfff;
    if (tiles == g_brq_inventory_right_tab || tiles == g_brq_inventory_left_tab || tiles == g_brq_inventory_row_icon_a ||
        tiles == g_brq_inventory_row_icon_b || tiles == g_brq_inventory_row_icon_c || tiles == g_brq_inventory_left_arrow ||
        tiles == g_brq_inventory_right_arrow)
        base = 0x1400;
    else
        base = 0x400 | palette;
    text_blit_tilemap(BAROQUE_LWRAM_TEXT_MAP_U16, tiles, base, x, y, width, height);
}

/* 06075698 */
void brq_draw_inventory_value(Uint16 value, Uint16 x, Uint16 y, Uint16 palette)
{
    Uint8 digits[3];

    brq_u32_to_digits(value, digits, 3);
    if (digits[0]) {
        brq_blit_inventory_tiles(g_brq_inventory_tall_digits[digits[0]], x, y, 1, palette | 2);
        x++;
    }
    if (digits[0] || digits[1]) {
        brq_blit_inventory_tiles(g_brq_inventory_tall_digits[digits[1]], x, y, 1, palette | 2);
        x++;
    }
    brq_blit_inventory_tiles(g_brq_inventory_tall_digits[digits[2]], x, y, 1, palette | 2);
}

/* 06075754 */
void brq_draw_inventory_level(void)
{
    Uint8 digits[2];
    Uint16 x = 14;

    brq_u32_to_digits(BRQ_PLAYER->level, digits, 2);
    if (digits[0]) {
        brq_blit_inventory_tiles(g_brq_inventory_large_digits[digits[0]], x, 3, 2, 2);
        x += 2;
    } else {
        brq_blit_inventory_tiles(g_brq_inventory_blank_icon, x + 2, 3, 2, 2);
    }
    brq_blit_inventory_tiles(g_brq_inventory_large_digits[digits[1]], x, 3, 2, 2);
}

Uint16 brq_draw_inventory_digits(Uint32 value, Uint16 x, Uint16 y, Uint16 format)
{
    Uint8 digits[8];
    Uint16 i, palette, width, started;

    brq_u32_to_digits(value, digits, 8);
    width = format & 255;
    palette = format & 0x3000;
    format &= 0xf00;
    started = 0;
    for (i = 8 - width; i < 8; i++) {
        if (digits[i] || started || i == 7) {
            brq_blit_inventory_tiles(&g_brq_inventory_small_digits[digits[i]], x, y, 1, palette | 1);
            started = 1;
            if (!format)
                x++;
        } else {
            brq_blit_inventory_tiles(g_brq_inventory_blank_tile, x, y, 1, 1);
        }
        if (format)
            x++;
    }
    return x;
}

/* 060758b4 */
void brq_draw_inventory_stats(void)
{
    Uint16 x;

    brq_draw_inventory_level();
    brq_clear_tile_rect(6, 5, 23, 6);
    x = brq_draw_inventory_digits(BRQ_PLAYER->score, 6, 5, 8);
    brq_blit_inventory_tiles(&g_brq_inventory_stat_symbols[7], x, 5, 1, 1);
    x++;
    brq_draw_inventory_digits(BRQ_PLAYER->next_level_score, x, 5, 8);
    brq_refresh_equipment();
    brq_draw_inventory_digits(BRQ_PLAYER->hp, 9, 7, 0x103);
    brq_draw_inventory_digits((Sint16)BRQ_PLAYER->hp_limit, 13, 7, 0x103);
    brq_draw_inventory_digits(BRQ_PLAYER->vitality, 9, 8, 0x103);
    brq_draw_inventory_digits((Sint16)BRQ_PLAYER->vitality_limit, 13, 8, 0x103);

    brq_draw_inventory_digits(BRQ_PLAYER->strength, 9, 9, 0x103);
    brq_draw_inventory_digits(BRQ_PLAYER->max_strength, 13, 9, 0x103);
    brq_blit_inventory_tiles(g_brq_inventory_blank_tile, 16, 9, 1, 1);
    brq_blit_inventory_tiles(g_brq_inventory_blank_tile, 17, 9, 1, 1);
    brq_blit_inventory_tiles(g_brq_inventory_blank_tile, 18, 9, 1, 1);
    if (BRQ_PLAYER->attack_bonus > 0) {
        brq_blit_inventory_tiles(&g_brq_inventory_stat_symbols[0], 16, 9, 1, 1);
        brq_draw_inventory_digits(BRQ_PLAYER->attack_bonus, 17, 9, 2);
    } else if (BRQ_PLAYER->attack_bonus < 0) {
        brq_blit_inventory_tiles(&g_brq_inventory_stat_symbols[1], 16, 9, 1, 1);
        brq_draw_inventory_digits(-BRQ_PLAYER->attack_bonus, 17, 9, 2);
    }

    brq_draw_inventory_digits(BRQ_PLAYER->endurance, 9, 10, 0x103);
    brq_draw_inventory_digits(BRQ_PLAYER->max_endurance, 13, 10, 0x103);
    brq_blit_inventory_tiles(g_brq_inventory_blank_tile, 16, 10, 1, 1);
    brq_blit_inventory_tiles(g_brq_inventory_blank_tile, 17, 10, 1, 1);
    brq_blit_inventory_tiles(g_brq_inventory_blank_tile, 18, 10, 1, 1);
    if (BRQ_PLAYER->defense_bonus > 0) {
        brq_blit_inventory_tiles(&g_brq_inventory_stat_symbols[0], 16, 10, 1, 1);
        brq_draw_inventory_digits(BRQ_PLAYER->defense_bonus, 17, 10, 2);
    } else if (BRQ_PLAYER->defense_bonus < 0) {
        brq_blit_inventory_tiles(&g_brq_inventory_stat_symbols[1], 16, 10, 1, 1);
        brq_draw_inventory_digits(-BRQ_PLAYER->defense_bonus, 17, 10, 2);
    }
}

/* 06075ac8 */
void brq_draw_inventory_page(Uint16 cursor, Uint16 mode)
{
    BrqEquipStats stats;
    Uint16 page, selected, row, color;
    Sint16 value;
    BrqInventorySlot *slot, *source;

    text_reset_glyph_cursor(0);
    brq_clear_tile_rect(23, 3, 42, 23);
    selected = (cursor & 255) * 2 + 3;
    page = cursor >> 8;
    if (!page) {
        if (BRQ_PLAYER->inventory[10].key)
            brq_blit_inventory_tiles(g_brq_inventory_right_tab, 35, 1, 2, 2);
        else
            brq_blit_inventory_tiles(g_brq_inventory_blank_icon, 35, 1, 2, 2);
        brq_blit_inventory_tiles(g_brq_inventory_blank_icon, 25, 1, 2, 2);
    } else {
        brq_blit_inventory_tiles(g_brq_inventory_left_tab, 25, 1, 2, 2);
        brq_blit_inventory_tiles(g_brq_inventory_blank_icon, 35, 1, 2, 2);
    }
    if (mode & 0xc000)
        source = brq_item_at_cursor(g_brq_item_cursor);
    else
        source = NULL;
    slot = &g_brq_inventory_slots[page];
    for (row = 3; row < 23; slot++, row += 2) {
        if (!slot->key) break;
        if (slot->flags & 1) {
            if (slot->flags & 0x2000)
                brq_blit_inventory_tiles(g_brq_inventory_row_icon_b, 23, row, 2, 2);
            else
                brq_blit_inventory_tiles(g_brq_inventory_row_icon_a, 23, row, 2, 2);
        } else if (slot->flags & 0x2000) {
            brq_blit_inventory_tiles(g_brq_inventory_row_icon_c, 23, row, 2, 2);
        }
        brq_item_info(slot->key);
        if (selected == row) {
            color = 0x1000;
        } else {
            switch (mode & 0xc000) {
            case BRQ_INVENTORY_MODE_ATTRIBUTE:
                if (brq_check_attribute_action(source, slot))
                    color = 0;
                else
                    color = 0x3000;
                break;
            case BRQ_INVENTORY_MODE_ITEM_PAIR:
                if (brq_check_item_pair(source, slot))
                    color = 0;
                else
                    color = 0x3000;
                break;
            default:
                color = 0;
                break;
            }
        }
        brq_draw_item_name(slot, 25, row, color);
        switch (slot->key & 0xff00) {
        case BRQ_ITEM_KIND_WEAPON:
            stats.power = 0;
            stats.attack = 0;
            brq_add_weapon_stats(&stats, slot, 1);
            value = (Sint16)stats.power + stats.attack;
            if (value > 99) value = 99;
            if (value < -99) value = -99;
            brq_blit_inventory_tiles(&g_brq_inventory_row_symbols[1], 38, row + 1, 1, color | 1);
            if (value < 0) {
                brq_blit_inventory_tiles(g_brq_inventory_row_symbols, 39, row + 1, 1, color | 1);
                brq_draw_inventory_value(-value, 40, row, color);
            } else {
                brq_draw_inventory_value(value, 39, row, color);
            }
            break;
        case BRQ_ITEM_KIND_CONSUMABLE:
            break;
        case BRQ_ITEM_KIND_ARMOR:
            stats.power = 0;
            stats.armor = 0;
            brq_add_equipment_stats(&stats, slot, 1);
            value = (Sint16)stats.power + stats.armor;
            if (value > 99) value = 99;
            if (value < -99) value = -99;
            brq_blit_inventory_tiles(&g_brq_inventory_row_symbols[2], 38, row + 1, 1, color | 1);
            if (value < 0) {
                brq_blit_inventory_tiles(g_brq_inventory_row_symbols, 39, row + 1, 1, color | 1);
                brq_draw_inventory_value(-value, 40, row, color);
            } else {
                brq_draw_inventory_value(value, 39, row, color);
            }
            break;
        }
    }
    if (selected == 23) {
        color = 0x1000;
    } else {
        switch (mode & 0xc000) {
        case BRQ_INVENTORY_MODE_ATTRIBUTE:
            if (brq_check_attribute_action(source, NULL))
                color = 0;
            else
                color = 0x3000;
            break;
        case BRQ_INVENTORY_MODE_ITEM_PAIR:
            if (brq_check_item_pair(source, NULL))
                color = 0;
            else
                color = 0x3000;
            break;
        default:
            color = 0;
            break;
        }
    }
    text_draw_string(BRQ_MENU_TEXT(0x576), 25, 24, color, 0);
}

/* 06075e48 */
Uint16 brq_draw_item_name(BrqInventorySlot *slot, Uint16 column, Uint16 row, Uint16 mode)
{
    Uint32 keys;
    Uint16 index, x;
    BrqItemInfo *info;

    if (slot->flags & 0x8000) {
        if ((slot->key & 0xff00) == 0xd00 && slot->key != 0xd18 &&
            brq_last_attribute_row(slot)) {
            keys = brq_item_attribute_keys(slot);
            info = brq_item_info(keys);
            column = text_draw_string(BRQ_MENU_TEXT(*info->name), column, row, mode, 0) - 2;
            info = brq_item_info(keys >> 16);
            x = text_draw_string(BRQ_MENU_TEXT(*info->name), column, row, mode, 0);
            return x;
        } else {
            info = brq_item_info(slot->key);
            column = text_draw_string(BRQ_MENU_TEXT(*info->name), column, row, mode, 0);
            switch (slot->key & 0xff00) {
            case BRQ_ITEM_KIND_CONSUMABLE:
                brq_set_message_number(slot->level);
                column = text_draw_string(BRQ_MENU_TEXT(0x986), column, row, mode, 0);
                break;
            case BRQ_ITEM_KIND_STATUS:
            case BRQ_ITEM_KIND_STATUS_ALT:
                if (slot->flags & 0x1000)
                    column = text_draw_string(BRQ_MENU_TEXT(0xfde), column, row, mode, 0);
                break;
            case BRQ_ITEM_KIND_CLASS:
                brq_blit_inventory_tiles(g_brq_inventory_class_12_level_mark, column, row + 1, 1, mode | 1);
                column++;
                brq_draw_inventory_value(slot->level, column, row, mode);
                column += 2;
                break;
            case BRQ_ITEM_KIND_ATTRIBUTE_EMBEDDED:
                if (slot->key == 0xd15) {
                    brq_blit_inventory_tiles(g_brq_inventory_attribute_level_mark, column, row + 1, 1, mode | 1);
                    column++;
                    brq_draw_inventory_value(slot->level, column, row, mode);
                    column += 2;
                }
                break;
            }
        }
        return column;
    } else {
        index = (slot->key >> 8) - 1;
        return text_draw_string(g_brq_inventory_item_names[index], column, row, mode, 0);
    }
}

void brq_preview_inventory_item(Uint16 cursor, Uint16 mode)
{
    BrqInventorySlot *slot;
    Uint16 column, flags;

    brq_clear_tile_rect(1, 12, 23, 26);
    text_reset_glyph_cursor(62);
    if (mode & 0xc000) {
        slot = brq_item_at_cursor(g_brq_item_cursor);
        column = brq_draw_item_name(slot, 3, 12, 0);
        text_draw_string(BRQ_MENU_TEXT(0xaa), column, 12, 0, 0);
    }
    if ((cursor & 0xff) != 0xff) {
        slot = brq_item_at_cursor(cursor);
        if (mode == 0xd12)
            flags = 1;
        else if (mode & 0x4000)
            flags = 2;
        else if (mode & 0x8000)
            flags = 3;
        else
            flags = 0;
        brq_draw_inventory_item_stats(slot, flags);
    }
}

/* A null slot shows the player. Page zero is the overview; subsequent pages
 * describe individual attributes. Bit 15 requests the heading only. */
void brq_draw_inventory_item_stats(BrqInventorySlot *slot, Uint16 flags)
{
    BrqEquipStats stats;
    Uint16 x, y, value, key;
    Uint16 separator;
    BrqItemInfo *info;

    if (slot) {
        x = brq_draw_item_name(slot, 3, 14, 0x1000);
        if ((flags & 0x7fff) == 1)
            text_draw_string(BRQ_MENU_TEXT(0x296), x, 14, 0x1000, 0);
        else if ((flags & 0x7fff) == 2)
            text_draw_string(BRQ_MENU_TEXT(0x4d2), x, 14, 0, 0);
        else if ((flags & 0x7fff) == 3)
            text_draw_string(BRQ_MENU_TEXT(0x3d4), x, 14, 0, 0);
        if (slot->flags & BRQ_ITEM_IDENTIFIED)
            value = 1;
        else
            value = 0;
    } else {
        if ((flags & 0x7fff) == 2 || (flags & 0x7fff) == 3) {
            text_draw_string(BRQ_MENU_TEXT(0x576), 4, 14, 0x1000, 0);
            x = 8;
            if ((flags & 0x7fff) == 2)
                text_draw_string(BRQ_MENU_TEXT(0x4d2), x, 14, 0, 0);
            else if ((flags & 0x7fff) == 3)
                text_draw_string(BRQ_MENU_TEXT(0x3d4), x, 14, 0, 0);
        } else if (!ATTRIBUTE_PAGE) {
            x = text_draw_string(BRQ_MENU_TEXT(0x5c), 3, 16, 0, 0);
            x = text_draw_string(BRQ_MENU_TEXT(0xa0), x, 16, 0, 0);
            y = 16;
            value = (g_brq_objects->flags >> 16) & 0xfff8;
            separator = 0;
            while (value) {
                if (value & 0x100) {
                    x = text_draw_string(BRQ_MENU_TEXT(0x62), x, y, 0, 0);
                    value &= ~0x100;
                    separator = 1;
                } else if (value & 0x200) {
                    if (separator & 1) {
                        separator = 2;
                    } else {
                        x = text_draw_string(BRQ_MENU_TEXT(0x66), x, y, 0, 0);
                        value &= ~0x200;
                        separator = 1;
                    }
                } else if (value & 0x400) {
                    if (separator & 1) {
                        separator = 2;
                    } else {
                        x = text_draw_string(BRQ_MENU_TEXT(0x6c), x, y, 0, 0);
                        value &= ~0x400;
                        separator = 1;
                    }
                } else if (value & 0x800) {
                    if (separator & 1) {
                        separator = 2;
                    } else {
                        x = text_draw_string(BRQ_MENU_TEXT(0x70), x, y, 0, 0);
                        value &= ~0x800;
                        separator = 1;
                    }
                } else if (value & 0x1000) {
                    if (separator & 1) {
                        separator = 2;
                    } else {
                        x = text_draw_string(BRQ_MENU_TEXT(0x82), x, y, 0, 0);
                        value &= ~0x1000;
                        separator = 1;
                    }
                } else if (value & 0x2000) {
                    if (separator & 1) {
                        separator = 2;
                    } else {
                        x = text_draw_string(BRQ_MENU_TEXT(0x76), x, y, 0, 0);
                        value &= ~0x2000;
                        separator = 1;
                    }
                } else if (value & 0x4000) {
                    if (separator & 1) {
                        separator = 2;
                    } else {
                        x = text_draw_string(BRQ_MENU_TEXT(0x7c), x, y, 0, 0);
                        value &= ~0x4000;
                        separator = 1;
                    }
                }
                if (separator == 2) {
                    x = text_draw_string(BRQ_MENU_TEXT(0xa4), x, y, 0, 0);
                    separator = 0;
                }
                if (x > 16) {
                    x = 3;
                    y += 2;
                }
            }
            if (BRQ_PLAYER->flags & 4) {
                if (separator == 1)
                    x = text_draw_string(BRQ_MENU_TEXT(0xa4), x, y, 0, 0);
                if (x > 16) {
                    x = 3;
                    y += 2;
                }
                x = text_draw_string(BRQ_MENU_TEXT(0x92), x, y, 0, 0);
            }
            if (x == 9 && y == 16)
                text_draw_string(BRQ_MENU_TEXT(0x9a), x, y, 0, 0);
            value = BRQ_PLAYER->run_count - 1;
            if ((Sint16)value < 0) {
                text_draw_string(BRQ_MENU_TEXT(0xa8), 15, 22, 0, 0);
                brq_set_message_number(-value);
            } else {
                if (value) text_draw_string(BRQ_MENU_TEXT(0xa6), 15, 22, 0, 0);
                brq_set_message_number(value);
            }
            text_draw_string(g_brq_inventory_stat_separator, 17, 22, 0, 0);
        }
        value = 1;
    }
    if (value) {
        if (ATTRIBUTE_PAGE) {
            key = brq_attribute_at(slot, ATTRIBUTE_PAGE);
            info = brq_item_info(key);
            text_draw_string(BRQ_MENU_TEXT(*info->name), 4, 16, 0x1000, 0);
            y = 18;
        } else {
            if (slot) {
                key = slot->key;
                info = brq_item_info(key);
            } else {
                key = 0;
                info = NULL;
            }
            y = 16;
        }
        switch (key & 0xff00) {
        case BRQ_ITEM_KIND_WEAPON:
            stats.power = 0;
            stats.attack = 0;
            brq_add_weapon_stats(&stats, slot, 0);
            x = text_draw_string(BRQ_MENU_TEXT(0x594), 3, 16, 0, 0);
            brq_set_message_number(stats.power);
            x = text_draw_string(g_brq_inventory_stat_separator, x, 16, 0, 0);
            if (stats.attack > 0) {
                x = text_draw_string(BRQ_MENU_TEXT(0x598), x, 16, 0, 0);
                brq_set_message_number(stats.attack);
                text_draw_string(g_brq_inventory_stat_separator, x, 16, 0, 0);
            } else if (stats.attack < 0) {
                x = text_draw_string(BRQ_MENU_TEXT(0x59a), x, 16, 0, 0);
                brq_set_message_number(-stats.attack);
                text_draw_string(g_brq_inventory_stat_separator, x, 16, 0, 0);
            }
            y += 2;
            break;
        case BRQ_ITEM_KIND_ARMOR:
            stats.power = 0;
            stats.armor = 0;
            brq_add_equipment_stats(&stats, slot, 0);
            x = text_draw_string(BRQ_MENU_TEXT(0x98e), 3, 16, 0, 0);
            brq_set_message_number(stats.power);
            x = text_draw_string(g_brq_inventory_stat_separator, x, 16, 0, 0);
            if (stats.armor > 0) {
                x = text_draw_string(BRQ_MENU_TEXT(0x598), x, 16, 0, 0);
                brq_set_message_number(stats.armor);
                text_draw_string(g_brq_inventory_stat_separator, x, 16, 0, 0);
            } else if (stats.armor < 0) {
                x = text_draw_string(BRQ_MENU_TEXT(0x59a), x, 16, 0, 0);
                brq_set_message_number(-stats.armor);
                text_draw_string(g_brq_inventory_stat_separator, x, 16, 0, 0);
            }
            y += 2;
            break;
        }
        if (flags & 0x8000) return;
        if (info) {
            if (!ATTRIBUTE_PAGE && (slot->key & 0xff00) == 0xd00 && slot->key != 0xd18 &&
                brq_last_attribute_row(slot)) {
                text_draw_string(BRQ_MENU_TEXT(*info->name), 4, y, 0x1000, 0);
                y += 2;
            }
            switch (key) {
            case BRQ_INVENTORY_KEY_WEAPON_TARGET_A:
            case BRQ_INVENTORY_KEY_WEAPON_TARGET_B:
            case BRQ_INVENTORY_KEY_WEAPON_TARGET_C:
                value = info->targets[5];
                break;
            case BRQ_INVENTORY_KEY_ARMOR_TARGET_A:
            case BRQ_INVENTORY_KEY_ARMOR_TARGET_B:
            case BRQ_INVENTORY_KEY_ARMOR_TARGET_C:
                value = info->targets[3];
                break;
            case BRQ_ITEM_KIND_ACCESSORY + 0x0002:
            case BRQ_ITEM_KIND_ACCESSORY + 0x0003:
            case BRQ_ITEM_KIND_ACCESSORY + 0x0005:
                value = slot->level;
                break;
            case BRQ_ITEM_KIND_STATUS + 0x0001:
                value = *info->targets;
                break;
            case BRQ_ITEM_KIND_STATUS_ALT + 0x0001:
            case BRQ_ITEM_KIND_STATUS_ALT + 0x0002:
            case BRQ_ITEM_KIND_STATUS_ALT + 0x0004:
                value = *info->targets;
                break;
            case BRQ_INVENTORY_KEY_ATTRIBUTE_HP:
                if (slot)
                    value = slot->hp_bonus;
                else
                    value = BRQ_PLAYER->attr_hp_bonus;
                break;
            case BRQ_INVENTORY_KEY_ATTRIBUTE_VITALITY:
                if (slot)
                    value = slot->vitality_bonus;
                else
                    value = BRQ_PLAYER->attr_vitality_bonus;
                break;
            case BRQ_INVENTORY_KEY_ATTRIBUTE_ATTACK:
                if (slot)
                    value = slot->attack_bonus;
                else
                    value = BRQ_PLAYER->attr_attack_bonus;
                break;
            case BRQ_INVENTORY_KEY_ATTRIBUTE_DEFENSE:
                if (slot)
                    value = slot->defense_bonus;
                else
                    value = BRQ_PLAYER->attr_defense_bonus;
                break;
            case BRQ_INVENTORY_KEY_ATTRIBUTE_LUCK:
                if (slot)
                    value = slot->luck_bonus;
                else
                    value = BRQ_PLAYER->attr_luck_bonus;
                break;
            case BRQ_INVENTORY_KEY_ATTRIBUTE_EMBEDDED:
                /* Show the embedded item followed by its extra attribute, if any. */
                separator = 0xd00 | slot->stored_attribute;
                info = brq_item_info(separator);
                x = text_draw_string(BRQ_MENU_TEXT(*info->name), 3, y, 0, 0) - 2;
                if (brq_last_attribute_row(slot)) {
                    value = slot->key;
                    slot->key = separator;
                    info = brq_item_info(brq_item_attribute_keys(slot) >> 16);
                    slot->key = value;
                    x = text_draw_string(BRQ_MENU_TEXT(*info->name), x, y, 0, 0) - 2;
                }
                info = brq_item_info(key);
                text_draw_string(BRQ_MENU_TEXT(*info->name), x, y, 0, 0);
                value = 0xffff;
                break;
            default:
                value = 0;
                break;
            }
            if (value != (Uint16)-1) {
                brq_set_message_number(value);
                text_draw_string(BRQ_MENU_TEXT(info->name[1]), 3, y, 0, 0);
            }
        }
        value = brq_attribute_at(slot, 0);
        if (value) {
            if (ATTRIBUTE_PAGE) {
                brq_blit_inventory_tiles(g_brq_inventory_left_arrow, 1, 14, 2, 2);
                if (ATTRIBUTE_PAGE == value) {
                    brq_blit_inventory_tiles(g_brq_inventory_blank_icon, 21, 14, 2, 2);
                } else {
                    brq_blit_inventory_tiles(g_brq_inventory_right_arrow, 21, 14, 2, 2);
                    if (g_brq_pad_trigger == 0x80) {
                        aaa_play_sfx(0xaa09, 0, NULL);
                        ATTRIBUTE_PAGE++;
                    }
                }
                if (g_brq_pad_trigger == 8) {
                    aaa_play_sfx(0xaa09, 0, NULL);
                    ATTRIBUTE_PAGE--;
                }
            } else {
                brq_blit_inventory_tiles(g_brq_inventory_blank_icon, 1, 14, 2, 2);
                brq_blit_inventory_tiles(g_brq_inventory_right_arrow, 21, 14, 2, 2);
                if (g_brq_pad_trigger == 0x80) {
                    aaa_play_sfx(0xaa09, 0, NULL);
                    ATTRIBUTE_PAGE++;
                }
            }
        } else {
            brq_blit_inventory_tiles(g_brq_inventory_blank_icon, 1, 14, 2, 2);
            brq_blit_inventory_tiles(g_brq_inventory_blank_icon, 21, 14, 2, 2);
        }
    } else if (!(flags & 0x8000)) {
        text_draw_string(BRQ_MENU_TEXT(0x58a), 3, 16, 0, 0);
    }
}

/* Index zero counts the entries; other indices select a one-based key. */
Uint16 brq_attribute_at(BrqInventorySlot *slot, Uint16 index)
{
    Uint16 count = 0;
    Uint16 group;
    Uint32 bit, skip, attributes;

    if (slot)
        group = slot->parasite;
    else
        group = BRQ_PLAYER->condition;
    if (group && ++count == index)
        return 0x900 | group;
    if (slot) {
        if (slot->key == 0xd18)
            return count;
        skip = brq_attribute_key_mask(slot->key);
        group = slot->attribute;
        attributes = slot->attributes;
    } else {
        skip = 0;
        group = BRQ_PLAYER->attribute_id;
        attributes = BRQ_PLAYER->attributes;
    }
    if (group) {
        bit = 1;
        do {
            if ((attributes & bit) && bit != skip && ++count == index)
                return brq_first_attribute_key(bit);
            if (bit & 0x800000)
                break;
            bit <<= 1;
        } while (1);
    }
    return count;
}
