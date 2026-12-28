OUTPUT_FORMAT("coff-sh")
OUTPUT_ARCH(sh)
ENTRY(_cpk_overlay_entry)

INCLUDE "link/aaa_syms.ld"

SECTIONS {
    . = 0x06058000;

    /* Each input is a whole COFF section. ld aligns halfword-ending
       sections to a longword. Only the missing Cinepak spans are reserved. */
    .text : {
        movie_main.o(.text)
        movie_vdp.o(.text)
        movie_pixels.o(.text)
        movie_spr.o(.text)
        movie_mem.o(.text)
        movie_bup_util.o(.text)
        bup_rtc.o(.text)
        backup_helpers.o(.text)
        movie_menu.o(.text)
        slot_select.o(.text)
        name_display.o(.text)
        name_entry.o(.text)
        name_controls.o(.text)
        movie_slots.o(.text)
        slot_actions.o(.text)
        backup_save.o(.text)
        menu_prompts.o(.text)
        record_view.o(.text)
        menu_options.o(.text)
        backup_resume.o(.text)
        menu_buttons.o(.text)
        movie_records.o(.text)

        cpk_err.o(.text)
        cpk_mng.o(.text)
        cpk_snd.o(.text)
        cpk_pcm_bridge.o(.text)
        cpk_finish.o(.text)
        cpk_create_memory.o(.text)
        cpk_destroy_memory.o(.text)
        cpk_task.o(.text)
        cpk_lib.o(.text)
        cpk_load.o(.text)
        cpk_time_scale.o(.text)
        cpk_status.o(.text)
        cpk_disp_time.o(.text)
        cpk_frame_ready.o(.text)
        cpk_complete_disp.o(.text)
        cpk_write_buffer.o(.text)
        cpk_memory.o(.text)
        cpk_memory_load.o(.text)
        cpk_preload_header.o(.text)
        cpk_channels.o(.text)
        cpk_transfer.o(.text)
        cpk_stock.o(.text)
        cpk_debug_buffer.o(.text)
        cpk_debug.o(.text)
        cpk_debug_log.o(.text)
        cpk_slave.o(.text)
        cpk_slave_start.o(.text)
        cpk_slave_loop.o(.text)
        cpk_frt.o(.text)
        cpk_timer.o(.text)
        cpk_elapsed_samples.o(.text)
        cpk_play_times.o(.text)
        cpk_byte_time.o(.text)
        cpk_tables.o(.text)
        cpk_codebook.o(.text)
        cpk_key.o(.text)
        cpk_draw.o(.text)
        cpk_run_jobs.o(.text)
        cpk_serial.o(.text)
        cpk_single_batch.o(.text)
        cpk_execute.o(.text)
        cpk_jobs.o(.text)
        cpk_dispatch.o(.text)
        cpk_frame.o(.text)
        cpk_raw.o(.text)
        cpk_bits.o(.text)
        cpk_fill_words.o(.text)
        cpk_copy.o(.text)
        cpk_move_words.o(.text)
        cpk_move.o(.text)
        cpk_rotate.o(.text)
        cpk_dsp.o(.text)
        cpk_create_stream.o(.text)
        cpk_destroy_stream.o(.text)
        cpk_stream_alloc.o(.text)
        cpk_stream.o(.text)
        cpk_stream_task.o(.text)
        cpk_stream_read.o(.text)
        cpk_stream_preload.o(.text)
        cpk_stream_stock.o(.text)
        cpk_decode16.o(.text)

        movie_display.o(.text)
        movie_display.rotation.o(.text)
        movie_display.commands.o(.text)
        dma_cpu.o(.text)
        dma_copy.o(.text)

        dp_bit.o(.text)
        lshrdi3.o(.text)
        muldi3.o(.text)
        fp_bit.o(.text)
        mulsi3.o(.text)
        overlay_tail.o(.text)
    }

    . = ALIGN(16);
    .data : {
        movie_main.o(.data)
        name_entry.o(.data)
        movie_menu.o(.data)
        movie_records.o(.data)
        movie_spr.o(.data)
        cpk_pcm_bridge.o(.data)
        movie_display.o(.data)
    }

    . = ALIGN(16);
    .bss (NOLOAD) : {
        movie_main.o(.bss)
        movie_pixels.o(.bss)
        movie_bup_util.o(.cbss)
        cpk_frt.o(.cbss)
        cpk_execute.o(.cbss)
        cpk_frame.o(.cbss)
        movie_display.o(.bss)
        movie_display.rotation.o(.bss)
        dp_bit.o(.bss)
        fp_bit.o(.bss)
        movie_vdp.o(.cbss)
        movie_pixels.o(.cbss)

        . = ALIGN(16);
        movie_mem.o(.b0)
        . = ALIGN(16);
        movie_mem.o(.b1)
        . = ALIGN(16);
        movie_mem.o(.b2)
        . = ALIGN(16);
        movie_mem.o(.b3)
        movie_mem.o(.b4)
        . = ALIGN(16);
        movie_mem.o(.b5)

        . = ALIGN(16);
        movie_menu.o(.b0)
        . = ALIGN(8);
        movie_menu.o(.b1)

        . = ALIGN(16);
        movie_main.o(.b0)
        . = ALIGN(16);
        movie_main.o(.b1)
        . = ALIGN(8);
        movie_main.o(.b2)
        . = ALIGN(16);
        movie_main.o(.b3)
        . = ALIGN(16);
        movie_main.o(.b4)

        . = ALIGN(16);
        movie_spr.o(.b0)
        . = ALIGN(8);
        movie_spr.o(.b1)
        . = ALIGN(16);
        movie_spr.o(.b2)
        . = ALIGN(16);
        movie_spr.o(.b3)

        cpk_mng.o(.cbss)
        . = ALIGN(8);
        cpk_mng.o(.b0)
        cpk_tables.o(.cbss)

        . = ALIGN(16);
        movie_display.o(.b0)
        . = ALIGN(16);
        movie_display.o(.b1)
        . = ALIGN(16);
        movie_display.o(.b2)
        . = ALIGN(16);
        movie_display.o(.b3)
        . = ALIGN(8);
        movie_display.o(.b4)
        . = ALIGN(8);
        movie_display.o(.b5)

        . = ALIGN(16);
        movie_display.commands.o(.b0)

        . = ALIGN(16);
        movie_display.rotation.o(.b0)
        . = ALIGN(8);
        movie_display.rotation.o(.b1)
        . = ALIGN(16);
        movie_display.rotation.o(.b2)
        . = ALIGN(16);
        movie_display.rotation.o(.b3)
        . = ALIGN(16);
        movie_display.rotation.o(.b4)
        . = ALIGN(8);
        movie_display.rotation.o(.b5)
    }

    _g_cpk_slv_func_uc = ABSOLUTE(_g_cpk_slv_func + 0x20000000);
}
