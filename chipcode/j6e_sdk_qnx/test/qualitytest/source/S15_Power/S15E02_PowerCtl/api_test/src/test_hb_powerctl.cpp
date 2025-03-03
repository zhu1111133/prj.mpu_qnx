#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "power_api_test.h"

#define test_api_func_case(format, ...) printf("\n%s[%d] [TESTCASE] func case: " format "\n", __func__, __LINE__, ##__VA_ARGS__)

namespace power{
    namespace{
    // The fixture for testing class hb_cam_init.
    class test_hb_powerctl_reboot: public :: testing::Test{
    protected:
        test_hb_powerctl_reboot(){
            // You can do set-up work for each test here.
        }
        ~test_hb_powerctl_reboot(){
            // You can do clean-up work that doesn't throw exceptions here.
        }

    };


    TEST_F(test_hb_powerctl_reboot, restart){
        test_api_func_case("test_hb_powerctl_reboot: RESTART");
        EXPECT_EQ(hb_powerctl_reboot(0, NULL),0);
    }

   TEST_F(test_hb_powerctl_reboot, poweroff){
        test_api_func_case("test_hb_powerctl_reboot: POWEROFF");
        EXPECT_EQ(hb_powerctl_reboot(1, NULL),0);
    }

   TEST_F(test_hb_powerctl_reboot, cmd_err_0){
        test_api_func_case("test_hb_powerctl_reboot: cmd=2");
        EXPECT_NE(hb_powerctl_reboot(2, NULL),0);
    }

   TEST_F(test_hb_powerctl_reboot, cmd_err_1){
        test_api_func_case("test_hb_powerctl_reboot: cmd=-1");
        EXPECT_NE(hb_powerctl_reboot(-1, NULL),0);
    }

    }
}
