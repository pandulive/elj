#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>

static int __init hello_init(void)
{
    pr_info("hello_mod: loaded\n");
    return 0;              /* non-zero means load failed */
}

static void __exit hello_exit(void)
{
    pr_info("hello_mod: unloaded\n");
}

	module_init(hello_init);
	module_exit(hello_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Panduranga");
MODULE_DESCRIPTION("First kernel module");
