#include<libled.h>
#include<stdio.h>
#include<stdlib.h>
#include<stdint.h>

int print_help_msg()
{/*
    printf("Usage:\n");
    printf("gpio_debug <pin_num> <0|1(0 means in, 1 means out, if set)> <value(if set out)>\n");
    printf("\n\n");
    printf("video port gpio num:(%d-%d)\n",GPIO_MIN, GPIO_MIN + 16);
    printf("cam port gpio num:(%d-%d)\n",GPIO_MIN + 17,GPIO_MIN + 34);
    printf("peri1 port gpio num:(%d-%d)\n", GPIO_MIN + 35, GPIO_MIN + 40);
    printf("peri0 port gpio num:(%d-%d)\n", GPIO_MIN + 41, GPIO_MAX);
    printf("\n\n");
    printf("Example:\n");
    printf("Get 439 value:\n    gpio_debug 439\n");
    printf("Set 439 out and value 0:\n    gpio_debug 439 1 0\n");
    return -1;*/
    return 0;
}

int led_get(uint32_t led_n)
{   
    if(led_request(led_n) != 0){
        printf("led %d request failed\n", led_n);
        return -1;
    }

    printf("Value: %d\n", led_getvalue(led_n));

    led_free(led_n);
    
    return 0;
}

int led_set(uint32_t led_n, uint32_t value)
{   
    if(led_request(led_n) != 0){
        printf("led %d request failed\n", led_n);
        return -1;
    }
    
    led_setvalue(led_n, value==1?LED_ON:LED_OFF);

    printf("Value: %d\n", led_getvalue(led_n));

    led_free(led_n);
    
    return 0;
}

int main(int argc, char *argv[])
{
    int ret = 0;
    
    switch (argc)
    {
    case 2:
        //ret = gpio_get((uint32_t)atoi(argv[1]));
        ret = led_get((uint32_t)atoi(argv[1]));
        break;
    case 3:
        ret = led_set((uint32_t)atoi(argv[1]), atoi(argv[2]));
        break;
    default:
        ret = print_help_msg();
        break;
    }
    return ret;
}