#include "test.h"
#include <iostream>
#include "hb_bpu_mem.h"
#include "gtest/gtest.h"

using namespace testing;

#define J6E_BPU_TEST   (1)
// #define J6P_BPU_TEST   (1)
// #define J6E_EVM_TEST   (1)


class BPUTest : public testing::Test {
protected:
	static void SetUpTestCase() {
		std::cout << "Setup CaseTest BPUTest" << std::endl;
	}

	static void TearDownTestCase() {
		std::cout << "Tear down CaseTest BPUTest" << std::endl;
	}

public:
	void SetUp() override {
		// init
		;
	}

	void TearDown() override {
		// deinit
		;
	}
};

#ifdef J6E_BPU_TEST
TEST_F(BPUTest, bpu_unprocess_task_cancel_test_case) 
{
	ASSERT_EQ(0, bpu_unprocess_task_cancel_test());
}

TEST_F(BPUTest, bpu_process_done_task_cancel_test_case) 
{
	ASSERT_EQ(0, bpu_process_done_task_cancel_test());
}

TEST_F(BPUTest, bpu_mem_alloc_coherence_test_case) 
{
	ASSERT_EQ(0, bpu_mem_alloc_coherence_test());
}

TEST_F(BPUTest, bpu_hbmem_alloc_cache_test_case) 
{
	ASSERT_EQ(0, bpu_hbmem_alloc_cache_test(100));
}

TEST_F(BPUTest, bpu_task_bind_test_case) 
{
	ASSERT_EQ(0, bpu_task_bind_test());
	ASSERT_EQ(-1, bpu_task_bind_invailed_data_test());
	ASSERT_EQ(-1, bpu_task_bind_free_task_test());
}

TEST_F(BPUTest, bpu_mem_alloc_test_case) 
{
	//QT-S04-API-00060
	ASSERT_EQ(0, bpu_mem_alloc_test(BPU_NON_CACHEABLE, 0x1));
	//QT-S04-API-00061
	ASSERT_EQ(0, bpu_mem_alloc_test(BPU_CACHEABLE, 0x1));
	//QT-S04-API-00062
	ASSERT_EQ(0, bpu_mem_alloc_test(BPU_CONHERENCE, 0x1));
	//QT-S04-API-00063
	// ASSERT_EQ(-1, bpu_mem_alloc_test(BPU_NON_CACHEABLE, 0xffffffff));
	// //QT-S04-API-00064
	// ASSERT_EQ(-1, bpu_mem_alloc_test(BPU_CACHEABLE, 0xffffffff));
	// //QT-S04-API-00065
	// //QT-S04-API-00067
	// ASSERT_EQ(-1, bpu_mem_alloc_test(BPU_CONHERENCE, 0xffffffff));
	// //QT-S04-API-00066
	// ASSERT_EQ(-1, bpu_mem_alloc_test(3, 0xffffffff));

}

// TEST_F(BPUTest, bpu_cpu_mem_alloc_with_label_test_case) 
// {
// 	char *buff = NULL;
// 	// QT-S04-API-00077 ~ QT-S04-API-000109
// 	ASSERT_EQ(-1, bpu_cpu_mem_alloc_with_label_test(BPU_CACHEABLE, 0x0, "label_test"));
// 	ASSERT_EQ(0, bpu_cpu_mem_alloc_with_label_test(BPU_CACHEABLE, 0x1, "label_test"));
// 	ASSERT_EQ(0, bpu_cpu_mem_alloc_with_label_test(BPU_NON_CACHEABLE, 0x1, "label_test"));
// 	ASSERT_EQ(0, bpu_cpu_mem_alloc_with_label_test(BPU_CONHERENCE, 0x1, "label_test"));
// 	ASSERT_EQ(0, bpu_cpu_mem_alloc_with_label_test(BPU_CONHERENCE, 0x1, buff));
// 	ASSERT_EQ(-1, bpu_cpu_mem_alloc_with_label_test(BPU_CACHEABLE, 0xffffffff, "label_test"));
// 	ASSERT_EQ(-1, bpu_cpu_mem_alloc_with_label_test(BPU_NON_CACHEABLE, 0xffffffff, "label_test"));
// 	ASSERT_EQ(-1, bpu_cpu_mem_alloc_with_label_test(BPU_CONHERENCE, 0xffffffff, "label_test"));
// 	ASSERT_EQ(-1, bpu_cpu_mem_alloc_with_label_test(3, 0xffffffff, "label_test"));
// }

TEST_F(BPUTest, bpu_mem_is_cacheable_test_case) 
{
	// QT-S04-API-00114 ~ QT-S04-API-000115
	ASSERT_EQ(1, bpu_mem_is_cacheable_test(BPU_CACHEABLE));
	ASSERT_EQ(0, bpu_mem_is_cacheable_test(BPU_NON_CACHEABLE));
	ASSERT_EQ(0, bpu_mem_is_cacheable_test(BPU_CONHERENCE));
}

TEST_F(BPUTest, bpu_task_free_test_case) 
{
	ASSERT_EQ(-1, bpu_task_multiple_free_test());
	ASSERT_EQ(-1, bpu_task_free_invailed_test());
}

TEST_F(BPUTest, bpu_task_set_id_test_case) 
{
	ASSERT_EQ(-1, bpu_task_set_id_test(0x0));
	ASSERT_EQ(0, bpu_task_set_id_test(0x1));

	ASSERT_EQ(0, bpu_task_set_id_test(0x7fffffff));
	ASSERT_EQ(0, bpu_task_set_id_test(0x80000000));
	ASSERT_EQ(0, bpu_task_set_id_test(0xffffffff));

	ASSERT_EQ(-1, bpu_invailed_task_set_id_test(0x0));
	ASSERT_EQ(-1, bpu_invailed_task_set_id_test(0x1));

	ASSERT_EQ(-1, bpu_invailed_task_set_id_test(0x7fffffff));
	ASSERT_EQ(-1, bpu_invailed_task_set_id_test(0x80000000));
	ASSERT_EQ(-1, bpu_invailed_task_set_id_test(0xffffffff));

	ASSERT_EQ(0, bpu_task_get_id_test(0x1));
	ASSERT_EQ(-1, bpu_invailed_task_get_id_test(0x1));
	ASSERT_EQ(0, bpu_task_set_same_id_test(0x1));
}

TEST_F(BPUTest, hb_bpu_task_status_test_case) 
{
	ASSERT_EQ(0, hb_bpu_task_status_test());
	ASSERT_EQ(-1, hb_bpu_get_invailed_task_status_test());
}

TEST_F(BPUTest, hb_bpu_core_process_test_case) 
{
	ASSERT_EQ(0, hb_bpu_core_process_test());
	ASSERT_EQ(-1, hb_bpu_core_process_invailed_core_test());
	ASSERT_EQ(-1, hb_bpu_core_process_invailed_task_test());
}

TEST_F(BPUTest, hb_bpu_task_wait_test_case) 
{
	ASSERT_EQ(0, hb_bpu_core_wait_task_test());
	ASSERT_EQ(-1, hb_bpu_core_wait_invailed_task_test());
}

TEST_F(BPUTest, bpu_task_assigned_core_test_case) 
{
	ASSERT_EQ(0, bpu_task_assigned_core_test());
	ASSERT_EQ(-1, bpu_invailed_task_assigned_core_test());
}

TEST_F(BPUTest, bpu_task_set_alias_test_case) 
{
	ASSERT_EQ(0, bpu_task_set_alias_test());
	ASSERT_EQ(-1, bpu_invailed_task_set_alias_test());
	ASSERT_EQ(-1, bpu_invailed_task_get_alias_test());
}

#endif



TEST_F(BPUTest, bpu_sync_task_process_test) 
{
	ASSERT_EQ(0, bpu_task_modify_prio_test());
}

TEST_F(BPUTest, bpu_trig_task_process_test) 
{
	ASSERT_EQ(0, bpu_coremask_wait_test());
}

TEST_F(BPUTest, bpu_trig_core_process_test) 
{
	ASSERT_EQ(0, bpu_task_set_cb_test());
	ASSERT_EQ(-1, bpu_invailed_task_set_cb_test());
}

TEST_F(BPUTest, bpu_multi_process_test) 
{
	ASSERT_EQ(0, bpu_multi_coremask_process_task_test());
}

TEST_F(BPUTest, bpu_group_process_test) 
{
	unsigned int i;
	//QT-S04-API-00162
	for(i = 0; i < 100; i++){
		ASSERT_EQ(0, bpu_set_group_prop_test(i,i));
	}
	
	//QT-S04-API-00163
	for(i = 101; i < 105; i++){
		ASSERT_EQ(-1, bpu_set_group_prop_test(i,i));
	}
}

TEST_F(BPUTest, bpu_core_num_test) 
{
	int result = bpu_core_num_test();

	ASSERT_GE(result, 0);
	ASSERT_LE(result, 3); 

}

TEST_F(BPUTest, bpu_core_type_test) 
{
	ASSERT_EQ(0, bpu_core_type_test(CHOOSE_BY_CAP));
	ASSERT_EQ(0, bpu_core_type_test(CHOOSE_BY_EST_LOAD));
	ASSERT_EQ(-1, bpu_core_type_test(CHOOSE_BY_UNKNOWN));
}

TEST_F(BPUTest, bpu_open_close_valid_core_test) 
{
	int i = 0;
	//QT-S04-API-00164 ~ QT-S04-API-00174
	for (i = 0; i < 0x10;i++){
		if(i & 0x1) {
			ASSERT_EQ(0 , bpu_open_invalid_core_test(i));
			ASSERT_EQ(0 , bpu_close_invalid_core_test(i));
		} 
	}

	ASSERT_EQ(0, bpu_open_close_valid_core_test());
}

TEST_F(BPUTest, bpu_open_close_invalid_core_test) 
{
	int i = 0;
	//QT-S04-API-00164 ~ QT-S04-API-00174
	for (i = 0; i < 0x10;i++){
		if(i & 0x1) {
			ASSERT_EQ(0 , bpu_open_invalid_core_test(i));
			ASSERT_EQ(0 , bpu_close_invalid_core_test(i));
		} else{
			ASSERT_EQ(-1, bpu_open_invalid_core_test(i));
			ASSERT_EQ(-1 , bpu_close_invalid_core_test(i));
		}
	}

	ASSERT_EQ(0, bpu_open_close_valid_core_test());
}

TEST_F(BPUTest, bpu_core_all_cap_test) 
{
	uint32_t cap; 
	int32_t result; 
	//QT-S04-API-00142	QT-S04-API-00144
	result = bpu_core_all_cap_test(0, &cap);
	ASSERT_GE(result, 0);
	ASSERT_LE(result, 65); 

	ASSERT_EQ(-1 , bpu_core_all_cap_test(0, NULL));

}

TEST_F(BPUTest, bpu_core_avl_cap_test) 
{
	uint32_t cap; 
	int32_t result; 
	//QT-S04-API-00142	QT-S04-API-00144
	result = bpu_core_all_cap_test(0, &cap);
	ASSERT_GE(result, 0);
	ASSERT_LE(result, 65); 

}

TEST_F(BPUTest, bpu_core_set_task_user_id_test) 
{
	int i;

	ASSERT_EQ(-1, bpu_core_set_task_user_id_test(0));
	for(i = 1; i < 0x10; i++){
		ASSERT_EQ(0, bpu_core_set_task_user_id_test(i));
		ASSERT_EQ(0, bpu_core_set_same_task_user_id_test(i));
	}
}

TEST_F(BPUTest, bpu_core_task_bind_prio_test) 
{
	unsigned int i;
	for(i = 0; i < 0x10; i++){
		ASSERT_EQ(0, bpu_core_task_bind_prio_test(i));
	}
}

TEST_F(BPUTest, bpu_core_task_bind_group_test) 
{
	unsigned int i;
	for(i = 0; i < 0x10; i++){
		ASSERT_EQ(0, bpu_core_task_bind_group_test(i));
	}
}

TEST_F(BPUTest, bpu_coremask_wait_test) 
{
	ASSERT_EQ(0, bpu_coremask_wait_test());
}

TEST_F(BPUTest, bpu_coremask_wait_task_test) 
{
	ASSERT_EQ(0, bpu_coremask_wait_test());
}

TEST_F(BPUTest, bpu_multi_coremask_process_task_test) 
{
	ASSERT_EQ(0, bpu_multi_coremask_process_task_test());
}

TEST_F(BPUTest, bpu_task_cancel_test) 
{
	ASSERT_EQ(0, bpu_task_cancel_test());
}

TEST_F(BPUTest, bpu_task_modify_prio_test) 
{
	ASSERT_EQ(0, bpu_task_modify_prio_test());
}

TEST_F(BPUTest, bpu_task_get_assigned_core_test) 
{
	int result = bpu_task_get_assigned_core_test();

	ASSERT_GE(result, 0);
	ASSERT_LE(result, 3); 
}

TEST_F(BPUTest, bpu_set_group_prop_test) 
{
	unsigned int i;
	//QT-S04-API-00162
	for(i = 0; i < 100; i++){
		ASSERT_EQ(0, bpu_set_group_prop_test(i,i));
	}
	
	//QT-S04-API-00163
	for(i = 101; i < 105; i++){
		ASSERT_EQ(-1, bpu_set_group_prop_test(i,i));
	}
}

TEST_F(BPUTest, bpu_set_power_test) 
{
	ASSERT_EQ(0, bpu_open_close_valid_core_test());
}

TEST_F(BPUTest, bpu_set_clock_test) 
{
	// ASSERT_EQ(0, bpu_set_clock_test());
}

TEST_F(BPUTest, bpu_get_frq_level_num_test) 
{
	int32_t level_num;
	ASSERT_EQ(0, bpu_get_frq_level_num_test(0 ,&level_num));
}

TEST_F(BPUTest, bpu_get_frq_level_test) 
{
	int32_t level;
	ASSERT_EQ(0, bpu_get_frq_level_test(0 ,&level));
}

TEST_F(BPUTest, bpu_set_frq_level_test) 
{
	// int32_t level;
	// level = 1;
	// ASSERT_EQ(0, bpu_set_frq_level_test(0 ,level));
}

TEST_F(BPUTest, bpu_fault_test) 
{
	ASSERT_EQ(0, bpu_fault_test());
}


TEST_F(BPUTest, bpu_log_test) 
{
	ASSERT_EQ(0, bpu_log_test(0));
}


TEST_F(BPUTest, bpu_version_test) 
{
	uint32_t major;
	uint32_t minor;
	uint32_t patch;
	uint32_t *buf = NULL;
	
	// QT-S04-API-00131 - QT-S04-API-00132
	ASSERT_EQ(0, bpu_version_test(&major, &minor, &patch));
	ASSERT_EQ(-1, bpu_version_test(buf, buf, buf));
}


// TEST_F(BPUTest, bpu_est_time_test) 
// {
// 	uint32_t core_index = 0;
// 	uint64_t time;
// 	//QT-S04-API-00151	 QT-S04-API-00153	
// 	ASSERT_EQ(0, bpu_est_time_test(core_index, 0, &time));
// 	ASSERT_EQ(0, bpu_est_time_test(core_index, 1, &time));
// 	ASSERT_EQ(0, bpu_est_time_test(core_index, 2, &time));
// 	ASSERT_EQ(0, bpu_est_time_test(core_index, 3, &time));
// 	ASSERT_EQ(-1, bpu_est_time_test(core_index, 3, NULL));
// 	//QT-S04-API-00161
// 	ASSERT_EQ(-1, bpu_est_time_abnormal_test(core_index, 0, &time));
// }

TEST_F(BPUTest, bpu_pac_test) 
{
	ASSERT_EQ(0, bpu_pac_test());
}


TEST_F(BPUTest, bpu_core_mem_alloc_test) 
{
	ASSERT_EQ(0, bpu_mem_alloc_cache_test(BPU_NON_CACHEABLE));
}

TEST_F(BPUTest, bpu_cpu_mem_alloc_test) 
{
	// QT-S04-API-00068
	ASSERT_EQ(-1, bpu_cpu_mem_alloc_test(BPU_CACHEABLE, 0x0));
	// QT-S04-API-00069
	ASSERT_EQ(0, bpu_cpu_mem_alloc_test(BPU_CACHEABLE, 0x1));
	// QT-S04-API-00070
	ASSERT_EQ(0, bpu_cpu_mem_alloc_test(BPU_NON_CACHEABLE, 0x1));
	// QT-S04-API-00071
	ASSERT_EQ(0, bpu_cpu_mem_alloc_test(BPU_CONHERENCE, 0x1));
	// QT-S04-API-00072
	ASSERT_EQ(-1, bpu_cpu_mem_alloc_test(BPU_CACHEABLE, 0xffffffff));
	// QT-S04-API-00073
	ASSERT_EQ(-1, bpu_cpu_mem_alloc_test(BPU_NON_CACHEABLE, 0xffffffff));
	// QT-S04-API-00074
	// QT-S04-API-00076
	ASSERT_EQ(-1, bpu_cpu_mem_alloc_test(BPU_CONHERENCE, 0xffffffff));
	// QT-S04-API-00075
	ASSERT_EQ(-1, bpu_cpu_mem_alloc_test(3, 0xffffffff));
}

TEST_F(BPUTest, bpu_mem_alloc_cache_test) 
{
	ASSERT_EQ(0, bpu_mem_alloc_cache_test(BPU_CACHEABLE));
}

TEST_F(BPUTest, bpu_mem_alloc_coherence_test) 
{
	ASSERT_EQ(0, bpu_mem_alloc_cache_test(BPU_CONHERENCE));
}


TEST_F(BPUTest, bpu_mem_copy_test) 
{
	// QT-S04-API-00116 ~ QT-S04-API-000125
	ASSERT_EQ(0, bpu_mem_copy_test(CPU_TO_BPU));
	ASSERT_EQ(0, bpu_mem_copy_test(BPU_TO_CPU));
	ASSERT_EQ(0, bpu_mem_copy_test(CNN_TO_ARM));
	ASSERT_EQ(0, bpu_mem_copy_test(ARM_TO_CNN));
	ASSERT_EQ(0, bpu_mem_copy_abnormal_test(BPU_TO_CPU));
	ASSERT_EQ(0, bpu_mem_copy_abnormal_test(CPU_TO_BPU));
	ASSERT_EQ(-1, bpu_mem_copy_crossing_boundaries_test(BPU_TO_CPU));
	ASSERT_EQ(-1, bpu_mem_copy_invailed_addr_test(CPU_TO_BPU));
}

TEST_F(BPUTest, bpu_mem_verify_test) 
{
	ASSERT_EQ(0, bpu_mem_verify_test(BPU_NON_CACHEABLE));
	ASSERT_EQ(0, bpu_mem_verify_test(BPU_CACHEABLE));
	ASSERT_EQ(0, bpu_mem_verify_test(BPU_CONHERENCE));
}


TEST_F(BPUTest, bpu_mem_cacheable_test) 
{
	ASSERT_EQ(0, bpu_mem_cacheable_test(BPU_CACHEABLE));
}

TEST_F(BPUTest, bpu_mem_phyaddr_test) 
{
	ASSERT_EQ(0, bpu_mem_phyaddr_test(BPU_NON_CACHEABLE));
}


TEST_F(BPUTest, bpu_mem_register_test) 
{
	//QT-S04-API-00055
	ASSERT_EQ(0, bpu_mem_register_test(BPU_NON_CACHEABLE, 0x1000));
	ASSERT_EQ(0, bpu_mem_register_test(BPU_CACHEABLE, 0x1000));
	ASSERT_EQ(0, bpu_mem_register_test(BPU_CONHERENCE, 0x1000));
	
	//QT-S04-API-00042
	ASSERT_EQ(-1, bpu_mem_register_test(BPU_NON_CACHEABLE, 0x0));
	ASSERT_EQ(-1, bpu_mem_register_test(BPU_CACHEABLE, 0x0));
	ASSERT_EQ(-1, bpu_mem_register_test(BPU_CONHERENCE, 0x0));

	// QT-S04-API-00043
	ASSERT_EQ(0, bpu_mem_register_test(BPU_NON_CACHEABLE, 0x1));
	ASSERT_EQ(0, bpu_mem_register_test(BPU_CACHEABLE, 0x1));
	ASSERT_EQ(0, bpu_mem_register_test(BPU_CONHERENCE, 0x1));

	// QT-S04-API-00044
	ASSERT_EQ(0, bpu_mem_register_test(BPU_NON_CACHEABLE, (1024 * 1024 * 256)));
	ASSERT_EQ(0, bpu_mem_register_test(BPU_CACHEABLE, (1024 * 1024 * 256)));
	ASSERT_EQ(0, bpu_mem_register_test(BPU_CONHERENCE, (1024 * 1024 * 256)));

	// QT-S04-API-00045
	ASSERT_EQ(-1, bpu_mem_register_test(BPU_NON_CACHEABLE, 0xffffffff));
	ASSERT_EQ(-1, bpu_mem_register_test(BPU_CACHEABLE, 0xffffffff));
	ASSERT_EQ(-1, bpu_mem_register_test(BPU_CONHERENCE, 0xffffffff));

	// QT-S04-API-00046
	ASSERT_EQ(-1, bpu_mem_register_odd_address_test(BPU_NON_CACHEABLE, 0));
	ASSERT_EQ(-1, bpu_mem_register_odd_address_test(BPU_CACHEABLE, 0));
	ASSERT_EQ(-1, bpu_mem_register_odd_address_test(BPU_CONHERENCE, 0));

	// QT-S04-API-00047
	ASSERT_EQ(-1, bpu_mem_register_odd_address_test(BPU_NON_CACHEABLE, 0x1));
	ASSERT_EQ(-1, bpu_mem_register_odd_address_test(BPU_CACHEABLE, 0x1));
	ASSERT_EQ(-1, bpu_mem_register_odd_address_test(BPU_CONHERENCE, 0x1));

	// QT-S04-API-00048
	ASSERT_EQ(-1, bpu_mem_register_odd_address_test(BPU_NON_CACHEABLE, (1024 * 1024 * 256)));
	ASSERT_EQ(-1, bpu_mem_register_odd_address_test(BPU_CACHEABLE, (1024 * 1024 * 256)));
	ASSERT_EQ(-1, bpu_mem_register_odd_address_test(BPU_CONHERENCE, (1024 * 1024 * 256)));

	// QT-S04-API-00049
	ASSERT_EQ(-1, bpu_mem_register_odd_address_test(BPU_NON_CACHEABLE, 0xffffffff));
	ASSERT_EQ(-1, bpu_mem_register_odd_address_test(BPU_CACHEABLE, 0xffffffff));
	ASSERT_EQ(-1, bpu_mem_register_odd_address_test(BPU_CONHERENCE, 0xffffffff));

	// QT-S04-API-00050
	ASSERT_EQ(-1, bpu_mem_register_invailed_addr_test(BPU_NON_CACHEABLE, 0));
	ASSERT_EQ(-1, bpu_mem_register_invailed_addr_test(BPU_CACHEABLE, 0));
	ASSERT_EQ(-1, bpu_mem_register_invailed_addr_test(BPU_CONHERENCE, 0));

	// QT-S04-API-00051
	ASSERT_EQ(-1, bpu_mem_register_invailed_addr_test(BPU_NON_CACHEABLE, 0x01));
	ASSERT_EQ(-1, bpu_mem_register_invailed_addr_test(BPU_CACHEABLE, 0x01));
	ASSERT_EQ(-1, bpu_mem_register_invailed_addr_test(BPU_CONHERENCE, 0x01));

	// QT-S04-API-00052
	ASSERT_EQ(-1, bpu_mem_register_invailed_addr_test(BPU_NON_CACHEABLE, (1024 * 1024 * 256)));
	ASSERT_EQ(-1, bpu_mem_register_invailed_addr_test(BPU_CACHEABLE, (1024 * 1024 * 256)));
	ASSERT_EQ(-1, bpu_mem_register_invailed_addr_test(BPU_CONHERENCE, (1024 * 1024 * 256)));

	// QT-S04-API-00053
	ASSERT_EQ(-1, bpu_mem_register_invailed_addr_test(BPU_NON_CACHEABLE, 0xffffffff));
	ASSERT_EQ(-1, bpu_mem_register_invailed_addr_test(BPU_CACHEABLE, 0xffffffff));
	ASSERT_EQ(-1, bpu_mem_register_invailed_addr_test(BPU_CONHERENCE, 0xffffffff));

	// QT-S04-API-00054
	ASSERT_EQ(0, bpu_mem_register_abnormal_test(BPU_NON_CACHEABLE, 0x1000));
	ASSERT_EQ(0, bpu_mem_register_abnormal_test(BPU_CACHEABLE, 0x1000));
	ASSERT_EQ(0, bpu_mem_register_abnormal_test(BPU_CONHERENCE, 0x1000));
}

TEST_F(BPUTest, bpu_mem_map_test) 
{
	ASSERT_EQ(-1, bpu_config_invailed_task_test());
	ASSERT_EQ(-1, bpu_config_free_task_test());
	ASSERT_EQ(0, bpu_task_config_bind_test());
	ASSERT_EQ(0, bpu_task_bind_config_test());
	ASSERT_EQ(0, bpu_config_multiple_task_test());
}

TEST_F(BPUTest, bpu_mem_cache_debug_test) 
{
	ASSERT_EQ(0, bpu_mem_register_abnormal_test(BPU_NON_CACHEABLE, 0x1000));
}

TEST_F(BPUTest, bpu_mem_fault_test) 
{
	ASSERT_EQ(0, bpu_mem_fault_test());
}

TEST_F(BPUTest, bpu_framework_sys_test) 
{
	ASSERT_EQ(0, bpu_framework_sys_test());
}

TEST_F(BPUTest, bpu_framework_sys_core_num_test) 
{
	int32_t result = bpu_framework_sys_core_num_test();

	ASSERT_GE(result, 0);
	ASSERT_LE(result, 2); 
}

TEST_F(BPUTest, bpu_framework_sys_ratio_test) 
{
	int32_t result = bpu_framework_sys_ratio_test();

	ASSERT_GE(result, 0);
	ASSERT_LE(result, 100); 
}

TEST_F(BPUTest, bpu_framework_group_ratio_test) 
{
	ASSERT_EQ(0, bpu_framework_group_ratio_test());
}

TEST_F(BPUTest, bpu_framework_fault_test) 
{
	ASSERT_EQ(0, bpu_framework_fault_test());
}

TEST_F(BPUTest, bpu_core_module_insmod_test) 
{
	// ASSERT_EQ(0, bpu_core_module_insmod_test("bpu_hw_io_j6.ko", 0));
	// ASSERT_EQ(0, bpu_core_module_insmod_test("bpu_cores.ko", 0));
	// ASSERT_EQ(0, bpu_core_module_insmod_test("bpu_framework.ko", 0));

	// ASSERT_EQ(0, bpu_core_module_insmod_test("bpu_framework.ko", 1));
	// ASSERT_EQ(0, bpu_core_module_insmod_test("bpu_cores.ko", 1));
	// ASSERT_EQ(0, bpu_core_module_insmod_test("bpu_hw_io_j6.ko", 1));
}

TEST_F(BPUTest, bpu_core_module_test) 
{
	ASSERT_EQ(0, bpu_core_module_test());
}

TEST_F(BPUTest, bpu_core_sys_test) 
{
	uint32_t core_index = 0;
	ASSERT_EQ(0, bpu_core_sys_test(core_index));
}


TEST_F(BPUTest, bpu_core_task_time_test) 
{
	uint32_t core_index = 0 ;
	char buffer[256] = {0};

	snprintf(buffer, 256, "task_running");

	ASSERT_EQ(0, bpu_core_task_time_test(core_index, buffer));
}


TEST_F(BPUTest, bpu_core_suspend_test) 
{
	ASSERT_EQ(0, bpu_core_suspend_test());
}

TEST_F(BPUTest, bpu_core_dts_test) 
{
	ASSERT_EQ(0, bpu_core_dts_test(0));
}


TEST_F(BPUTest, bpu_core_ioctl_test) 
{
	ASSERT_EQ(0, bpu_coremask_wait_test());
}

TEST_F(BPUTest, bpu_core_fault_test) 
{
	ASSERT_EQ(0, bpu_core_fault_test());
}


TEST_F(BPUTest, bpu_hw_io_multi_core_test) 
{
	ASSERT_EQ(0, bpu_hw_io_multi_core_test());
}

TEST_F(BPUTest, bpu_hw_io_fault_test) 
{
	ASSERT_EQ(0, bpu_hw_io_fault_test());
}


TEST_F(BPUTest, bpu_stl_inject_test) 
{
	ASSERT_EQ(0, bpu_fw_stl_test());
}

TEST_F(BPUTest, bpu_configuration_reg_chevk_test) 
{
	ASSERT_EQ(0, bpu_core_dts_test(0));
}

TEST_F(BPUTest, bpu_comm_cores_delay_test) 
{
	ASSERT_EQ(0, bpu_comm_cores_delay_test());
}


TEST_F(BPUTest, bpu_comm_acore_delay_test) 
{
	ASSERT_EQ(0, bpu_comm_acore_delay_test(0));
#ifdef  J6P_BPU_TEST
	ASSERT_EQ(0, bpu_comm_acore_delay_test(1));
	ASSERT_EQ(0, bpu_comm_acore_delay_test(2));
#else
	//ASSERT_EQ(-1, bpu_comm_acore_delay_test(1));
	//ASSERT_EQ(-1, bpu_comm_acore_delay_test(2));
#endif
}

TEST_F(BPUTest, bpu_comm_rcore_delay_test) 
{
	ASSERT_EQ(0, bpu_comm_cores_delay_test());
}

TEST_F(BPUTest, bpu_fw_mem_test) 
{
	ASSERT_EQ(0, bpu_fw_mem_test());
}

TEST_F(BPUTest, bpu_fw_vm_mem_test) 
{
	ASSERT_EQ(0, bpu_fw_vm_mem_test());
}

TEST_F(BPUTest, bpu_fw_dma_mem_test) 
{
	ASSERT_EQ(0, bpu_fw_dma_mem_test());
}


TEST_F(BPUTest, bpu_fw_boot_test) 
{

	ASSERT_EQ(0, bpu_fw_boot_test(0));
#ifdef  J6P_BPU_TEST
	ASSERT_EQ(0, bpu_fw_boot_test(1));
	ASSERT_EQ(0, bpu_fw_boot_test(2));
#else
	ASSERT_EQ(-1, bpu_fw_boot_test(1));
	ASSERT_EQ(-1, bpu_fw_boot_test(2));
#endif

	ASSERT_EQ(-1, bpu_fw_boot_test(3));
	ASSERT_EQ(-1, bpu_fw_boot_test(4));

}

TEST_F(BPUTest, bpu_fw_hp_boot_test) 
{
	ASSERT_EQ(0, bpu_fw_hp_boot_test());
}

TEST_F(BPUTest, bpu_fw_watchdog_test) 
{
	ASSERT_EQ(0, bpu_fw_watchdog_test(0));
}

TEST_F(BPUTest, bpu_fw_fault_test) 
{
	ASSERT_EQ(0, bpu_fw_fault_test());
}

TEST_F(BPUTest, bpu_fw_crash_test) 
{
	ASSERT_EQ(0, bpu_fw_crash_test());
}

TEST_F(BPUTest, bpu_fw_main_misc_test) 
{
	ASSERT_EQ(0, bpu_fw_main_misc_test());
}

TEST_F(BPUTest, bpu_comm_log_test) 
{
	ASSERT_EQ(0, bpu_log_test(0));
}

TEST_F(BPUTest, bpu_debug_test) 
{
	ASSERT_EQ(0, bpu_log_test(0));
}

TEST_F(BPUTest, bpu_fw_piopt_test) 
{
	ASSERT_EQ(0, bpu_fw_piopt_test());
}

TEST_F(BPUTest, bpu_fw_frq_test) 
{
	// int32_t core_index= 0;
	// int32_t level = 0;
	// ASSERT_EQ(0, bpu_fw_frq_test(core_index, level));
}

TEST_F(BPUTest, bpu_fw_stl_test) 
{
	ASSERT_EQ(0, bpu_fw_stl_test());
}


int main(int argc, char** argv){
		std::cout << "Running main() from gtest_main.cc\n";
		testing::InitGoogleTest(&argc, argv);

		int ret = RUN_ALL_TESTS();
		return ret;
}