
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/platform_device.h>
#include <linux/ioport.h>

/* ============================= */
/* Resources                     */
/* ============================= */

static struct resource my_resources[] = {

    {
        .start = 0x10000000,
        .end = 0x100000FF,
        .name = "my_memory",
        .flags = IORESOURCE_MEM,
    },

    {
        .start = 42,
        .end = 42,
        .name = "my_irq",
        .flags = IORESOURCE_IRQ,
    },

};

static void my_device_release(struct device *dev)
{
    pr_info("MY_DRIVER: Device memory released!\n");
}

/* ============================= */
/* Platform Device               */
/* ============================= */

static struct platform_device my_device = {

    .name = "mostafa_device",
    .id = -1,

    .dev = {
        .release = my_device_release,
    },

    .resource = my_resources,
    .num_resources = ARRAY_SIZE(my_resources),

};

/* ============================= */
/* Probe Function                */
/* ============================= */

static int my_probe(struct platform_device *pdev)
{
    struct resource *mem_res;
    struct resource *irq_res;

    pr_info("MY_DRIVER: Probe started\n");

    /* Get Memory Resource */

    mem_res = platform_get_resource_byname(
        pdev,
        IORESOURCE_MEM,
        "my_memory");

    if (!mem_res)
    {
        pr_err("Memory resource not found\n");
        return -ENODEV;
    }

    /* Print Memory Information */

    pr_info("Memory start: 0x%llx\n",
            (unsigned long long)mem_res->start);

    pr_info("Memory end: 0x%llx\n",
            (unsigned long long)mem_res->end);

    pr_info("Memory size: %llu bytes\n",
            (unsigned long long)resource_size(mem_res));

    /* Get IRQ Resource */

    irq_res = platform_get_resource_byname(
        pdev,
        IORESOURCE_IRQ,
        "my_irq");

    if (!irq_res)
    {
        pr_err("IRQ resource not found\n");
        return -ENODEV;
    }

    /* Print IRQ Information */

    pr_info("IRQ start: %llu\n",
            (unsigned long long)irq_res->start);

    pr_info("IRQ end: %llu\n",
            (unsigned long long)irq_res->end);

    pr_info("MY_DRIVER: Probe completed\n");

    return 0;
}

/* ============================= */
/* Remove Function               */
/* ============================= */

static void my_remove(struct platform_device *pdev)
{
    pr_info("MY_DRIVER: Remove called\n");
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

    ret = platform_device_register(&my_device);

    if (ret)
        return ret;

    ret = platform_driver_register(&my_driver);

    if (ret)
    {
        platform_device_unregister(&my_device);
        return ret;
    }

    pr_info("Module loaded\n");

    return 0;
}

/* ============================= */
/* Module Exit                   */
/* ============================= */

static void __exit my_exit(void)
{
    platform_driver_unregister(&my_driver);

    platform_device_unregister(&my_device);

    pr_info("Module unloaded\n");
}

module_init(my_init);
module_exit(my_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Mostafa");
MODULE_DESCRIPTION("Platform Resource Management");
