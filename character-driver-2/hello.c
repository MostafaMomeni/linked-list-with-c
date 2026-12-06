#include <linux/init.h>
#include <linux/module.h>
#include <linux/fs.h>
#include <linux/uaccess.h>
#include <linux/errno.h>

static int major;
static char text[64];

#define MEMSIZE 64

static int my_open(struct inode *inode, struct file *filep)
{
    pr_info("my_open is called from kernel\n");

    return 0;
}

static int my_release(struct inode *inode, struct file *filep)
{
    pr_info("released the file in kernel\n");

    return 0;
}

static ssize_t my_read(struct file *file,
                       char __user *buffer,
                       size_t length,
                       loff_t *offset)
{
    unsigned long not_copied;
    size_t delta;
    size_t to_copy;

    if (*offset < 0)
        return -EINVAL;

    if (*offset >= sizeof(text))
        return 0;

    to_copy = min_t(size_t, length, sizeof(text) - (size_t)*offset);

    pr_info("my read file -- read is called, we want to read %zu bytes, but actually only copying %zu bytes, the offset is %lld\n",
            length, to_copy, (long long)*offset);

    not_copied = copy_to_user(buffer, &text[*offset], to_copy);

    delta = to_copy - not_copied;

    if (not_copied)
    {
        pr_warn("my read file -- could only copy %zu bytes\n", delta);
    }

    *offset += delta;

    return delta;
}

static ssize_t my_write(struct file *file,
                        const char __user *buffer,
                        size_t length,
                        loff_t *offset)
{
    unsigned long not_copied;
    size_t delta;
    size_t to_copy;

    if (*offset < 0)
        return -EINVAL;

    if (*offset >= sizeof(text))
        return 0;

    to_copy = min_t(size_t, length, sizeof(text) - (size_t)*offset);

    pr_info("my write file -- write is called, we want to write %zu bytes, but actually only copying %zu bytes, the offset is %lld\n",
            length, to_copy, (long long)*offset);

    not_copied = copy_from_user(&text[*offset], buffer, to_copy);

    delta = to_copy - not_copied;

    if (not_copied)
    {
        pr_warn("my write file -- could only copy %zu bytes\n", delta);
    }

    *offset += delta;

    return delta;
}

static long int my_ioctl(struct file *file,
                         unsigned int cmd,
                         unsigned long args)
{
    pr_info("my_ioctl -- io control called with cmd: %u and args: %lx\n",
            cmd, args);

    return 0;
}

static const struct file_operations fops = {
    .owner = THIS_MODULE,
    .read = my_read,
    .write = my_write,
    .open = my_open,
    .release = my_release,
    .unlocked_ioctl = my_ioctl,
};

static int __init my_init(void)
{
    major = register_chrdev(0, "hello", &fops);

    if (major < 0)
    {
        pr_err("Error in register major chrdev driver\n");
        return major;
    }

    pr_info("hello From kernel module! major is: %d\n", major);

    return 0;
}

static void __exit my_exit(void)
{
    unregister_chrdev(major, "hello");

    pr_info("Goodbye From kernel module!\n");
}

module_init(my_init);
module_exit(my_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Mostafa");
MODULE_DESCRIPTION("this is a test description for hello module");