#ifndef __TEST_H
#define __TEST_H

#include <hb_bpu.h>

#ifdef __cplusplus
extern "C" {
#endif

int32_t bpu_core_num_test(void);
int32_t bpu_core_type_test(void);
int32_t bpu_open_close_valid_core_test(void);
int32_t bpu_open_invalid_core_test(uint32_t core_mask);
int32_t bpu_close_invalid_core_test(uint32_t core_mask);
int32_t bpu_core_all_cap_test(void);
int32_t bpu_core_set_task_user_id_test(void);
int32_t bpu_core_task_bind_prio_test(void);
int32_t bpu_core_task_bind_group_test(void);
int32_t bpu_coremask_wait_test(void);
int32_t bpu_coremask_wait_task_test(void);
int32_t bpu_multi_coremask_process_task_test(void);
int32_t bpu_task_cancel_test(void);
int32_t bpu_task_modify_prio_test(void);
int32_t bpu_task_get_assigned_core_test(void);
int32_t bpu_set_group_prop_test(uint32_t group, uint32_t prop);
int32_t bpu_set_power_test(uint32_t core_index, uint32_t status);
int32_t bpu_set_clock_test(void);
int32_t bpu_get_frq_level_num_test(uint32_t core_index, int32_t *level_num);
int32_t bpu_get_frq_level_test(uint32_t core_index, int32_t *level_num);
int32_t bpu_set_frq_level_test(uint32_t core_index, int32_t level);
int32_t bpu_fault_test(void);
int32_t bpu_log_test(void);
hb_bpu_err_t bpu_version_test(void);
hb_bpu_err_t bpu_est_time_test(uint32_t core_index, uint32_t prio, uint64_t *time);
int32_t bpu_pac_test(void);
int32_t bpu_pac_alloc_test(void);
hb_bpu_err_t bpu_cpu_mem_alloc_test(void);
hb_bpu_err_t bpu_mem_alloc_cache_test(uint32_t bpu_cache_flag);
hb_bpu_err_t bpu_mem_alloc_coherence_test(void);
hb_bpu_err_t bpu_mem_copy_test(void);
hb_bpu_err_t bpu_mem_verify_test(uint32_t mem_type);
hb_bpu_err_t bpu_mem_cacheable_test(uint32_t status);
int32_t bpu_mem_phyaddr_test(uint32_t status);
int32_t bpu_mem_register_test(void);
int32_t bpu_mem_map_test(void);
int32_t bpu_mem_cache_debug_test(void);
int32_t bpu_mem_fault_test(void);
int32_t bpu_framework_sys_test(void);
int32_t bpu_framework_sys_core_num_test(void);
int32_t bpu_framework_sys_ratio_test(void);
int32_t bpu_framework_group_ratio_test(void);
int32_t bpu_framework_fault_test(void);
int32_t bpu_core_module_insmod_test(void);
int32_t bpu_core_module_test(void);
int32_t bpu_core_sys_test(uint32_t core_index);
int32_t bpu_core_task_time_test(uint32_t core_index ,char *sys_name);
int32_t bpu_core_suspend_test(void);
int32_t bpu_core_dts_test(void);
int32_t bpu_core_reset_test(void);
int32_t bpu_core_fault_test(void);
int32_t bpu_hw_io_multi_core_test(void);
int32_t bpu_hw_io_fault_test(void);
int32_t bpu_stl_inject_test(void);
int32_t bpu_task_graph_test(void);
int32_t bpu_comm_cores_delay_test(void);
int32_t bpu_comm_acore_delay_test(void);
int32_t bpu_fw_mem_test(void);
int32_t bpu_fw_vm_mem_test(void);
int32_t bpu_fw_dma_mem_test(void);
int32_t bpu_fw_boot_test(void);
int32_t bpu_fw_hp_boot_test(void);
int32_t bpu_fw_watchdog_test(void);
int32_t bpu_fw_fault_test(void);
int32_t bpu_fw_crash_test(void);
int32_t bpu_fw_main_misc_test(void);
int32_t bpu_fw_piopt_test(void);
hb_bpu_err_t bpu_fw_frq_test(uint32_t core_index, int32_t level);
int32_t bpu_fw_stl_test(void);
















#ifdef __cplusplus
}
#endif

#endif

