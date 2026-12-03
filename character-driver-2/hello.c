#include <linux/init.h>
#include <linux/module.h>
#include <linux/fs.h>

static int major;

static ssize_t my_read(struct file *file,
                       char __user *buffer,
                       size_t length,
                       loff_t *offset)
{
    printk("read a file from kernel \n");
    return 0;
}

static struct file_operations fops = {
    .read = my_read};

static int __init my_init(void)
{
    major = register_chrdev(0, "hello", &fops);

    if (major < 0)
    {
        printk("Error in register major chrdev driver");
        return major;
    }

    printk("hello From kernel module! major is : %d \n", major);
    return 0;
};

static void __exit my_exit(void)
{
    unregister_chrdev(major, "hello");

    printk("Goodbye From kernel module! \n");
};

module_init(my_init);
module_exit(my_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Mostafa");
MODULE_DESCRIPTION("this is a test description for hello module");