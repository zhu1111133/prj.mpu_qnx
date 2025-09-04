cmd_u-boot.lds := ccache /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/out/host/toolchain//arm-gnu-toolchain-12.2.rel1-x86_64-aarch64-none-linux-gnu/bin/aarch64-none-linux-gnu-gcc -E -Wp,-MD,./.u-boot.lds.d -D__KERNEL__ -D__UBOOT__ -D__ARM__          -fno-pic  -mstrict-align -ffunction-sections -fdata-sections -fno-common -ffixed-r9  -mgeneral-regs-only    -fno-common -ffixed-x18 -pipe -march=armv8-a+crc -D__LINUX_ARM_ARCH__=8  -I/home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/arch/arm/mach-hobot/include -Iinclude  -I/home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/include  -I/home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/arch/arm/include -include /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/include/linux/kconfig.h -nostdinc -isystem /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/out/host/toolchain/arm-gnu-toolchain-12.2.rel1-x86_64-aarch64-none-linux-gnu/bin/../lib/gcc/aarch64-none-linux-gnu/12.2.1/include -ansi -include /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/include/u-boot/u-boot.lds.h -DCPUDIR=arch/arm/cpu/armv8  -D__ASSEMBLY__ -x assembler-with-cpp -std=c99 -P -o u-boot.lds /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/arch/arm/cpu/armv8/u-boot.lds

source_u-boot.lds := /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/arch/arm/cpu/armv8/u-boot.lds

deps_u-boot.lds := \
    $(wildcard include/config/armv8/secure/base.h) \
    $(wildcard include/config/armv8/psci.h) \
    $(wildcard include/config/armv8/psci/nr/cpus.h) \
    $(wildcard include/config/linux/kernel/image/header.h) \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/include/linux/kconfig.h \
    $(wildcard include/config/booger.h) \
    $(wildcard include/config/foo.h) \
    $(wildcard include/config/spl/.h) \
    $(wildcard include/config/tpl/.h) \
    $(wildcard include/config/tools/.h) \
    $(wildcard include/config/tpl/build.h) \
    $(wildcard include/config/spl/build.h) \
    $(wildcard include/config/tools/foo.h) \
    $(wildcard include/config/spl/foo.h) \
    $(wildcard include/config/tpl/foo.h) \
    $(wildcard include/config/option.h) \
    $(wildcard include/config/acme.h) \
    $(wildcard include/config/spl/acme.h) \
    $(wildcard include/config/tpl/acme.h) \
    $(wildcard include/config/if/enabled/int.h) \
    $(wildcard include/config/int/option.h) \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/include/u-boot/u-boot.lds.h \
  include/config.h \
    $(wildcard include/config/boarddir.h) \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/include/config_uncmd_spl.h \
    $(wildcard include/config/spl/dm.h) \
    $(wildcard include/config/dm/serial.h) \
    $(wildcard include/config/dm/i2c.h) \
    $(wildcard include/config/dm/spi.h) \
    $(wildcard include/config/dm/stdio.h) \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/include/configs/hobot-j6e.h \
    $(wildcard include/config/cmd/mmc.h) \
    $(wildcard include/config/cmd/usb.h) \
    $(wildcard include/config/cmd/scsi.h) \
    $(wildcard include/config/cmd/virtio.h) \
    $(wildcard include/config/cmd/nvme.h) \
    $(wildcard include/config/cmd/dhcp.h) \
    $(wildcard include/config/cmd/ab/select.h) \
    $(wildcard include/config/target/evm/j6e.h) \
    $(wildcard include/config/extra/env/settings.h) \
    $(wildcard include/config/sys/noncached/memory.h) \
    $(wildcard include/config/sys/baudrate/table.h) \
    $(wildcard include/config/spl/text/base.h) \
    $(wildcard include/config/spl/max/size.h) \
    $(wildcard include/config/spl/bss/start/addr.h) \
    $(wildcard include/config/spl/bss/max/size.h) \
    $(wildcard include/config/spl/stack.h) \
    $(wildcard include/config/spl/stack/size.h) \
    $(wildcard include/config/malloc/f/addr.h) \
    $(wildcard include/config/spl/stack/r/addr.h) \
    $(wildcard include/config/sys/spl/malloc/start.h) \
    $(wildcard include/config/sys/spl/malloc/size.h) \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/include/config_distro_bootcmd.h \
    $(wildcard include/config/hobot/j6.h) \
    $(wildcard include/config/sandbox.h) \
    $(wildcard include/config/cmd/ubifs.h) \
    $(wildcard include/config/efi/loader.h) \
    $(wildcard include/config/arm64.h) \
    $(wildcard include/config/arm.h) \
    $(wildcard include/config/x86/run/32bit.h) \
    $(wildcard include/config/x86/run/64bit.h) \
    $(wildcard include/config/arch/rv32i.h) \
    $(wildcard include/config/arch/rv64i.h) \
    $(wildcard include/config/cmd/bootefi/bootmgr.h) \
    $(wildcard include/config/sata.h) \
    $(wildcard include/config/nvme.h) \
    $(wildcard include/config/scsi.h) \
    $(wildcard include/config/ide.h) \
    $(wildcard include/config/pci.h) \
    $(wildcard include/config/x86.h) \
    $(wildcard include/config/cmd/pxe.h) \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/arch/arm/include/asm/config.h \
    $(wildcard include/config/sys/boot/ramdisk/high.h) \
    $(wildcard include/config/arch/ls1021a.h) \
    $(wildcard include/config/cpu/pxa27x.h) \
    $(wildcard include/config/cpu/monahans.h) \
    $(wildcard include/config/cpu/pxa25x.h) \
    $(wildcard include/config/fsl/layerscape.h) \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/include/linux/kconfig.h \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/include/config_fallbacks.h \
    $(wildcard include/config/spl.h) \
    $(wildcard include/config/spl/pad/to.h) \
    $(wildcard include/config/sys/cbsize.h) \
    $(wildcard include/config/cmd/kgdb.h) \
    $(wildcard include/config/sys/pbsize.h) \
    $(wildcard include/config/sys/prompt.h) \
    $(wildcard include/config/sys/maxargs.h) \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/arch/arm/include/asm/psci.h \
    $(wildcard include/config/armv7/psci/nr/cpus.h) \

u-boot.lds: $(deps_u-boot.lds)

$(deps_u-boot.lds):
