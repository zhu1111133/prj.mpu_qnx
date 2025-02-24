#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/hrtimer.h>
#include <linux/ktime.h>

#define TIMER_INTERVAL_NS 1000000000L // 1 second in nanoseconds

static struct hrtimer my_hrtimer;
static ktime_t kt;

enum hrtimer_restart my_hrtimer_callback(struct hrtimer *timer)
{
    printk(KERN_INFO "hrtimer_example: Timer callback function called.\n");

    // Restart the timer
    hrtimer_forward_now(timer, kt);
    return HRTIMER_RESTART;
}

static int __init hrtimer_example_init(void)
{
    printk(KERN_INFO "hrtimer_example: Initializing module.\n");

    // Initialize the timer
    kt = ktime_set(0, TIMER_INTERVAL_NS);
    hrtimer_init(&my_hrtimer, CLOCK_MONOTONIC, HRTIMER_MODE_REL);
    my_hrtimer.function = &my_hrtimer_callback;

    // Start the timer
    hrtimer_start(&my_hrtimer, kt, HRTIMER_MODE_REL);

    return 0;
}

static void __exit hrtimer_example_exit(void)
{
    printk(KERN_INFO "hrtimer_example: Exiting module.\n");

    // Cancel the timer if it's still active
    hrtimer_cancel(&my_hrtimer);
}

module_init(hrtimer_example_init);
module_exit(hrtimer_example_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Ping.Li");
MODULE_DESCRIPTION("A simple example of using hrtimer.");