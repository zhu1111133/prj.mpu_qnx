cmd_lib/asm-offsets.s := ccache /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/out/host/toolchain//arm-gnu-toolchain-12.2.rel1-x86_64-aarch64-none-linux-gnu/bin/aarch64-none-linux-gnu-gcc -Wp,-MD,lib/.asm-offsets.s.d -nostdinc -isystem /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/out/host/toolchain/arm-gnu-toolchain-12.2.rel1-x86_64-aarch64-none-linux-gnu/bin/../lib/gcc/aarch64-none-linux-gnu/12.2.1/include -Iinclude  -I/home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/include  -I/home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/arch/arm/include -include /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/include/linux/kconfig.h  -I/home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/. -I. -D__KERNEL__ -D__UBOOT__ -Wall -Wstrict-prototypes -Wno-format-security -fno-builtin -ffreestanding -std=gnu11 -fshort-wchar -fno-strict-aliasing -fno-PIE -Os -fstack-protector-strong -fno-delete-null-pointer-checks -Wno-pointer-sign -Wno-stringop-truncation -Wno-zero-length-bounds -Wno-array-bounds -Wno-stringop-overflow -Wno-maybe-uninitialized -fmacro-prefix-map=/home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/= -g -fstack-usage -Wno-format-nonliteral -Wno-address-of-packed-member -Wno-unused-but-set-variable -Werror=date-time -Wno-packed-not-aligned -Werror -D__ARM__ -fno-pic -mstrict-align -ffunction-sections -fdata-sections -fno-common -ffixed-r9 -mgeneral-regs-only -fno-common -ffixed-x18 -pipe -march=armv8-a+crc -D__LINUX_ARM_ARCH__=8  -I/home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/arch/arm/mach-hobot/include -DDO_DEPS_ONLY    -DKBUILD_BASENAME='"asm_offsets"'  -DKBUILD_MODNAME='"asm_offsets"'  -fverbose-asm -S -o lib/asm-offsets.s /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/lib/asm-offsets.c

source_lib/asm-offsets.s := /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/lib/asm-offsets.c

deps_lib/asm-offsets.s := \
    $(wildcard include/config/sys/malloc/f/len.h) \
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
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/include/common.h \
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
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/include/errno.h \
    $(wildcard include/config/errno/str.h) \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/include/linux/errno.h \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/include/time.h \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/include/linux/typecheck.h \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/include/linux/types.h \
    $(wildcard include/config/uid16.h) \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/include/linux/posix_types.h \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/include/linux/stddef.h \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/include/linux/compiler_types.h \
    $(wildcard include/config/have/arch/compiler/h.h) \
    $(wildcard include/config/enable/must/check.h) \
    $(wildcard include/config/optimize/inlining.h) \
    $(wildcard include/config/cc/has/asm/inline.h) \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/include/linux/compiler_attributes.h \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/include/linux/compiler-gcc.h \
    $(wildcard include/config/retpoline.h) \
    $(wildcard include/config/arch/use/builtin/bswap.h) \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/arch/arm/include/asm/posix_types.h \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/arch/arm/include/asm/types.h \
    $(wildcard include/config/phys/64bit.h) \
    $(wildcard include/config/dma/addr/t/64bit.h) \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/include/asm-generic/int-ll64.h \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/out/host/toolchain/arm-gnu-toolchain-12.2.rel1-x86_64-aarch64-none-linux-gnu/lib/gcc/aarch64-none-linux-gnu/12.2.1/include/stdbool.h \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/include/linux/printk.h \
    $(wildcard include/config/loglevel.h) \
    $(wildcard include/config/log.h) \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/include/log.h \
    $(wildcard include/config/log/max/level.h) \
    $(wildcard include/config/panic/hang.h) \
    $(wildcard include/config/log/error/return.h) \
    $(wildcard include/config/logf/file.h) \
    $(wildcard include/config/logf/line.h) \
    $(wildcard include/config/logf/func.h) \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/include/stdio.h \
    $(wildcard include/config/tpl/serial.h) \
    $(wildcard include/config/spl/serial.h) \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/out/host/toolchain/arm-gnu-toolchain-12.2.rel1-x86_64-aarch64-none-linux-gnu/lib/gcc/aarch64-none-linux-gnu/12.2.1/include/stdarg.h \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/include/linux/compiler.h \
    $(wildcard include/config/trace/branch/profiling.h) \
    $(wildcard include/config/profile/all/branches.h) \
    $(wildcard include/config/stack/validation.h) \
    $(wildcard include/config/kasan.h) \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/include/linker_lists.h \
    $(wildcard include/config/linker/list/align.h) \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/include/dm/uclass-id.h \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/include/linux/bitops.h \
    $(wildcard include/config/sandbox/bits/per/long.h) \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/include/asm-generic/bitsperlong.h \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/include/linux/kernel.h \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/arch/arm/include/asm/bitops.h \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/include/asm-generic/bitops/__ffs.h \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/include/asm-generic/bitops/__fls.h \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/include/asm-generic/bitops/fls.h \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/include/asm-generic/bitops/fls64.h \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/arch/arm/include/asm/proc-armv/system.h \
    $(wildcard include/config/cpu/sa1100.h) \
    $(wildcard include/config/cpu/sa110.h) \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/include/linux/list.h \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/include/linux/poison.h \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/include/linux/string.h \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/arch/arm/include/asm/string.h \
    $(wildcard include/config/use/arch/memcpy.h) \
    $(wildcard include/config/use/arch/memmove.h) \
    $(wildcard include/config/use/arch/memset.h) \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/include/linux/linux_string.h \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/arch/arm/include/asm/u-boot.h \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/include/asm-generic/u-boot.h \
    $(wildcard include/config/mpc8xx.h) \
    $(wildcard include/config/e500.h) \
    $(wildcard include/config/mpc86xx.h) \
    $(wildcard include/config/m68k.h) \
    $(wildcard include/config/mpc83xx.h) \
    $(wildcard include/config/cpm2.h) \
    $(wildcard include/config/extra/clock.h) \
    $(wildcard include/config/nr/dram/banks.h) \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/arch/arm/include/asm/u-boot-arm.h \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/include/display_options.h \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/include/vsprintf.h \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/include/env_internal.h \
    $(wildcard include/config/env/is/in/flash.h) \
    $(wildcard include/config/env/addr/redund.h) \
    $(wildcard include/config/env/addr.h) \
    $(wildcard include/config/sys/monitor/base.h) \
    $(wildcard include/config/env/size.h) \
    $(wildcard include/config/sys/monitor/len.h) \
    $(wildcard include/config/env/is/embedded.h) \
    $(wildcard include/config/env/is/in/nand.h) \
    $(wildcard include/config/env/offset/oob.h) \
    $(wildcard include/config/env/offset/redund.h) \
    $(wildcard include/config/sys/redundand/environment.h) \
    $(wildcard include/config/sys/malloc/len.h) \
    $(wildcard include/config/env/is/in/nvram.h) \
    $(wildcard include/config/cmd/saveenv.h) \
    $(wildcard include/config/saveenv.h) \
    $(wildcard include/config/cmd/eraseenv.h) \
    $(wildcard include/config/env/ext4/interface.h) \
    $(wildcard include/config/env/ext4/device/and/part.h) \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/include/compiler.h \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/out/host/toolchain/arm-gnu-toolchain-12.2.rel1-x86_64-aarch64-none-linux-gnu/lib/gcc/aarch64-none-linux-gnu/12.2.1/include/stddef.h \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/arch/arm/include/asm/byteorder.h \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/include/linux/byteorder/little_endian.h \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/include/linux/byteorder/swab.h \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/include/linux/byteorder/generic.h \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/include/asm-offsets.h \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/arch/arm/include/asm/global_data.h \
    $(wildcard include/config/fsl/esdhc.h) \
    $(wildcard include/config/fsl/esdhc/imx.h) \
    $(wildcard include/config/u/qe.h) \
    $(wildcard include/config/at91family.h) \
    $(wildcard include/config/sys/icache/off.h) \
    $(wildcard include/config/sys/dcache/off.h) \
    $(wildcard include/config/sys/mem/reserve/secure.h) \
    $(wildcard include/config/resv/ram.h) \
    $(wildcard include/config/arch/omap2plus.h) \
    $(wildcard include/config/fsl/lsch3.h) \
    $(wildcard include/config/sys/fsl/has/dp/ddr.h) \
    $(wildcard include/config/arch/imx8.h) \
    $(wildcard include/config/arch/imx8ulp.h) \
    $(wildcard include/config/hb/hw/config/dtb.h) \
    $(wildcard include/config/lto.h) \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/include/asm-generic/global_data.h \
    $(wildcard include/config/lcd.h) \
    $(wildcard include/config/video.h) \
    $(wildcard include/config/dm/video.h) \
    $(wildcard include/config/post.h) \
    $(wildcard include/config/board/types.h) \
    $(wildcard include/config/pre/console/buffer.h) \
    $(wildcard include/config/dm.h) \
    $(wildcard include/config/of/platdata/driver/rt.h) \
    $(wildcard include/config/of/platdata/rt.h) \
    $(wildcard include/config/timer.h) \
    $(wildcard include/config/of/live.h) \
    $(wildcard include/config/multi/dtb/fit.h) \
    $(wildcard include/config/trace.h) \
    $(wildcard include/config/sys/i2c/legacy.h) \
    $(wildcard include/config/pci/bootdelay.h) \
    $(wildcard include/config/console/record.h) \
    $(wildcard include/config/bootstage.h) \
    $(wildcard include/config/bloblist.h) \
    $(wildcard include/config/handoff.h) \
    $(wildcard include/config/translation/offset.h) \
    $(wildcard include/config/generate/acpi/table.h) \
    $(wildcard include/config/generate/smbios/table.h) \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/include/fdtdec.h \
    $(wildcard include/config/of/embed.h) \
    $(wildcard include/config/of/board.h) \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/include/linux/libfdt.h \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/include/linux/libfdt_env.h \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/include/linux/../../scripts/dtc/libfdt/libfdt.h \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/include/linux/../../scripts/dtc/libfdt/libfdt_env.h \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/include/linux/../../scripts/dtc/libfdt/fdt.h \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/include/pci.h \
    $(wildcard include/config/sys/pci/64bit.h) \
    $(wildcard include/config/dm/pci/compat.h) \
    $(wildcard include/config/mpc85xx.h) \
    $(wildcard include/config/pci/sriov.h) \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/include/pci_ids.h \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/include/dm/pci.h \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/include/membuff.h \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/include/linux/build_bug.h \
  /home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/chipcode/j6e_sdk_qnx/uboot/include/linux/kbuild.h \

lib/asm-offsets.s: $(deps_lib/asm-offsets.s)

$(deps_lib/asm-offsets.s):
