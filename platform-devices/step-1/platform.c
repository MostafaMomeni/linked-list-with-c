#include <linux/module.h>
#include <linux/platform_device.h>
#include "platform.h"

void pcdev_release(struct device *dev)
{

    pr_info("the release platform device called \n");
}

struct platform_pcdev_data pcdev_pdata[2] = {
    [0] = {.size = 512, .perm = RDWR, .serial_number = "abc111"},
    [1] = {.size = 1024, .perm = RDWR, .serial_number = "xyz222"},
};

struct platform_device platform_device_1 = {
    .name = "platform-device-1",
    .id = 0,
    .dev = {
        .platform_data = &pcdev_pdata[0],
        .release = pcdev_release,
    }};

struct platform_device platform_device_2 = {
    .name = "platform-device-1",
    .id = 1,
    .dev = {
        .platform_data = &pcdev_pdata[1],
        .release = pcdev_release,
    }};

static int __init platform_pcdev_init(void)
{

    int ret;

    ret = platform_device_register(&platform_device_1);
    if (ret)
        return ret;

    ret = platform_device_register(&platform_device_2);
    if (ret)
    {
        platform_device_unregister(&platform_device_1);
        return ret;
    }

    pr_info("init platform device called \n");
    return 0;
}

static void __exit platform_pcdev_exit(void)
{

    platform_device_unregister(&platform_device_1);
    platform_device_unregister(&platform_device_2);

    pr_info("exit platform device called \n");
}

module_init(platform_pcdev_init);
module_exit(platform_pcdev_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Mostafa");
MODULE_DESCRIPTION("this is a test platform device");