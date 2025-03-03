#include <stdio.h>
#include <stdlib.h>
#include "hb_hwspinlock.h"
#include "result_check_vdsp.h"
#define TEST_ID		(128 + 16)
#define DEF_DELAY_TIMEOUT (500)
#define SWLOCK_MODE
void test_init_deinit_apiloop(){
    for (int i = 0; i < 1000; i++)
    {
        EXPECT_EQ(0, hb_hwspinlock_init());
        EXPECT_EQ(0, hb_hwspinlock_deinit());  
    }
}
void test_init_trylock_deinit_apiloop(){
    for (int i = 0; i < 1000; i++)
    {
        EXPECT_EQ(0, hb_hwspinlock_init());
        EXPECT_EQ(0, hb_hwspinlock_lock(TEST_ID, DEF_DELAY_TIMEOUT, SWLOCK_MODE));
        EXPECT_EQ(0, hb_hwspinlock_deinit());  
    }
}
void test_init_trylock_unlock_deinit_apiloop()
{
    for (int i = 0; i < 1000; i++)
    {
        EXPECT_EQ(0, hb_hwspinlock_init());
        EXPECT_EQ(0, hb_hwspinlock_lock(TEST_ID, DEF_DELAY_TIMEOUT, SWLOCK_MODE));
        EXPECT_EQ(0, hb_hwspinlock_unlock(TEST_ID, SWLOCK_MODE));
        EXPECT_EQ(0, hb_hwspinlock_deinit());  
    }
}
/*cpu trylock(success)-->mcu trylock(wait)-->
-->cpu delay 100ms-->cpu unlock(free)-->
mcu trylock(sucess)-->mcu delay 100ms-->mcu unlock(free)
*/
void test_func_getkey_overflow(void)
{
    int32_t* CPU_MCU_SHM_CTL = 0x23218000;
    Std_ReturnType ReturnValue = (Std_ReturnType)E_NOT_OK;
    EXPECT_EQ(0, hb_hwspinlock_init());
    for (int i = 0; i < 64; i++)
    {
        while (1)
        {
            if (*CPU_MCU_SHM_CTL==OS_TRYLOCK)
            {
                //wait 500ms, no ret
                EXPECT_EQ(0, hb_hwspinlock_lock(TEST_ID, DEF_DELAY_TIMEOUT, SWLOCK_MODE));
                break;
            }            
        }
        msleep(200);
        EXPECT_EQ(0, hb_hwspinlock_unlock(TEST_ID, SWLOCK_MODE));
        msleep(100);
    }
    EXPECT_EQ(0, hb_hwspinlock_deinit());     
}
int32_t test_scen_cpu_and_os(void)
{
	uint32_t* local_ptr = 0x23218000;
    uint32_t* local_data_ptr = 0x23218100;
	int32_t ret = 0;

	EXPECT_EQ(0, hb_hwspinlock_init());
	*local_ptr = SHM_INIT_VALUE;
	test_dbg("OS test_scen_cpu_and_os entry\n");
	test_dbg("OS local_ptr %p\n", local_ptr);
	test_dbg("OS local_ptr %d\n", *local_ptr);
	while(OS_FINISH_CASE != (*local_ptr)) {
		switch ((*local_ptr))
		{
        case OS_TRYLOCK:
			*local_ptr = SHM_INIT_VALUE;
			EXPECT_EQ(0, hb_hwspinlock_lock(TEST_ID, DEF_DELAY_TIMEOUT, SWLOCK_MODE));
        case OS_UNLOCK:
			*local_ptr = SHM_INIT_VALUE;
			EXPECT_EQ(0, hb_hwspinlock_unlock(TEST_ID, SWLOCK_MODE));
        case OS_TRYLOCK_WRITE_AFTER_CPU:
            *local_ptr = SHM_INIT_VALUE;
            EXPECT_EQ(0, hb_hwspinlock_lock(TEST_ID, DEF_DELAY_TIMEOUT, SWLOCK_MODE));
            *local_data_ptr = MCU_DATA;
            EXPECT_EQ(MCU_DATA, *local_data_ptr);
            EXPECT_EQ(0, hb_hwspinlock_unlock(TEST_ID, SWLOCK_MODE));
            break;
        case OS_TRYLOCK_WRITE_BEFOR_CPU:
            *local_ptr = SHM_INIT_VALUE;
            EXPECT_EQ(0, hb_hwspinlock_lock(TEST_ID, DEF_DELAY_TIMEOUT, SWLOCK_MODE));
            *local_ptr = CPU_TRYLOCK;
            *local_data_ptr = MCU_DATA;
            EXPECT_EQ(MCU_DATA, *local_data_ptr);
            msleep(10);
            EXPECT_EQ(0, hb_hwspinlock_unlock(TEST_ID, SWLOCK_MODE));
            break;
        case OS_TRYLOCK_TIMEOUT:
            EXPECT_EQ(-1, hb_hwspinlock_lock(TEST_ID, DEF_DELAY_TIMEOUT, SWLOCK_MODE));
            break;
        case CPU_TRYLOCK_TIMEOUT:
            *local_ptr = SHM_INIT_VALUE;
            EXPECT_EQ(0, hb_hwspinlock_lock(TEST_ID, DEF_DELAY_TIMEOUT, SWLOCK_MODE));
            *local_ptr = CPU_TRYLOCK;
            msleep(1000);
            EXPECT_EQ(0, hb_hwspinlock_unlock(TEST_ID, SWLOCK_MODE));
		default:
			
		}
	}

	*local_ptr = SHM_INIT_VALUE;
	EXPECT_EQ(0, hb_hwspinlock_deinit());

	return 0;
}