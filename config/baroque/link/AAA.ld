OUTPUT_FORMAT("coff-sh")
OUTPUT_ARCH(sh)
ENTRY(_aaa_entry)

SECTIONS {
    . = 0x06004000;

    /* COFF input sections start on longword boundaries. Halfword-ending
       modules use .balignw 4,0 to make that same alignment visible in the
       object. Plain .align in SH text would emit an extra NOP instead. */
    .text : {
        start.o(.text)
        boot.o(.text)
        render_params.o(.text)
        scene.o(.text)
        render_pipeline.o(.text)
        audio.o(.text)
        adx_player.o(.text)
        adx_playback.o(.text)
        adx_stream_api.o(.text)
        adx_sound_pool.o(.text)
        adx_snd.o(.text)
        adx_stream.o(.text)
        adx_hdr.o(.text)
        adx_ring.o(.text)
        adx_command.o(.text)
        adx_pd.o(.text)
        adx_header_fields.o(.text)
        adx_unpack.o(.text)
        adx_cd.o(.text)
        adx_open.o(.text)
        gfs_util.o(.text)
        adx_file.o(.text)
        adx_load.o(.text)
        task_sync.o(.text)
        task_start.o(.text)
        task_switch.o(.text)
        per_frame.o(.text)
        per.o(.text)
        spr_init.o(.text)
        spr_display.o(.text)
        spr.o(.text)
        spr_close.o(.text)
        spr_command.o(.text)
        spr_dma.o(.text)
        scl_table.o(.text)
        scl_util.o(.text)
        scl_transfer.o(.text)
        scl_display.o(.text)
        scl_schedule.o(.text)
        scl_map.o(.text)
        scl_config.o(.text)
        scl_page.o(.text)
        scl_plane.o(.text)
        scl_plane_copy.o(.text)
        scl_scroll.o(.text)
        scl_color.o(.text)
        scl_rotation.o(.text)
        fixed.o(.text)
        trig.o(.text)
        dma_channel.o(.text)
        dma_interrupt.o(.text)
        dma_halfword.o(.text)
        dma_copy.o(.text)
        dma_result.o(.text)
        per_sample.o(.text)
        gfs_init.o(.text)
        gfs_directory.o(.text)
        gfs_file.o(.text)
        gfs_read.o(.text)
        gfs_async.o(.text)
        gfs_error.o(.text)
        gfs_work.o(.text)
        gfs.o(.text)
        gfs_volume.o(.text)
        gfs_poll.o(.text)
        gfs_access.o(.text)
        gfs_drive.o(.text)
        gfs_source.o(.text)
        gfs_mount.o(.text)
        gfs_iso.o(.text)
        gfs_record.o(.text)
        gfs_transfer.o(.text)
        gfs_prepare.o(.text)
        gfs_copy.o(.text)
        gfs_buffer.o(.text)
        gfs_reader.o(.text)
        gfs_partition.o(.text)
        gfs_cd_init.o(.text)
        gfs_cd_request.o(.text)
        gfs_cd_server.o(.text)
        gfs_cd_step.o(.text)
        gfs_cd.o(.text)
        dma_scu.o(.text)
        dma.o(.text)
        int_entries.o(.text)
        int_set_vector.o(.text)
        int_vector.o(.text)
        int_dispatch.o(.text)
        cdc_host.o(.text)
        cdc_drive.o(.text)
        cdc_filter.o(.text)
        cdc_play.o(.text)
        cdc_sector.o(.text)
        cdc_file.o(.text)
        cdc_status.o(.text)
        csh.o(.text)
        snd.o(.text)
        dsp.o(.text)
        main_ctors.o(.text)
        ashiftrt.o(.text)
        sdivsi3.o(.text)
        ashiftrt_n.o(.text)
        lshiftrt.o(.text)
        udivsi3.o(.text)
        memcpy.o(.text)
        memset.o(.text)
        memcmp.o(.text)
        strncmp.o(.text)
        strncpy.o(.text)
        atexit.o(.text)
        malloc.o(.text)
        mallocr.o(.text)
        sbrkr.o(.text)
        syscalls.o(.text)
        trap.o(.text)
        abort.o(.text)
        raise.o(.text)
        signalr.o(.text)
        ashiftlt.o(.text)
        image_end.o(.text)
    }

    . = ALIGN(16);
    .data : {
        per_frame.o(.data)
        audio.o(.data)
        adx_command.o(.data)
        spr_init.o(.data)
        boot.o(.data)
    }

    . = ALIGN(16);
    .bss (NOLOAD) : {
        _aaa_audio_bss = .;
        gfs_util.o(.b0)
        audio.o(.bss)
        audio.o(.cbss)
        . = ALIGN(8);
        adx_snd.o(.b0)
        . = ALIGN(16);
        adx_snd.o(.b1)
        . = ALIGN(8);
        adx_snd.o(.b2)
        . = ALIGN(8);
        adx_snd.o(.b3)
        _aaa_per_frame_bss = .;
        per_frame.o(.bss)
        per_frame.o(.cbss)
        _aaa_per_bss = .;
        per.o(.bss)
        per.o(.cbss)
        _aaa_spr_display_bss = .;
        spr_display.o(.bss)
        spr_display.o(.cbss)
        _aaa_spr_init_bss = .;
        spr_init.o(.bss)
        spr_init.o(.cbss)
        _aaa_scl_transfer_bss = .;
        scl_transfer.o(.bss)
        scl_transfer.o(.cbss)
        . = . + 0x04;
        scl_transfer.o(.b0)
        _aaa_per_sample_bss = .;
        per_sample.o(.bss)
        per_sample.o(.cbss)
        . = . + 0x08;
        per_sample.o(.b0)
        . = . + 0x04;
        per_sample.o(.b2)
        _aaa_gfs_copy_bss = .;
        gfs_copy.o(.bss)
        gfs_copy.o(.cbss)
        _aaa_dma_scu_bss = .;
        dma_scu.o(.bss)
        dma_scu.o(.cbss)
        . = ALIGN(8);
        dma_scu.o(.b0)
        _aaa_cdc_host_bss = .;
        cdc_host.o(.bss)
        cdc_host.o(.cbss)
        _aaa_cdc_status_bss = .;
        cdc_status.o(.bss)
        cdc_status.o(.cbss)
        _aaa_snd_bss = .;
        snd.o(.bss)
        snd.o(.cbss)
        _aaa_ctors_bss = .;
        main_ctors.o(.bss)
        _aaa_syscalls_bss = .;
        syscalls.o(.bss)
        _aaa_boot_common = .;
        boot.o(.cbss)
        . = . + 0x40;
        boot.o(.b0)
        boot.o(.xbss)
        _aaa_render_params_common = .;
        render_params.o(.cbss)
        . = . + 0x28;
        render_params.o(.b0)
        . = . + 0x08;
        render_params.o(.b1)
        . = . + 0x0E;
        render_params.o(.b2)
        . = ALIGN(16);
        render_params.o(.b3)
        . = . + 0x28;
        render_params.o(.b4)
        . = ALIGN(16);
        render_params.o(.b5)
        . = . + 0x0C;
        scene.o(.b0)
        . = . + 0x44;
        scene.o(.b1)
        . = . + 0x0C;
        scene.o(.b2)
        . = ALIGN(16);
        scene.o(.b3)
        . = . + 0x08;
        scene.o(.b4)
        . = . + 0x0C;
        scene.o(.b5)
        . = ALIGN(16);
        _aaa_audio_common = .;
        audio.o(COMMON)
        audio.o(.xbss)
        . = ALIGN(16);
        adx_snd.o(.b5)
        . = ALIGN(16);
        audio.o(.b1)
        . = ALIGN(16);
        audio.o(.b2)
        . = ALIGN(16);
        audio.o(.b3)
        . = ALIGN(16);
        audio.o(.b4)
        . = . + 0x10;
        audio.o(.b5)
        . = ALIGN(16);
        adx_snd.o(.b4)
        . = ALIGN(16);
        adx_snd.o(.cbss)
        _aaa_adx_player_common = .;
        adx_player.o(COMMON)
        adx_player.o(.cbss)
        adx_player.o(.xbss)
        _aaa_adx_stream_common = .;
        adx_stream.o(COMMON)
        adx_stream.o(.xbss)
        _aaa_adx_sound_pool_common = .;
        adx_sound_pool.o(COMMON)
        adx_sound_pool.o(.xbss)
        _aaa_adx_hdr_common = .;
        adx_hdr.o(COMMON)
        adx_hdr.o(.xbss)
        _aaa_adx_ring_common = .;
        adx_ring.o(COMMON)
        adx_ring.o(.xbss)
        _aaa_adx_command_common = .;
        adx_command.o(COMMON)
        adx_command.o(.xbss)
        _aaa_adx_pd_common = .;
        adx_pd.o(COMMON)
        adx_pd.o(.xbss)
        _aaa_adx_cd_common = .;
        adx_cd.o(COMMON)
        adx_cd.o(.xbss)
        . = ALIGN(16);
        adx_cd.o(.b0)
        adx_cd.o(.b1)
        . = ALIGN(16);
        adx_cd.o(.b2)
        . = ALIGN(16);
        _aaa_task_start_common = .;
        task_start.o(COMMON)
        task_start.o(.xbss)
        . = . + 0x0C;
        task_start.o(.b0)
        . = . + 0x04;
        task_start.o(.b1)
        . = . + 0x0C;
        task_start.o(.b2)
        . = . + 0x08;
        task_start.o(.b3)
        _aaa_per_frame_common = .;
        per_frame.o(COMMON)
        per_frame.o(.xbss)
        _aaa_per_common = .;
        per.o(COMMON)
        per.o(.xbss)
        . = ALIGN(16);
        _aaa_spr_init_common = .;
        spr_init.o(COMMON)
        spr_init.o(.xbss)
        . = ALIGN(16);
        spr_init.o(.b0)
        . = ALIGN(16);
        spr_init.o(.b1)
        . = ALIGN(16);
        spr_init.o(.b2)
        . = ALIGN(16);
        spr_init.o(.b3)
        . = ALIGN(16);
        _aaa_scl_transfer_common = .;
        scl_transfer.o(COMMON)
        scl_transfer.o(.xbss)
        . = ALIGN(16);
        scl_transfer.o(.b5)
        . = . + 0x0C;
        scl_transfer.o(.b1)
        . = . + 0x08;
        scl_transfer.o(.b2)
        . = . + 0x0E;
        scl_transfer.o(.b3)
        . = . + 0x0E;
        scl_transfer.o(.b4)
        _aaa_dma_interrupt_common = .;
        dma_interrupt.o(COMMON)
        dma_interrupt.o(.xbss)
        . = ALIGN(8);
        dma_interrupt.o(.b1)
        . = ALIGN(8);
        dma_interrupt.o(.b2)
        . = . + 0x08;
        dma_interrupt.o(.b0)
        . = ALIGN(16);
        _aaa_per_sample_common = .;
        per_sample.o(COMMON)
        per_sample.o(.xbss)
        . = . + 0x08;
        per_sample.o(.b1)
        . = . + 0x04;
        _aaa_gfs_init_common = .;
        gfs_init.o(COMMON)
        gfs_init.o(.xbss)
        _aaa_gfs_async_common = .;
        gfs_async.o(COMMON)
        gfs_async.o(.xbss)
        _aaa_gfs_source_common = .;
        gfs_source.o(COMMON)
        gfs_source.o(.xbss)
        _aaa_gfs_common = .;
        gfs.o(COMMON)
        gfs.o(.xbss)
        _aaa_gfs_cd_init_common = .;
        gfs_cd_init.o(COMMON)
        gfs_cd_init.o(.xbss)
        _aaa_gfs_cd_request_common = .;
        gfs_cd_request.o(COMMON)
        gfs_cd_request.o(.xbss)
        _aaa_int_vector_common = .;
        int_vector.o(COMMON)
        int_vector.o(.xbss)
        _aaa_snd_common = .;
        snd.o(COMMON)
        snd.o(.xbss)
        . = ALIGN(8);
        _aaa_errno_common = .;
        sbrkr.o(COMMON)
        signalr.o(COMMON)
        syscalls.o(COMMON)
    }
}

/* The startup descriptor and newlib agree on the section bounds. */
_g_aaa_data_begin = ADDR(.data);
_g_aaa_data_limit = ADDR(.data) + SIZEOF(.data);
_g_aaa_bss_begin = ADDR(.bss);
_end = ADDR(.bss) + SIZEOF(.bss);

/* Empty libgcc constructor and destructor lists. */
___ctors = ADDR(.data);
___ctors_end = ADDR(.data);
___dtors = ADDR(.data);
___dtors_end = ADDR(.data);

/* Relocatable interior entry points within assembly routines. */
_TASK_Dispatch = _TASK_Schedule + 0x52;
_TASK_MasterIdleLoop = _TASK_SlaveEntry + 0x2A;
_TASK_SwitchMaster = _TASK_SlaveEntry + 0xA0;
_TASK_SwitchSlave = _TASK_SlaveEntry + 0x134;
_MTH_Cross = _MTH_Dot + 0x10;

/* Resident work areas are C-owned; only the hardware DMA arena is absolute. */
_g_spr_dma_table = 0x060FC000;
