#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>

static char *count = "Pandu";
module_param(count, charp, 0644);
MODULE_PARM_DESC(count, "Number of times to greet");

static int __init hello_init(void)
{
    pr_info("hello_mod: loaded, count=%s\n", count);
    return 0;
}

static void __exit hello_exit(void)
{
    pr_info("hello_mod: unloaded, count=%s\n", count);
}

module_init(hello_init);
module_exit(hello_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Panduranga");
MODULE_DESCRIPTION("First kernel module");