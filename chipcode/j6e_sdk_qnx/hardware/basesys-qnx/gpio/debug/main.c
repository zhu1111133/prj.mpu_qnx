
#include <libgpio.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/neutrino.h>
#include <pthread.h>

extern int32_t gpio_show_list(char *name);

#define CHECK_ERROR(condition, msg) \
    if (condition) { \
        perror(msg); \
        exit(EXIT_FAILURE); \
    }

int configure_gpio(int gpio_num, int direction, int value) {
    int ret;

    ret = gpio_request(gpio_num);
    if(ret != 0){
        printf("gpio_request failed ret %d\n", ret);
        return ret;
    }

    if (direction == 0) {
        ret = gpio_direction_output(gpio_num, value);
        CHECK_ERROR(ret != 0, "gpio_direction_output failed");
    } else if (direction == 1) {
        ret = gpio_direction_input(gpio_num);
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

int query_gpio(int gpio_num) {
    int ret, value;

    ret = gpio_request(gpio_num);
    if(ret != 0){
        printf("gpio_request failed ret %d\n", ret);
        return ret;
    }

    if (gpio_get_direction(gpio_num)) {
        printf("GPIO %d: Cannot access GPIO; it set direction is output\n", gpio_num);
        gpio_free(gpio_num);
        return -1;
    }

    value = gpio_get_value(gpio_num);
    CHECK_ERROR(value < 0, "gpio_get_value failed");

    printf("GPIO %d: Value=%d (0=Low, 1=High)\n", gpio_num, value);

    gpio_free(gpio_num);
    return 0;
}

void gpio_irq_callback(void *arg)
{
    int32_t gpio_num = *(int32_t *)arg;
    printf("%d gpio_irq callback\n", gpio_num);
}

int interrupt_gpio(int gpio_num, int mode)
{
    int ret;

    ret = gpio_request(gpio_num);
    if(ret != 0) {
        printf("gpio_request failed ret %d\n", ret);
        return ret;
    }

    printf("set gpio %d mode [%s]\n", gpio_num, GET_TRIGGER_TYPE(mode));
    ret = gpio_irq_register(gpio_num, mode, (void *)gpio_irq_callback, &gpio_num);

    if (ret != 0) {
        printf("gpio_irq_register ret %d\n", ret);
        return ret;
    }
    while(1);

    gpio_free(gpio_num);
    return 0;
}

void show_help_infomation(void)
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
    } else if (strncmp(argv[1], "-g", 2) == 0) {
        if (argc < 3 || argc > 5) {
            printf("Error: -g does not take any arguments.\n");
            show_help_infomation();
            return EXIT_FAILURE;
        }
        int gpio_num = atoi(argv[2]);

        if(argc == 3)
            return query_gpio(gpio_num);

        int direction = atoi(argv[3]);
        int value = atoi(argv[4]);
        if (direction == 2)
            return interrupt_gpio(gpio_num, value);

        // 参数校验
        if (direction != 0 && direction != 1) {
            printf( "Invalid direction: %d. Must be 0 (output) or 1 (input).\n", direction);
            return EXIT_FAILURE;
        }
        if (value != 0 && value != 1) {
            printf( "Invalid value: %d. Must be 0 (low) or 1 (high).\n", value);
            return EXIT_FAILURE;
        }

        // 配置 GPIO
        return configure_gpio(gpio_num, direction, value);
    }
    return 0;
}