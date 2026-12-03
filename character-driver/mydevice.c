#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/fs.h>
#include <linux/cdev.h>
#include <linux/device.h>
#include <linux/uaccess.h>

#define DEVICE_NAME "mydevice"
#define CLASS_NAME "myclass"
#define BUFFER_SIZE 1024

static dev_t dev_number;

static struct cdev my_cdev;

static struct class *my_class;

static struct device *my_device;

static char device_buffer[BUFFER_SIZE];

static size_t data_size = 0;

static int my_open(struct inode *inode, struct file *file)
{
    pr_info("mydevice: device opened\n");

    return 0;
}

static ssize_t my_write(
    struct file *file,
    const char __user *buffer,
    size_t count,
    loff_t *offset
)
{
    if (count > BUFFER_SIZE)
        return -EINVAL;

    if (copy_from_user(device_buffer, buffer, count))
        return -EFAULT;

    data_size = count;

    *offset = 0;

    pr_info("mydevice: received %zu bytes\n", count);

    return count;
}

static ssize_t my_read(
    struct file *file,
    char __user *buffer,
    size_t count,
    loff_t *offset
)
{
    if (*offset >= data_size)
        return 0;

    if (count > data_size - *offset)
        count = data_size - *offset;

    if (copy_to_user(buffer, device_buffer + *offset, count))
        return -EFAULT;

    *offset += count;

    pr_info("mydevice: sent %zu bytes\n", count);

    return count;
}

static int my_release(struct inode *inode, struct file *file)
{
    pr_info("mydevice: device closed\n");

    return 0;
}

static const struct file_operations my_fops = {
    .owner = THIS_MODULE,
    .open = my_open,
    .read = my_read,
    .write = my_write,
    .release = my_release,
};

static int __init mydevice_init(void)
{
    int result;

    result = alloc_chrdev_region(
        &dev_number,
        0,
        1,
        DEVICE_NAME
    );

    if (result < 0)
        return result;

    cdev_init(&my_cdev, &my_fops);

    my_cdev.owner = THIS_MODULE;

    result = cdev_add(&my_cdev, dev_number, 1);

    if (result < 0)
        goto error_number;

    my_class = class_create(CLASS_NAME);

    if (IS_ERR(my_class)) {
        result = PTR_ERR(my_class);
        goto error_cdev;
    }

    my_device = device_create(
        my_class,
        NULL,
        dev_number,
        NULL,
        DEVICE_NAME
    );

    if (IS_ERR(my_device)) {
        result = PTR_ERR(my_device);
        goto error_class;
    }

    pr_info("mydevice: driver loaded\n");

    return 0;

error_class:
    class_destroy(my_class);

error_cdev:
    cdev_del(&my_cdev);

error_number:
    unregister_chrdev_region(dev_number, 1);

    return result;
}

static void __exit mydevice_exit(void)
{
    device_destroy(my_class, dev_number);

    class_destroy(my_class);

    cdev_del(&my_cdev);

    unregister_chrdev_region(dev_number, 1);

    pr_info("mydevice: driver unloaded\n");
}

module_init(mydevice_init);
module_exit(mydevice_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Mostafa");
MODULE_DESCRIPTION("My First Character Device Driver");