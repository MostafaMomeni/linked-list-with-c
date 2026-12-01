obj-m += hello.o

KDIR := $(HOME)/Desktop/c/openwrt-sdk-24.10.5-mediatek-mt7622_gcc-13.3.0_musl.Linux-x86_64/build_dir/target-aarch64_cortex-a53_musl/linux-mediatek_mt7622/linux-6.6.119

TOOLCHAIN := $(HOME)/Desktop/c/openwrt-sdk-24.10.5-mediatek-mt7622_gcc-13.3.0_musl.Linux-x86_64/staging_dir/toolchain-aarch64_cortex-a53_gcc-13.3.0_musl/bin

ARCH := arm64
CROSS_COMPILE := $(TOOLCHAIN)/aarch64-openwrt-linux-

all:
	$(MAKE) -C $(KDIR) M=$(PWD) ARCH=$(ARCH) CROSS_COMPILE=$(CROSS_COMPILE) modules

clean:
	$(MAKE) -C $(KDIR) M=$(PWD) clean