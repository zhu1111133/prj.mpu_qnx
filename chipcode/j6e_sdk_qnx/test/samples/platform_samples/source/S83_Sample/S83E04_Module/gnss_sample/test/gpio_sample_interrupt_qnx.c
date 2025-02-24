/*build:
aarch64-unknown-nto-qnx8.0.0-gcc -I//home/siw1wx/workspace/qnx_midtrim/qnx-midtrim-1130/chipcode/j6e_sdk_qnx/hardware/basesys-qnx/gpio/gpio_client/public  -lgpio_client -L/home/siw1wx/workspace/qnx_midtrim/qnx-midtrim-1130/chipcode/j6e_sdk_qnx/hardware/basesys-qnx/gpio/gpio_client/aarch64/so.le -o gpio_sample_interrupt_qnx   gpio_sample_interrupt_qnx.c 
*/
#include <libgpio.h>   // in chipcode/j6e_sdk_qnx/hardware/basesys-qnx/gpio/gpio_client/public
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/neutrino.h>
#include <pthread.h>

#define tca_9539_int  (478)


typedef struct tca_9539_pin
{
    int pin;
    char  pin_name[20];
    int value;
} tca_9539_pin_t;

static const tca_9539_pin_t io_pin0 = {423, "a9_errn_0", 0};
static const tca_9539_pin_t io_pin1 = {424, "a9_errp_0", 0};
static const tca_9539_pin_t io_pin2 = {425, "a9_tx_ready_0", 0};
static const tca_9539_pin_t io_pin3 = {426, "a9_reset_n_0", 0};
static const tca_9539_pin_t io_pin4 = {427, "a9_errn_1", 0};
static const tca_9539_pin_t io_pin5 = {428, "a9_errp_1", 0};
static const tca_9539_pin_t io_pin6 = {429, "a9_reset_n_1", 0};
static const tca_9539_pin_t io_pin7= {430, "a9_tx_ready_1", 0};
static const tca_9539_pin_t io_pin8 = {431, "d9_reset_n", 0};
static const tca_9539_pin_t io_pin9 = {435, "pcie_clk_en", 0};

static tca_9539_pin_t tca_9539_pins[] = {io_pin0, io_pin1, io_pin2, io_pin3, io_pin4, io_pin5, io_pin6, io_pin7, io_pin8, io_pin9};
int  io_vlaues;
int length = sizeof(tca_9539_pins)/sizeof(tca_9539_pins[0]);


unsigned int query_gpios(const tca_9539_pin_t *array, int size) {
    unsigned int binary = 0;
    for (int i = 0; i < size; i++) {
        binary = (binary << 1) | gpio_get_value(array[i].pin); 
    }
    return binary;
}

#define CHECK_ERROR(condition, msg) \
    if (condition) { \
        perror(msg); \
        exit(EXIT_FAILURE); \
    }

void printf_io_pin_values(int values) {
    int value = 0;
    for (int i = length-1; i != -1; i--) {
            value = (values >> i) & 1;
            printf("%s vlaue is %d \n",tca_9539_pins[length-1-i].pin_name, value);
        }
}

void find_io_change(int ret1, int ret2) {
    for (int i = length-1; i != -1; i--) {
            if(((ret1 >> i) & 1) != ((ret2 >> i) & 1))
            {printf("%s vlaue is changed: %d \n",tca_9539_pins[length-1-i].pin_name, (ret1 >> i) & 1);}
        }
}

void gpio_irq_callback(void *arg)
{   
    int32_t gpio_num = *(int32_t *)arg;
    static int ret1;
    int ret2 = 0;
    printf("%d gpio_irq callback\n", gpio_num);
    if (ret1 == 0) 
    {ret1 = io_vlaues;}
    ret2 = query_gpios(tca_9539_pins, length);
    find_io_change(ret1,ret2);
    ret1 = ret2;
}

int interrupt_gpio(int gpio_num, int mode)
{
    int ret;
    ret = gpio_request(gpio_num);
    if(ret != 0) {
        printf("gpio_request failed ret %d\n", ret);
        return ret;
    }
    ret = gpio_irq_register(gpio_num, mode, gpio_irq_callback, &gpio_num);
    if (ret != 0) {
        printf("gpio_irq_register ret %d\n", ret);
        return ret;
    }
    while(1);
    gpio_free(gpio_num);
    return 0;
}

int main(int argc, char *argv[]) {
    io_vlaues = query_gpios(tca_9539_pins, length);
    printf_io_pin_values(io_vlaues);
    if (argc < 2) {
        printf( "Usage: set gpio 478 interrupt mode lowing and verify trigger\n");
        printf( "Example: gpio_sample_interrupt_qnx -s\n");
        return EXIT_FAILURE;
    }
	
    if (strcmp(argv[1], "-s") == 0)
    {    
        return interrupt_gpio(tca_9539_int, 2);
    }
    
    return 0;
}