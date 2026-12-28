/* Record flags cleared after load, and backup RAM directory names. */
#include "baroque/brq_player.h"

Uint8 *g_brq_record_reset_flags[23] = {
    &BRQ_PLAYER->records[2].data[4], &BRQ_PLAYER->records[2].data[5],
    &BRQ_PLAYER->records[8].data[0], &BRQ_PLAYER->records[8].data[2],
    &BRQ_PLAYER->records[16].data[0], &BRQ_PLAYER->records[27].data[0],
    &BRQ_PLAYER->records[27].data[1], &BRQ_PLAYER->records[27].data[4],
    &BRQ_PLAYER->records[27].data[6], &BRQ_PLAYER->records[13].data[7],
    &BRQ_PLAYER->records[14].data[9], &BRQ_PLAYER->records[6].data[13],
    &BRQ_PLAYER->records[26].data[7], &BRQ_PLAYER->records[4].data[16],
    &BRQ_PLAYER->records[4].data[17], &BRQ_PLAYER->records[4].data[18],
    &BRQ_PLAYER->records[4].data[19], &BRQ_PLAYER->records[4].data[24],
    &BRQ_PLAYER->records[4].data[25], &BRQ_PLAYER->records[4].data[26],
    &BRQ_PLAYER->records[4].data[27], &BRQ_PLAYER->records[20].data[4],
    &BRQ_PLAYER->records[27].data[11]
};

/* The slot digit is replaced in-place. Comments are half-width kana. */
Uint8 g_brq_save_filename[12] = "BAROQUE___0";
Uint8 g_brq_system_save_comment[12] = "\xbc\xbd\xc3\xd1\xc3\xde\xb0\xc0";
Uint8 g_brq_game_save_comment[12] = "\xb9\xde\xb0\xd1\xc3\xde\xb0\xc0";
