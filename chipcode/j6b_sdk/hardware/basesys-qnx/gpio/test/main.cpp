
#include <stdlib.h>
#include <iostream>
#include "libgpio.h"
#include <gtest/gtest.h>

using namespace testing;
#define GPIO_IO_NUM 480
#define GPIO_INVALID_NUM 600
#if defined CONFIG_ARCH_HOBOT_SOC_SIGIE
#define GPIO_IO_EXT_NUM 425
#endif

int dir, value;
int dir1, value1;
class GPIOTest : public testing::Test {
protected:
	static void SetUpTestCase() {
		std::cout << "Setup CaseTest GPIOTest" << std::endl;
        dir = gpio_get_direction(GPIO_IO_NUM);
        value = gpio_get_value(GPIO_IO_NUM);
#if defined CONFIG_ARCH_HOBOT_SOC_SIGIE
        dir1 = gpio_get_direction(GPIO_IO_EXT_NUM);
        value1 = gpio_get_value(GPIO_IO_EXT_NUM);
#endif

	}

	static void TearDownTestCase() {
		std::cout << "Tear down CaseTest GPIOTest" << std::endl;
        if(dir == GPIO_IN) gpio_direction_input(GPIO_IO_NUM);
        else gpio_direction_output(GPIO_IO_NUM, value);
#if defined CONFIG_ARCH_HOBOT_SOC_SIGIE
        if(dir1 == GPIO_IN) gpio_direction_input(GPIO_IO_EXT_NUM);
        else gpio_direction_output(GPIO_IO_EXT_NUM, value1);
        gpio_free(GPIO_IO_EXT_NUM);
#endif
        gpio_free(GPIO_IO_NUM);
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




TEST_F(GPIOTest, gpio_request_test)
{
	ASSERT_EQ(0, gpio_request(GPIO_IO_NUM));
    ASSERT_EQ(0, gpio_free(GPIO_IO_NUM));
}

TEST_F(GPIOTest, gpio_rerequest_test)
{
	ASSERT_EQ(0, gpio_request(GPIO_IO_NUM));
    ASSERT_EQ(-16, gpio_request(GPIO_IO_NUM));
    ASSERT_EQ(-19, gpio_free(GPIO_IO_NUM));
	ASSERT_EQ(0, gpio_free(GPIO_IO_NUM));

}

TEST_F(GPIOTest, gpio_direction_test)
{
	ASSERT_EQ(0, gpio_request(GPIO_IO_NUM));
    ASSERT_EQ(0, gpio_direction_input(GPIO_IO_NUM));
    ASSERT_EQ(0, gpio_get_direction(GPIO_IO_NUM));
    ASSERT_EQ(0, gpio_direction_output(GPIO_IO_NUM, GPIO_LOW));
    ASSERT_EQ(1, gpio_get_direction(GPIO_IO_NUM));
    ASSERT_EQ(0, gpio_direction_output(GPIO_IO_NUM, GPIO_HIGH));
    ASSERT_EQ(1, gpio_get_direction(GPIO_IO_NUM));
    ASSERT_EQ(0, gpio_free(GPIO_IO_NUM));
}

TEST_F(GPIOTest, gpio_value_test)
{
	ASSERT_EQ(0, gpio_request(GPIO_IO_NUM));
    ASSERT_EQ(0, gpio_direction_output(GPIO_IO_NUM, GPIO_LOW));
    ASSERT_EQ(0, gpio_get_value(GPIO_IO_NUM));
    ASSERT_EQ(0, gpio_set_value(GPIO_IO_NUM, GPIO_HIGH));
    ASSERT_EQ(1, gpio_get_value(GPIO_IO_NUM));
    ASSERT_EQ(0, gpio_free(GPIO_IO_NUM));
}

#if defined CONFIG_ARCH_HOBOT_SOC_SIGIE
TEST_F(GPIOTest, gpio_ioext_value_test)
{
	ASSERT_EQ(0, gpio_request(GPIO_IO_EXT_NUM));
    ASSERT_EQ(0, gpio_direction_output(GPIO_IO_EXT_NUM, 0));
    ASSERT_EQ(0, gpio_get_value(GPIO_IO_EXT_NUM));
    ASSERT_EQ(0, gpio_set_value(GPIO_IO_EXT_NUM, 1));
    ASSERT_EQ(1, gpio_get_value(GPIO_IO_EXT_NUM));
    ASSERT_EQ(0, gpio_free(GPIO_IO_EXT_NUM));
}

TEST_F(GPIOTest, gpio_ioext_direction_test)
{
	ASSERT_EQ(0, gpio_request(GPIO_IO_EXT_NUM));
    ASSERT_EQ(0, gpio_direction_input(GPIO_IO_EXT_NUM));
    ASSERT_EQ(0, gpio_get_direction(GPIO_IO_EXT_NUM));
    ASSERT_EQ(0, gpio_direction_output(GPIO_IO_EXT_NUM, GPIO_LOW));
    ASSERT_EQ(1, gpio_get_direction(GPIO_IO_EXT_NUM));
    ASSERT_EQ(0, gpio_direction_output(GPIO_IO_EXT_NUM, GPIO_HIGH));
    ASSERT_EQ(1, gpio_get_direction(GPIO_IO_EXT_NUM));
    ASSERT_EQ(0, gpio_free(GPIO_IO_EXT_NUM));
}
#endif

TEST_F(GPIOTest, gpio_invalid_test)
{
	ASSERT_EQ(-5, gpio_request(GPIO_INVALID_NUM));
    ASSERT_EQ(-5, gpio_direction_input(GPIO_INVALID_NUM));
    ASSERT_EQ(-5, gpio_get_direction(GPIO_INVALID_NUM));
    ASSERT_EQ(-5, gpio_direction_output(GPIO_INVALID_NUM, GPIO_LOW));
    ASSERT_EQ(-5, gpio_get_direction(GPIO_INVALID_NUM));
    ASSERT_EQ(-5, gpio_direction_output(GPIO_INVALID_NUM, GPIO_HIGH));
    ASSERT_EQ(-5, gpio_get_direction(GPIO_INVALID_NUM));
    ASSERT_EQ(-5, gpio_free(GPIO_INVALID_NUM));

}

int main(int argc, char** argv){
		std::cout << "Running main() from gtest_main.cc\n";
		testing::InitGoogleTest(&argc, argv);

		int ret = RUN_ALL_TESTS();
		return ret;
}