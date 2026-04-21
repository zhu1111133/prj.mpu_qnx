
#include <libgpio.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/neutrino.h>
#include <pthread.h>

//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int32_t gpio_show_list(char *name);

#define CHECK_ERROR(condition, msg) \
    if (condition) { \
        perror(msg); \
        exit(EXIT_FAILURE); \
    }

//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
static int configure_gpio(uint32_t gpio_num, int direction, int value) {
    int ret;

    ret = gpio_request(gpio_num);
    if(ret != 0){
        printf("gpio_request failed ret %d\n", ret);
        return ret;
    }

    if (direction == 0) {
        ret = gpio_direction_output(gpio_num, value);
//coverity[misra_c_2012_rule_21_8_violation:SUPPRESS], ## violation reason SYSSW_V_21.8_01
        CHECK_ERROR(ret != 0, "gpio_direction_output failed");
    } else if (direction == 1) {
        ret = gpio_direction_input(gpio_num);
//coverity[misra_c_2012_rule_21_8_violation:SUPPRESS], ## violation reason SYSSW_V_21.8_01
        CHECK_ERROR(ret != 0, "gpio_direction_input failed");
    } else {
        printf( "Invalid direction: %d\n", direction);
        gpio_free(gpio_num);
        return -1;
    }

    if (direction == 0) {
        gpio_set_value(gpio_num, value);
    }

    printf("GPIO %d configured: direction=%s, value=%d\n",
           gpio_num, (direction == 0) ? "output" : "input", value);

    gpio_free(gpio_num);

    return 0;
}

//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
static int query_gpio(uint32_t gpio_num) {
    int ret, value;

    ret = gpio_request(gpio_num);
    if(ret != 0){
        printf("gpio_request failed ret %d\n", ret);
        return ret;
    }

    if (gpio_get_direction(gpio_num)) {
        printf("GPIO %d: Cannot access GPIO; it set direction is output\n", gpio_num);
        gpio_free((unsigned int)gpio_num);
        return -1;
    }

    value = gpio_get_value(gpio_num);
//coverity[misra_c_2012_rule_21_8_violation:SUPPRESS], ## violation reason SYSSW_V_21.8_01
    CHECK_ERROR(value < 0, "gpio_get_value failed");

    printf("GPIO %d: Value=%d (0=Low, 1=High)\n", gpio_num, value);

    gpio_free(gpio_num);
    return 0;
}


static void gpio_irq_callback(void *arg)
{
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
    int32_t gpio_num = *(int32_t *)arg;
    printf("%d gpio_irq callback\n", gpio_num);
}


//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
static int interrupt_gpio_unregister(uint32_t gpio_num, int index)
{
    printf("unregsiter irq gpio%d_%d_irq\n", gpio_num, index);
    gpio_irq_unregister((uint32_t)gpio_num, (uint32_t)index);
    return 0;
}

//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
static int interrupt_gpio(uint32_t gpio_num, int mode)
{
    int ret;
    char input[100];
    ret = gpio_request(gpio_num);
    // if(ret != 0) {
    //     printf("gpio_request failed ret %d\n", ret);
    //     return ret;
    // }

//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    printf("set gpio %d mode [%s]\n", (unsigned int)gpio_num, GET_TRIGGER_TYPE((unsigned int)mode));
//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    ret = gpio_irq_register((unsigned int)gpio_num, mode, (void *)gpio_irq_callback, &gpio_num);
    if (ret < 0) {
        printf("gpio_irq_register ret %d\n", ret);
        return ret;
    }
    while(1) {
        printf("Enter a command (type 'exit' to quit): ");
        //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
        if (fgets(input, sizeof(input), stdin) == NULL) {

            printf("\nError reading input. Exiting.\n");
            break;
        }
        input[strcspn(input, "\n")] = '\0';


        if (strcmp(input, "exit") == 0) {
            printf("Exiting program.\n");
            break;
        }

        printf("You entered: %s\n", input);
    }
    interrupt_gpio_unregister(gpio_num, ret);

    return 0;
}

static void show_help_infomation(void)
{
    printf( "Usage: gpio_debug -l|-g <gpio_num> [<direction> <value>]\n");
    printf( "  -l \n");
    printf( "   name: peri0|peri1|camsys|video\n");
    printf( "  -g \n");
    printf( "   gpio_num: GPIO number\n");
    printf( "   direction: 0 (output), 1 (input) 2 (interrupt)\n");
    printf( "   input/output:\n");
    printf( "   value: 0 (low), 1 (high)\n");
    printf( "   interrupt:\n");
    printf( "   value: 1 (RISING), 2 (FALLING), 4 (HIGH), 8 (LOW)\n");
}

//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
int main(int argc, char *argv[]) {
    int ret;
    if (argc < 2) {
        show_help_infomation();
        return EXIT_FAILURE;
    }
    if (strncmp(argv[1], "-l", 2) == 0) {
        if (argc != 3) {
            printf("Error: -l does not take any arguments.\n");
            show_help_infomation();
            return EXIT_FAILURE;
        }
        ret = gpio_show_list(argv[2]);
        if (ret != 0)
            return EXIT_FAILURE;
    } else  {
        if(strncmp(argv[1], "-g", 2) == 0){
            if (argc < 3 || argc > 5) {
                printf("Error: -g does not take any arguments.\n");
                show_help_infomation();
                return EXIT_FAILURE;
        }
    }

//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
//coverity[misra_c_2012_rule_21_7_violation:SUPPRESS], ## violation reason SYSSW_V_21.7_01
        uint32_t gpio_num = (uint32_t)atoi(argv[2]);

        if(argc == 3)
            return query_gpio(gpio_num);

//coverity[misra_c_2012_rule_21_7_violation:SUPPRESS], ## violation reason SYSSW_V_21.7_01
        int direction = atoi(argv[3]);
//coverity[misra_c_2012_rule_21_7_violation:SUPPRESS], ## violation reason SYSSW_V_21.7_01
        int value = atoi(argv[4]);
        if (direction == 2)
            return interrupt_gpio(gpio_num, value);

        if (direction != 0 && direction != 1) {
            printf( "Invalid direction: %d. Must be 0 (output) or 1 (input).\n", direction);
            return EXIT_FAILURE;
        }
        if (value != 0 && value != 1) {
            printf( "Invalid value: %d. Must be 0 (low) or 1 (high).\n", value);
            return EXIT_FAILURE;
        }

        return configure_gpio(gpio_num, direction, value);
    }
    return 0;
}