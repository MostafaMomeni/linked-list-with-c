#include <linux/init.h>
#include <linux/module.h>
#include <linux/fs.h>

static int major;
static char text[64];

static ssize_t my_read(struct file *file,
                       char __user *buffer,
                       size_t length,
                       loff_t *offset)
{
    int not_copied, delta, to_copy = (length + *offset) < sizeof(text) ? length : (sizeof(text) - *offset);

    pr_info("my read file -- read is called , we want to read %ld bytes , but actually only copying %d bytes , the offset is %lld \n", length, to_copy, *offset);

    if (*offset >= sizeof(text))
    {
        return 0;
    }

    not_copied = copy_to_user(buffer, &text[*offset], to_copy);
    delta = to_copy - not_copied;

    if (not_copied)
    {
        pr_warn("my read file -- could only copy %d bytes\n", delta);
    }

    *offset += delta;

    return delta;
}

static ssize_t my_write (struct file *file,
                       const char __user *buffer,
                       size_t length,
                       loff_t *offset)
{
    int not_copied, delta, to_copy = (length + *offset) < sizeof(text) ? length : (sizeof(text) - *offset);

    pr_info("my write file -- write is called , we want to read %ld bytes , but actually only copying %d bytes , the offset is %lld \n", length, to_copy, *offset);

    if (*offset >= sizeof(text))
    {
        return 0;
    }

    not_copied = copy_from_user(&text[*offset], buffer , to_copy);
    delta = to_copy - not_copied;

    if (not_copied)
    {
        pr_warn("my write file -- could only copy %d bytes\n", delta);
    }

    *offset += delta;

    return delta;
}


static int my_open(struct inode *inode, struct file *filep)
{
    pr_info("my open function -- minor is : %d  , major is : %d \n", iminor(inode), imajor(inode));

    pr_info("my open function -- file->f_pos: %lld \n", filep->f_pos);
    pr_info("my open function -- file->f_mode: 0x%x \n", filep->f_mode);
    pr_info("my open function -- file->f_flags: 0x%x \n", filep->f_flags);

    return 0;
}

static int my_release(struct inode *inode, struct file *filep)
{
    pr_info("released the file in kernel \n");

    return 0;
}

static struct file_operations fops = {
    .read = my_read,
    .write = my_write,
    // .open = my_open,
    // .release = my_release
};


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