#include <linux/module.h>
#include <linux/fs.h>
#include <linux/cdev.h>
#include <linux/device.h>
#include <linux/uaccess.h>
#include <linux/mutex.h>

#define DEV_NAME "chardev"
#define BUF_SIZE 1024

static dev_t devno;
static struct cdev my_cdev;
static struct class *my_class;

static char kbuf[BUF_SIZE];
static size_t data_len;
static DEFINE_MUTEX(buf_lock);

static int dev_open(struct inode *inode, struct file *f)
{
    if (f->f_flags & O_TRUNC)        /* echo "x" > /dev/chardev */
        data_len = 0;
    pr_info("chardev: open\n");
    return 0;
}

static int dev_release(struct inode *inode, struct file *f)
{
    pr_info("chardev: close\n");
    return 0;
}

static ssize_t dev_read(struct file *f, char __user *ubuf,
                        size_t len, loff_t *off)
{
    ssize_t ret;

    if (mutex_lock_interruptible(&buf_lock))
        return -ERESTARTSYS;
    ret = simple_read_from_buffer(ubuf, len, off, kbuf, data_len);
    mutex_unlock(&buf_lock);
    return ret;
}

static ssize_t dev_write(struct file *f, const char __user *ubuf,
                         size_t len, loff_t *off)
{
    ssize_t ret;

    if (mutex_lock_interruptible(&buf_lock))
        return -ERESTARTSYS;
    ret = simple_write_to_buffer(kbuf, BUF_SIZE, off, ubuf, len);
    if (ret > 0 && *off > data_len)
        data_len = *off;
    mutex_unlock(&buf_lock);
    return ret;
}

static const struct file_operations fops = {
    .owner   = THIS_MODULE,
    .open    = dev_open,
    .release = dev_release,
    .read    = dev_read,
    .write   = dev_write,
};

static int __init chardev_init(void)
{
    int ret;

    ret = alloc_chrdev_region(&devno, 0, 1, DEV_NAME);
    if (ret)
        return ret;

    cdev_init(&my_cdev, &fops);
    my_cdev.owner = THIS_MODULE;
    ret = cdev_add(&my_cdev, devno, 1);
    if (ret)
        goto err_region;

    my_class = class_create(DEV_NAME);          /* 1 argument on kernel >= 6.4 */
    if (IS_ERR(my_class)) {
        ret = PTR_ERR(my_class);
        goto err_cdev;
    }

    if (IS_ERR(device_create(my_class, NULL, devno, NULL, DEV_NAME))) {
        ret = -ENOMEM;
        goto err_class;
    }

    pr_info("chardev: registered, major=%d minor=%d\n",
            MAJOR(devno), MINOR(devno));
    return 0;

err_class:
    class_destroy(my_class);
err_cdev:
    cdev_del(&my_cdev);
err_region:
    unregister_chrdev_region(devno, 1);
    return ret;
}

static void __exit chardev_exit(void)
{
    device_destroy(my_class, devno);
    class_destroy(my_class);
    cdev_del(&my_cdev);
    unregister_chrdev_region(devno, 1);
    pr_info("chardev: unregistered\n");
}

module_init(chardev_init);
module_exit(chardev_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Panduranga");
MODULE_DESCRIPTION("Simple character device with a RAM buffer");