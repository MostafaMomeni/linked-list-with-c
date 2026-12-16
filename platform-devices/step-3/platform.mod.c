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
	{ 0xe8213e80, "_printk" },
	{ 0xd272d446, "__x86_return_thunk" },
	{ 0x2f23b4dd, "platform_get_resource_byname" },
	{ 0x19882fb8, "platform_driver_unregister" },
	{ 0xd272d446, "__fentry__" },
	{ 0x3ea1ff8a, "platform_device_register" },
	{ 0x655ea645, "__platform_driver_register" },
	{ 0x595ca93f, "platform_device_unregister" },
	{ 0xe9e2513c, "module_layout" },
};

static const u32 ____version_ext_crcs[]
__used __section("__version_ext_crcs") = {
	0xe8213e80,
	0xd272d446,
	0x2f23b4dd,
	0x19882fb8,
	0xd272d446,
	0x3ea1ff8a,
	0x655ea645,
	0x595ca93f,
	0xe9e2513c,
};
static const char ____version_ext_names[]
__used __section("__version_ext_names") =
	"_printk\0"
	"__x86_return_thunk\0"
	"platform_get_resource_byname\0"
	"platform_driver_unregister\0"
	"__fentry__\0"
	"platform_device_register\0"
	"__platform_driver_register\0"
	"platform_device_unregister\0"
	"module_layout\0"
;

MODULE_INFO(depends, "");


MODULE_INFO(srcversion, "A330282E5F3BDE25F5B53C4");
