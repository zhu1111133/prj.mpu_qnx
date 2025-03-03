#include<linux/init.h>
#include<linux/module.h>
#include<linux/printk.h>

static int module_sig_init(void)
{
	pr_info("module sig ko in \n");
	return 0;
}

static void module_sig_exit(void)
{
	pr_info("module sig ko out \n");
}

module_init(module_sig_init);
module_exit(module_sig_exit);
MODULE_LICENSE("GPL v2");
