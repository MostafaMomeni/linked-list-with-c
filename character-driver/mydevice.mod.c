#include <linux/module.h>
#include <linux/export-internal.h>
#include <linux/compiler.h>

MODULE_INFO(name, KBUILD_MODNAME);

__visible struct module __this_module
__section(".gnu.linkonce.this_module") = {
	.name = KBUILD_MODNAME,
	.init = init_module,
#ifdef CONFIG_MODULE_UNLOAD
	.exit = cleanup_module,
#endif
	.arch = MODULE_ARCH_INIT,
};



static const struct modversion_info ____versions[]
__used __section("__versions") = {
	{ 0x7598a2b1, "cdev_add" },
	{ 0x21ea10ea, "class_create" },
	{ 0x0d9b4d1c, "device_create" },
	{ 0xe548547f, "class_destroy" },
	{ 0xbd54c8a0, "cdev_del" },
	{ 0x0bc5fb0d, "unregister_chrdev_region" },
	{ 0x5cb46e6d, "validate_usercopy_range" },
	{ 0xa61fd7aa, "__check_object_size" },
	{ 0x092a35a2, "_copy_to_user" },
	{ 0xf64ac983, "__copy_overflow" },
	{ 0x846c13c4, "device_destroy" },
	{ 0x092a35a2, "_copy_from_user" },
	{ 0xd272d446, "__fentry__" },
	{ 0xe8213e80, "_printk" },
	{ 0xd272d446, "__x86_return_thunk" },
	{ 0x9f222e1e, "alloc_chrdev_region" },
	{ 0x6ab12248, "cdev_init" },
	{ 0xe9e2513c, "module_layout" },
};

static const u32 ____version_ext_crcs[]
__used __section("__version_ext_crcs") = {
	0x7598a2b1,
	0x21ea10ea,
	0x0d9b4d1c,
	0xe548547f,
	0xbd54c8a0,
	0x0bc5fb0d,
	0x5cb46e6d,
	0xa61fd7aa,
	0x092a35a2,
	0xf64ac983,
	0x846c13c4,
	0x092a35a2,
	0xd272d446,
	0xe8213e80,
	0xd272d446,
	0x9f222e1e,
	0x6ab12248,
	0xe9e2513c,
};
static const char ____version_ext_names[]
__used __section("__version_ext_names") =
	"cdev_add\0"
	"class_create\0"
	"device_create\0"
	"class_destroy\0"
	"cdev_del\0"
	"unregister_chrdev_region\0"
	"validate_usercopy_range\0"
	"__check_object_size\0"
	"_copy_to_user\0"
	"__copy_overflow\0"
	"device_destroy\0"
	"_copy_from_user\0"
	"__fentry__\0"
	"_printk\0"
	"__x86_return_thunk\0"
	"alloc_chrdev_region\0"
	"cdev_init\0"
	"module_layout\0"
;

MODULE_INFO(depends, "");


MODULE_INFO(srcversion, "B6F2437438DCAF80E8E3986");
