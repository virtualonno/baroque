#if !defined(SATURN_PER_WORK_H)
#define SATURN_PER_WORK_H

#include "saturn/per.h"

/* The SMPC returns one status byte per physical port. The driver splits
 * its two nibbles before publishing the port and device buffers. */
#define PER_DONE     1
#define PER_MORE     2
#define PER_ERROR    3
#define PER_STOPPED  4
#define PER_RECORD_SIZE (PER_PAYLOAD + 2)
#define PER_OREG_START (&SMPC_OREG(0))
#define PER_OREG_END   (&SMPC_SR)

extern Uint8 g_per_command[3];
extern Uint8 g_per_toggle;
extern Uint8 g_per_mode;
extern Uint8 g_per_interval;
extern Uint16 g_per_capacity;
extern Uint8 g_per_payload;
extern Uint8 *g_per_work;
extern Sint32 g_per_count;
extern Sint32 g_per_frame;
extern Uint8 *g_per_previous;
extern Uint8 *g_per_current;
extern Uint8 *g_per_swap;
extern Uint8 *g_per_buffer;
extern Uint8 g_per_stride;
extern volatile Uint8 *g_per_source;
extern Uint8 *g_per_tail;
extern Uint8 g_per_clock_read;
extern Uint8 g_per_clock_a[7];
extern Uint8 g_per_clock_b;
extern Uint8 *g_per_clock;
extern PerPortInfo g_per_port_a[2];
extern PerPortInfo g_per_port_b[2];
extern PerPortInfo *g_per_old_ports;
extern PerPortInfo *g_per_ports;
extern PerPortInfo *g_per_swap_ports;
extern Sint32 g_per_reset_count;
extern volatile Uint8 *g_per_cursor;
extern Sint32 g_per_port;
extern Sint32 g_per_port_count;
extern Uint8 g_per_state;
extern Sint32 g_per_remain;
extern Sint32 g_per_last_remain;
extern Uint8 g_per_copy_size;
extern Uint8 g_per_data_size;
extern Uint8 g_per_copy_left;
extern Uint8 g_per_skip_left;
extern Uint8 g_per_read_id;
extern Uint8 g_per_read_length;
extern Uint8 g_per_read_data;
extern Uint8 g_per_continue_data;
extern Uint8 g_per_store_data;
extern Uint8 g_per_skip_data;
extern Uint8 g_per_clock_valid;
extern Uint8 g_per_reset;
extern volatile Uint8 g_per_system_valid;
extern Uint8 *g_per_old_clock;
extern PerSystemInfo g_per_system;
extern Uint8 g_per_timeout;

#define PER_COMMAND         g_per_command
#define PER_TOGGLE          g_per_toggle
#define PER_MODE            g_per_mode
#define PER_INTERVAL        g_per_interval
#define PER_CAPACITY        g_per_capacity
#define PER_PAYLOAD         g_per_payload
#define PER_WORK            g_per_work
#define PER_COUNT           g_per_count
#define PER_FRAME           g_per_frame
#define PER_PREVIOUS        g_per_previous
#define PER_CURRENT         g_per_current
#define PER_SWAP            g_per_swap
#define PER_BUFFER          g_per_buffer
#define PER_STRIDE          g_per_stride
#define PER_SOURCE          g_per_source
#define PER_TAIL            g_per_tail
#define PER_CLOCK_READ      g_per_clock_read
#define PER_CLOCK_A         g_per_clock_a
#define PER_CLOCK_B         (&g_per_clock_b)
#define PER_CLOCK           g_per_clock
#define PER_PORT_A          g_per_port_a
#define PER_PORT_B          g_per_port_b
#define PER_OLD_PORTS       g_per_old_ports
#define PER_PORTS           g_per_ports
#define PER_SWAP_PORTS      g_per_swap_ports
#define PER_RESET_COUNT     g_per_reset_count
#define PER_CURSOR          g_per_cursor
#define PER_PORT            g_per_port
#define PER_PORT_COUNT      g_per_port_count
#define PER_STATE           g_per_state
#define PER_REMAIN          g_per_remain
#define PER_LAST_REMAIN     g_per_last_remain
#define PER_COPY_SIZE       g_per_copy_size
#define PER_DATA_SIZE       g_per_data_size
#define PER_COPY_LEFT       g_per_copy_left
#define PER_SKIP_LEFT       g_per_skip_left
#define PER_READ_ID         g_per_read_id
#define PER_READ_LENGTH     g_per_read_length
#define PER_READ_DATA       g_per_read_data
#define PER_CONTINUE_DATA   g_per_continue_data
#define PER_STORE_DATA      g_per_store_data
#define PER_SKIP_DATA       g_per_skip_data
#define PER_CLOCK_VALID     g_per_clock_valid
#define PER_RESET           g_per_reset
#define PER_SYSTEM_VALID    g_per_system_valid
#define PER_OLD_CLOCK       g_per_old_clock
#define PER_SYSTEM          g_per_system
#define PER_TIMEOUT         g_per_timeout

#define PER_CLEAR_PORTS(p) do { \
    (p)[0].status = 0xF0;       \
    (p)[0].count = 0;           \
    (p)[1].status = 0xF0;       \
    (p)[1].count = 0;           \
} while (0)

void PER_CheckCapacity(void);
void PER_CheckPage(void);
void PER_BufferData(volatile Uint8 *end);
void PER_CopyData(void);
void PER_ResetReader(void);
Sint32 PER_RequestData(void);
void PER_FillMissing(void);
void PER_SetId(Uint8 id);
void PER_SetLength(Uint8 length);
void PER_RestoreData(void);
Uint32 PER_GetMask(void);
void PER_SetMask(Uint32 mask);
void PER_IntBack(void);

#endif
