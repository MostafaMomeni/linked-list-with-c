obj-m += pcd_driver.o

PWD := $(shell pwd)

SDK := /home/mostafa/Desktop/c/openwrt-sdk-24.10.5-mediatek-mt7622_gcc-13.3.0_musl.Linux-x86_64

KDIR := /lib/modules/$(shell uname -r)/build

ARM64_KDIR := $(SDK)/build_dir/target-aarch64_cortex-a53_musl/linux-mediatek_mt7622/linux-6.6.119

CROSS_COMPILE := $(SDK)/staging_dir/toolchain-aarch64_cortex-a53_gcc-13.3.0_musl/bin/aarch64-openwrt-linux-musl-

export STAGING_DIR := $(SDK)/staging_dir/target-aarch64_cortex-a53_musl

# Compile for Ubuntu host
all:
	$(MAKE) -C $(KDIR) M=$(PWD) modules

# Compile for Banana Pi R64 (ARM64)
arm64:
	$(MAKE) -C $(ARM64_KDIR) M=$(PWD) ARCH=arm64 CROSS_COMPILE=$(CROSS_COMPILE) modules

# Clean host build
clean:
	$(MAKE) -C $(KDIR) M=$(PWD) clean

# Clean ARM64 build
clean-arm64:
	$(MAKE) -C $(ARM64_KDIR) M=$(PWD) ARCH=arm64 CROSS_COMPILE=$(CROSS_COMPILE) clean