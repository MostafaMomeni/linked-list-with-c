
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of.h>

static int pcd_probe(struct platform_device *pdev)
{
    dev_info(&pdev->dev, "PCD Device detected!\n");

    return 0;
}

static void pcd_remove(struct platform_device *pdev)
{
    pr_info("MY_DRIVER: Device removed\n");
}


static const struct of_device_id pcd_dt_match[] = {
    {
        .compatible = "mostafa,pcd-device",
    },
    { }
};

MODULE_DEVICE_TABLE(of, pcd_dt_match);

static struct platform_driver pcd_driver = {
    .probe = pcd_probe,
    .remove= pcd_remove,

    .driver = {
        .name = "pcd-driver",
        .of_match_table = pcd_dt_match,
    },
};

module_platform_driver(pcd_driver);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Mostafa");
MODULE_DESCRIPTION("PCD Device Tree Platform Driver");
