
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/platform_device.h>
#include <linux/device.h>

/* ============================= */
/* Platform Device               */
/* ============================= */

static void my_device_release(struct device *dev)
{
    pr_info("MY_DRIVER: Device memory released!\n");
}

static struct platform_device my_device_1 = {
    .name = "mostafa_device",
    .id = 0,

    .dev = {
        .release = my_device_release}};

static struct platform_device my_device_2 = {
    .name = "mostafa_device",
    .id = 1,
    .dev = {
        .release = my_device_release}};

/* ============================= */
/* Probe Function                */
/* ============================= */

static int my_probe(struct platform_device *pdev)
{
    pr_info("MY_DRIVER: Device matched!\n");

    pr_info("MY_DRIVER: Device name: %s\n",
            dev_name(&pdev->dev));

    pr_info("MY_DRIVER: Device ID: %d\n",
            pdev->id);

    return 0;
}

/* ============================= */
/* Remove Function               */
/* ============================= */

static void my_remove(struct platform_device *pdev)
{
    pr_info("MY_DRIVER: Device removed: %s\n",
             dev_name(&pdev->dev));
}

/* ============================= */
/* Platform Driver               */
/* ============================= */

static struct platform_driver my_driver = {

    .probe = my_probe,
    .remove = my_remove,

    .driver = {
        .name = "mostafa_device",

    },

};

/* ============================= */
/* Module Init                   */
/* ============================= */

static int __init my_init(void)
{
    int ret;

    /* Register Device 1 */

    ret = platform_device_register(&my_device_1);

    if (ret)
    {
        pr_err("Failed to register Device 1\n");
        return ret;
    }

    pr_info("Device 1 registered\n");

    /* Register Device 2 */

    ret = platform_device_register(&my_device_2);

    if (ret)
    {
        pr_err("Failed to register Device 2\n");

        platform_device_unregister(&my_device_1);

        return ret;
    }

    pr_info("Device 2 registered\n");

    /* Register Driver */

    ret = platform_driver_register(&my_driver);

    if (ret)
    {
        pr_err("Failed to register Driver\n");

        platform_device_unregister(&my_device_2);
        platform_device_unregister(&my_device_1);

        return ret;
    }

    pr_info("Driver registered successfully\n");

    return 0;
}

/* ============================= */
/* Module Exit                   */
/* ============================= */

static void __exit my_exit(void)
{
    platform_driver_unregister(&my_driver);

    platform_device_unregister(&my_device_2);
    platform_device_unregister(&my_device_1);

    pr_info("Module unloaded\n");
}

module_init(my_init);
module_exit(my_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Mostafa");
MODULE_DESCRIPTION("Platform Device and Driver Example");
