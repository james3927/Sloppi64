/* Sloppi64 (GPL-3) shim for mupen64plus' m64p_types.h: only the rollback types rmgk_gekko.cpp and
 * RollbackNetcode.hpp use. Sloppi has no m64p core; rmgk_core_shim.cpp fills these from its own sim tick. */
#ifndef SRD_RMGK_SHIM_M64P_TYPES_H
#define SRD_RMGK_SHIM_M64P_TYPES_H

#include <stdint.h>

typedef struct
{
    uint64_t ai_fifo_pop_count;
    uint64_t ai_fifo_pop_us;
    uint64_t ai_push_samples_count;
    uint64_t ai_push_samples_us;
    uint64_t ai_raise_interrupt_count;
    uint64_t ai_raise_interrupt_us;
    uint64_t ai_set_frequency_count;
    uint64_t ai_set_frequency_us;
    uint64_t cached_code_full_invalidate_count;
    uint64_t cached_code_range_invalidate_count;
    uint64_t cheats_us;
    uint32_t cp0_count_after;
    uint32_t cp0_count_before;
    uint32_t cp0_last_addr_after;
    uint32_t cp0_last_addr_before;
    uint32_t current_frame_after;
    uint32_t current_frame_before;
    int32_t delay_slot_after;
    int32_t delay_slot_before;
    uint64_t dynarec_block_invalidate_count;
    int32_t dynarec_cycle_count_after;
    int32_t dynarec_cycle_count_before;
    uint64_t dynarec_dynamic_linker_count;
    uint64_t dynarec_dynamic_linker_ds_count;
    uint64_t dynarec_dynamic_linker_ds_us;
    uint64_t dynarec_dynamic_linker_us;
    uint64_t dynarec_full_invalidate_count;
    uint64_t dynarec_get_addr_32_count;
    uint64_t dynarec_get_addr_count;
    uint64_t dynarec_get_addr_ht_count;
    uint64_t dynarec_get_addr_us;
    uint64_t dynarec_invalidate_us;
    uint32_t dynarec_pcaddr_after;
    uint32_t dynarec_pcaddr_before;
    int32_t dynarec_pending_exception_after;
    int32_t dynarec_pending_exception_before;
    uint64_t dynarec_range_invalidate_count;
    uint64_t dynarec_recompile_count;
    uint64_t dynarec_recompile_us;
    int32_t dynarec_stop_after;
    int32_t dynarec_stop_before;
    uint64_t dynarec_verify_dirty_count;
    uint64_t dynarec_verify_dirty_us;
    uint32_t emumode;
    uint32_t hidden_begin_cp0_count;
    uint32_t hidden_begin_current_frame;
    int32_t hidden_begin_cycle_count;
    uint32_t hidden_begin_next_interrupt;
    uint32_t hidden_begin_pc;
    int32_t hidden_begin_pending_exception;
    int32_t hidden_begin_stop;
    uint64_t input_us;
    uint64_t interrupt_ai_count;
    uint64_t interrupt_ai_us;
    uint64_t interrupt_check_count;
    uint64_t interrupt_check_us;
    uint64_t interrupt_compare_count;
    uint64_t interrupt_compare_us;
    uint64_t interrupt_count;
    uint64_t interrupt_dp_count;
    uint64_t interrupt_dp_us;
    uint32_t interrupt_max_type;
    uint64_t interrupt_max_us;
    uint64_t interrupt_pi_count;
    uint64_t interrupt_pi_us;
    uint64_t interrupt_rsp_dma_count;
    uint64_t interrupt_rsp_dma_us;
    uint64_t interrupt_rsp_task_count;
    uint64_t interrupt_rsp_task_us;
    uint64_t interrupt_si_count;
    uint64_t interrupt_si_us;
    uint64_t interrupt_sp_count;
    uint64_t interrupt_sp_us;
    uint64_t interrupt_us;
    uint64_t interrupt_vi_count;
    uint64_t interrupt_vi_us;
    uint32_t load_before_cp0_count;
    uint32_t load_before_current_frame;
    int32_t load_before_cycle_count;
    uint32_t load_before_next_interrupt;
    uint32_t load_before_pc;
    int32_t load_before_pending_exception;
    int32_t load_before_stop;
    uint32_t load_probe_cp0_count;
    uint32_t load_probe_current_frame;
    int32_t load_probe_cycle_count;
    uint32_t load_probe_next_interrupt;
    uint32_t load_probe_pc;
    int32_t load_probe_pending_exception;
    int32_t load_probe_stop;
    uint64_t netplay_us;
    uint64_t new_frame_us;
    uint32_t next_interrupt_after;
    uint32_t next_interrupt_before;
    int output_flags;
    uint64_t pacing_us;
    uint64_t pause_us;
    uint32_t pc_after;
    uint32_t pc_before;
    uint64_t pif_controller_reads;
    uint64_t pif_input_callback_us;
    uint64_t pif_sync_count;
    uint64_t pif_sync_us;
    uint64_t r4300_us;
    uint32_t resume_probe_cp0_count;
    uint32_t resume_probe_current_frame;
    int32_t resume_probe_cycle_count;
    uint32_t resume_probe_next_interrupt;
    uint32_t resume_probe_pc;
    int32_t resume_probe_pending_exception;
    int32_t resume_probe_stop;
    uint64_t total_us;
    uint64_t vi_us;
} m64p_rollback_run_frame_stats;

typedef struct
{
    int (*begin_frame)(void* user_data);
    int (*end_frame)(void* user_data);
    void (*pace_before_present)(void* user_data);
    void (*visible_frame_complete)(void* user_data, const m64p_rollback_run_frame_stats* stats);
    void* user_data;
    int pacing_trace_enabled;
} m64p_rollback_execute_callbacks;

#endif
