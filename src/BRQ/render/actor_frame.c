#include "baroque/brq_internal.h"
#include "baroque/render.h"
#include "baroque/brq_object.h"
#include "baroque/sys.h"
#include "baroque/brq_player.h"
#include "baroque/brq_vram.h"

enum {
    BRQ_FRAME_DIRECTION_QUARTER = 4,
    BRQ_FRAME_DIRECTION_EIGHTH = 8,
    BRQ_ACTOR_TYPE_SPECIAL_A = 29,
    BRQ_ACTOR_TYPE_SPECIAL_B = 44,
    BRQ_ACTOR_TYPE_SPECIAL_C = 54
};

typedef struct BrqFramePart {
    const BrqMesh *model;
    Vec3Fx angles, offset, scale;
    Uint16 flags;
} BrqFramePart;

typedef struct BrqCompositeFrame {
    const BrqMesh *model;
    BrqFramePart *parts;
    Uint16 count;
} BrqCompositeFrame;

struct BrqSpriteImage;

/* 0605db90 */
void brq_draw_actor_frame(BrqObject *object)
{
    Vec3Fx scale, offset;
    BrqObjectStats *stats = brq_object_stats(object);
    Uint16 type = brq_object_type(object);
    Uint16 check = 1, flags;
    Sint16 texture, palette;
    Uint16 count;
    const BrqMesh *model;
    Sint32 parent;
    BrqCompositeFrame *frame;
    BrqFramePart *part;

    if (type == BRQ_ACTOR_TYPE_COMPOSITE || type == BRQ_ACTOR_TYPE_PLAYER) {
        if (*(const SaturnSint32Alias *)stats->frame_image > 0x06000000)
            check = 0;
    }
    if ((check || (g_brq_objects->flags & 0x20000000)) && !brq_in_view(object))
        return;
    if (type <= BRQ_ACTOR_TYPE_EFFECT_LIMIT && (g_brq_objects->flags & 0x20000000)) {
        brq_stage_actor_sprites(object, 0);
        return;
    }
    if (stats->frame)
        brq_stage_actor_image(object, (const struct BrqSpriteImage *)stats->frame);
    texture = stats->type & 255;
    palette = texture - 98;
    if (object->flags & 4)
        scale.x = -object->scale.x;
    else
        scale.x = object->scale.x;
    scale.y = object->scale.y;
    scale.z = object->scale.z;
    if (stats->frame_image & 1) {
        frame = (BrqCompositeFrame *)(stats->frame_image & ~1UL);
        model = frame->model;
        part = frame->parts;
        count = frame->count;
        parent = brq_submit_unhidden_actor(object, 0, model, &object->angles,
                                          (Vec3Fx *)&object->x, &scale, texture, palette, 0, 0x2000);
        if (!parent)
            return;
        do {
            if (object->flags & 4) {
                scale.x = MTH_Mul(-part->scale.x, object->scale.x);
                offset.x = -part->offset.x;
            } else {
                scale.x = MTH_Mul(part->scale.x, object->scale.x);
                offset.x = part->offset.x;
            }
            scale.y = MTH_Mul(part->scale.y, object->scale.y);
            scale.z = MTH_Mul(part->scale.z, object->scale.z);
            offset.y = part->offset.y;
            offset.z = part->offset.z;
            brq_submit_unhidden_actor(object, parent, part->model, &part->angles, &offset,
                                      &scale, texture, palette, 0, part->flags);
            part++;
        } while (--count);
    } else if (*(const SaturnSint32Alias *)stats->frame_image > 0x06000000) {
        aaa_submit_mesh_node(NULL, *(RenderMesh **)stats->frame_image, &object->angles, (Vec3Fx *)&object->x,
                         &object->scale, texture, palette, NULL, 0);
        if (type == BRQ_ACTOR_TYPE_COMPOSITE)
            aaa_submit_mesh_node(NULL, ((RenderMesh **)stats->frame_image)[1], &object->angles,
                             (Vec3Fx *)&object->x, &object->scale, 0, 0, NULL, 0);
    } else {
        switch (type) {
        case BRQ_ACTOR_TYPE_SPECIAL_A:
        case BRQ_ACTOR_TYPE_SPECIAL_B:
        case BRQ_ACTOR_TYPE_SPECIAL_C:
            flags = 0;
            break;
        default:
            flags = 0x2000;
            break;
        }
        if (!brq_submit_unhidden_actor(object, 0, (BrqMesh *)stats->frame_image, &object->angles,
                                       (Vec3Fx *)&object->x, &scale, texture, palette, 0, flags))
            return;
    }
    if (stats->frame)
        stats->frame = NULL;
}

/* 0605de30 */
void brq_reset_object_params(BrqObject *object)
{
    BrqObjectStats *stats;

    stats = brq_object_stats(object);
    stats->anim_index = 0;
    stats->anim_timer = 1;
    stats->anim_flags = 0xf000;
}

/* 0605de60 */
Uint16 brq_tick_frame_sequence(BrqObject *object, Uint32 sequence)
{
    BrqObjectStats *stats;
    BrqAnimFrame *frame;
    Uint16 duration;
    Uint16 flipped;
    Uint16 result = 0;

    if (sequence & 1) {
        sequence &= ~1UL;
        flipped = 0x4000;
    } else {
        flipped = 0;
    }
    stats = brq_object_stats(object);
    if (!--stats->anim_timer) {
        frame = (BrqAnimFrame *)sequence + stats->anim_index;
        duration = frame->duration;
        if (duration == 0xffff) {
            stats->anim_timer = 1;
            result = 0xffff;
            if (g_brq_objects[0].flags & 0x20000000)
                stats->frame = frame - 1;
        } else {
            duration &= 0xff00;
            if (duration == 0xff00) {
                stats->anim_index = frame->duration & 0xff;
                frame = (BrqAnimFrame *)sequence + stats->anim_index;
            }
            stats->anim_timer = frame->duration;
            stats->anim_index++;
            stats->frame = frame;
            stats->frame_image = frame->image;
            if (flipped & 0x4000)
                stats->frame_image |= 1;
        }
    }
    brq_draw_actor_frame(object);
    return result;
}

/* 0605df2c */
Uint16 brq_tick_directional_frame(BrqObject *object, BrqAnimFrame **sequences, Uint16 flags)
{
    BrqObjectStats *stats;
    BrqAnimFrame *frame;
    Uint16 duration, direction;
    Uint16 result = 0;

    stats = brq_object_stats(object);
    direction = object->heading >> 16;
    direction -= brq_heading_to_object(object, g_brq_objects);
    direction ^= 128;
    switch (flags & 15) {
    case BRQ_FRAME_DIRECTION_QUARTER:
        direction += 32;
        direction &= 255;
        direction >>= 6;
        break;
    case BRQ_FRAME_DIRECTION_EIGHTH:
        direction += 16;
        direction &= 255;
        direction >>= 5;
        break;
    }
    /* Hold the current frame while still tracking the viewing direction. */
    if (flags & 0x8000) {
        stats->anim_timer++;
        if (!stats->anim_index)
            stats->anim_index++;
    }
    if (--stats->anim_timer) {
        frame = sequences[direction] + stats->anim_index - 1;
    } else {
        frame = sequences[direction] + stats->anim_index;
        duration = frame->duration;
        if (duration == 0xffff) {
            stats->anim_timer = 1;
            frame--;
            result = 0xffff;
            if (g_brq_objects[0].flags & 0x20000000)
                stats->anim_flags |= 0x8000;
        } else {
            duration &= 0xff00;
            if (duration == 0xff00) {
                stats->anim_index = frame->duration & 255;
                frame = sequences[direction] + stats->anim_index;
            }
            stats->anim_timer = frame->duration;
            stats->anim_index++;
            stats->anim_flags |= 0x8000;
        }
    }
    if (stats->anim_flags != direction) {
        stats->anim_flags = direction;
        stats->frame = frame;
        stats->frame_image = frame->image;
        if (flags & 0x4000)
            stats->frame_image |= 1;
    }
    object->flags &= ~4;
    switch (flags & 15) {
    case BRQ_FRAME_DIRECTION_QUARTER:
        if (stats->anim_flags == 1)
            object->flags |= 4;
        break;
    case BRQ_FRAME_DIRECTION_EIGHTH:
        if (stats->anim_flags && stats->anim_flags <= 3 &&
            sequences[stats->anim_flags] == sequences[8 - stats->anim_flags])
            object->flags |= 4;
        break;
    }
    brq_draw_actor_frame(object);
    return result;
}

/* 0605e10c */
void brq_stage_actor_image(BrqObject *object, const BrqSpriteImage *image)
{
    const BrqSpritePart *part = image->parts;
    BrqObjectStats *stats;
    BrqSprCharTbl *tbl;
    Uint16 slot, region, palette, size;
    Uint32 dest, colors;

    stats = brq_object_stats(object);
    slot = stats->type & 255;
    palette = slot - 98;
    region = stats->type >> 8;
    colors = g_brq_sprite_regions[region].end;
    /* Alternate VRAM banks so the current sprite stays visible during upload. */
    if (object->flags & 0x80) {
        dest = stats->sprite_addr;
    } else {
        dest = stats->sprite_addr + 0x1c000;
    }
    object->flags ^= 0x80;
    tbl = &g_spr_characters[slot];
    do {
        tbl->mode = 8;
        size = (part->width * part->height) >> 1;
        SPR_2SetPalette(palette, (const Rgb15 *)(colors + part->palette * 32), 1);
        palette++;
        tbl->addr = dest >> 3;
        tbl->xy_size = ((part->width << 5) & 0x3f00) | part->height;
        SCL_QueueCopy((Uint8 *)dest, (const Uint8 *)(g_brq_sprite_regions[region].start + part->offset), size);
        dest += (size + 31) & 0xffe0;
        tbl++;
        part++;
    } while (part->width);
}

/* 0605e254 */
void brq_stage_actor_sprites(BrqObject *object, Uint16 stage_only)
{
    Vec3Fx scale;
    BrqObjectStats *stats;
    const BrqSpritePart *part;
    BrqSprCharTbl *tbl;
    Uint16 slot, palette, size, type;
    Uint32 dest, colors;

    stats = brq_object_stats(object);
    palette = stats->type;
    palette &= 255;
    slot = palette;
    palette -= 98;
    part = g_brq_actor_sprite_parts;
    colors = g_brq_actor_palette_offsets[0] + 0x20e000;
    if (object->flags & 0x80) {
        dest = stats->sprite_addr;
    } else {
        dest = stats->sprite_addr + 0x1c000;
    }
    object->flags ^= 0x80;
    tbl = &g_spr_characters[slot];
    do {
        tbl->mode = 8;
        size = (part->width * part->height) >> 1;
        SPR_2SetPalette(palette, (const Rgb15 *)(colors + part->palette * 32), 1);
        palette++;
        tbl->addr = dest >> 3;
        tbl->xy_size = ((part->width << 5) & 0x3f00) | part->height;
        SCL_QueueCopy((Uint8 *)dest, BRQ_LWRAM_ACTOR_SPRITES_AT(part->offset), size);
        dest += (size + 31) & 0xffe0;
        tbl++;
        part++;
    } while (part->width);
    if (!stage_only) {
        type = brq_object_type(object);
        if (type <= 26) {
            type = (type - 1) * 2;
            scale.x = g_brq_actor_scales[type];
            scale.y = g_brq_actor_scales[type + 1];
            scale.z = FIXED_ONE;
        } else {
            scale.x = scale.y = scale.z = FIXED_ONE;
        }
        brq_submit_unhidden_actor(object, 0, g_brq_floor_item_mesh, NULL, (Vec3Fx *)&object->x, &scale,
                                  slot, slot - 98, 0, 0);
    }
}

/* 0605e410 */
void brq_dma_actor_parts(BrqObject *object, const BrqSpritePart *part)
{
    BrqObjectStats *stats;
    BrqSprCharTbl *tbl;
    Uint16 slot, region, palette;
    Uint16 size;
    struct { Uint32 address; } dest;
    Uint32 colors;
    Uint16 aligned;

    stats = brq_object_stats(object);
    slot = stats->type & 255;
    palette = slot - 98;
    region = stats->type >> 8;
    colors = g_brq_sprite_regions[region].end;
    /* Alternate VRAM banks so the current sprite stays visible during upload. */
    if (object->flags & 0x80) {
        dest.address = stats->sprite_addr;
    } else {
        dest.address = stats->sprite_addr + 0x1c000;
    }
    object->flags ^= 0x80;
    tbl = &g_spr_characters[slot];
    do {
        tbl->mode = 8;
        size = (Uint16)((part->width * part->height) >> 1);
        SPR_2SetPalette(palette, (const Rgb15 *)(colors + part->palette * 32), 1);
        palette++;
        tbl->addr = dest.address >> 3;
        tbl->xy_size = ((part->width << 5) & 0x3f00) | part->height;
        DMA_CpuAllCopy4((Uint32 *)dest.address,
                        (const Uint32 *)(g_brq_sprite_regions[region].start + part->offset), size >> 2);
        while (DMA_CpuAllResult() == 2) {}
        aligned = (size + 31) & 0xffe0;
        dest.address += aligned;
        tbl++;
        part++;
    } while (part->width);
}
