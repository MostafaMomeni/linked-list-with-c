
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/platform_device.h>
#include <linux/slab.h>

/* Register offsets */
#define REG_DATA 0
#define REG_DIRECTION 1
#define REG_ENABLE 2
#define REG_STATUS 3

/* Number of registers */
#define REG_COUNT 4

/* Fake hardware register bank */
struct my_device_data
{
    u32 registers[REG_COUNT];
};

static void my_device_release(struct device *dev)
{
    pr_info("MY_DRIVER: Device memory released!\n");
}

/* Platform Device */
static struct platform_device my_device = {
    .name = "mostafa_register_device",
    .id = -1,

    .dev = {
        .release = my_device_release,
    }};

/* Probe Function */
static int my_probe(struct platform_device *pdev)
{
    struct my_device_data *data;

    u32 value;

    pr_info("MY_DRIVER: Probe started\n");

    /* Allocate memory */
    data = devm_kzalloc(
        &pdev->dev,
        sizeof(*data),
        GFP_KERNEL);

    if (!data)
        return -ENOMEM;

    /* Initialize registers */

    data->registers[REG_DATA] = 0x00;
    data->registers[REG_DIRECTION] = 0x00;
    data->registers[REG_ENABLE] = 0x00;
    data->registers[REG_STATUS] = 0x00;

    /* Store private data */

    platform_set_drvdata(pdev, data);

    /* Write to DATA register */

    data->registers[REG_DATA] = 0x01;

    pr_info("MY_DRIVER: DATA register written\n");

    /* Read DATA register */

    value = data->registers[REG_DATA];

    pr_info("MY_DRIVER: DATA = 0x%x\n", value);

    /* Configure direction */

    data->registers[REG_DIRECTION] = 0x01;

    /* Enable device */

    data->registers[REG_ENABLE] = 0x01;

    /* Set status */

    data->registers[REG_STATUS] = 0x01;

    /* Read all registers */

    pr_info("DATA:      0x%x\n",
            data->registers[REG_DATA]);

    pr_info("DIRECTION: 0x%x\n",
            data->registers[REG_DIRECTION]);

    pr_info("ENABLE:    0x%x\n",
            data->registers[REG_ENABLE]);

    pr_info("STATUS:    0x%x\n",
            data->registers[REG_STATUS]);

    pr_info("MY_DRIVER: Probe completed\n");

    return 0;
}

/* Remove Function */
static void my_remove(struct platform_device *pdev)
{
    pr_info("MY_DRIVER: Device removed\n");
}

/* Platform Driver */
static struct platform_driver my_driver = {

    .probe = my_probe,
    .remove = my_remove,

    .driver = {
        .name = "mostafa_register_device",
    },
};

/* Module Init */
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

    pr_info("MY_DRIVER: Module loaded\n");

    return 0;
}

/* Module Exit */
static void __exit my_exit(void)
{
    platform_driver_unregister(&my_driver);

    platform_device_unregister(&my_device);

    pr_info("MY_DRIVER: Module unloaded\n");
}

module_init(my_init);
module_exit(my_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Mostafa");
MODULE_DESCRIPTION("Register Access Simulation");
