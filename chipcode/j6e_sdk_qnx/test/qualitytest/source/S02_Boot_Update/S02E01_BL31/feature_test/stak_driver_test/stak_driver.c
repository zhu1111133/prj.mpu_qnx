#include <linux/platform_device.h>
#include <linux/moduleparam.h>


void kpanic(void) __attribute__((noreturn));
void kpanic(void)
{
        printk("==================================\n");
        kpanic();
}

static int32_t __init stak_test_init(void)
{

        kpanic();
        return 0;
}

static void __exit stak_test_deinit(void)
{
}
module_init(stak_test_init);

module_exit(stak_test_deinit);

MODULE_DESCRIPTION("stak driver");
MODULE_AUTHOR("Horizon Inc.");
MODULE_LICENSE("GPL");
