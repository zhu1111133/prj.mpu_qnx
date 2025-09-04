CONFIG_SPL_STACK_SIZE=0x2000
CONFIG_SYS_CBSIZE=256
CONFIG_SYS_SPL_MALLOC_SIZE=0x200000
CONFIG_SPL_BUILD=y
CONFIG_SYS_MAXARGS=16
CONFIG_EXTRA_ENV_SETTINGS=""stdout=serial0stdin=serial0stderr=serial0scriptaddr=0xA82000000fdt_addr_r=0xF00000000xen_addr_r=0x8a0000000kernel_addr_r=0x890000000domu1_addr_r=0x8f0000000ramdisk_addr_r=0x980000000ramdisk_max_size=0x40000000dfu_load_kernel=setenv dfu_alt_info kernel ram $kernel_addr_r 0x2000000; dfu 0 ram 00dfu_load_rootfs=setenv dfu_alt_info rootfs ram $ramdisk_addr_r $ramdisk_max_size; dfu 0 ram 00dfu_load_fdt=setenv dfu_alt_info fdt ram $fdt_addr_r 0x2000000; dfu 0 ram 00img_kernel=vmlinuz-6.1.12-rt70img_ramfs=initrd.img-6.1.12-rt70img_dtb=hobot-j6e-evm.dtb0hb_fdt_cmd=fdt addr $fdt_addr_r; fdt boa0hb_tftpboot=booti $kernel_addr_r $ramdisk_addr_r:$ramdisk_max_size $fdt_addr_r0ensure_ip=if test x${ipaddr} = x; then dhcp; fi0tftpboot_kernel=tftpboot $kernel_addr_r $img_kernel0tftpboot_initramfs=tftpboot $ramdisk_addr_r $img_ramfs0tftpboot_dtb=tftpboot $fdt_addr_r $img_dtb0tftpboot_cmd=run ensure_ip; run tftpboot_kernel; run tftpboot_initramfs; run tftpboot_dtb; run hb_fdt_cmd; run hb_tftpboot0fastboot.interface=blk0fastboot_bootcmd=run hb_tftpboot0domu1_ramdisk_addr_r=0x980000000domu2_addr_r=0x9a0000000domu2_ramdisk_addr_r=0x9c0000000kernel_comp_addr_r=0x8C0000000kernel_comp_size=0x40000000mtd_limit_size=0x2000000bootdelay=00silent=10" ENV_MMC_RECOVERY_CMD "=" MMC_RECOVERY_BOOT "0" ENV_SCSI_RECOVERY_CMD "=" SCSI_RECOVERY_BOOT "0" ENV_AB_SELECT_CMD "=" AB_SELECT "0" ENV_AVB_VERIFY_BOOT_CMD "=hb_avb_helper $bootintf $bootdev ${slot_suffix} 0" ENV_ENTER_SAFETY_CMD "=" SAFETY_CMD "0" ENV_BOOTINTF "=mmc0" ENV_BOOTDEV "=00" PCIE_ENV BOOTENV"
CONFIG_SPL_STACK=0x08035000
CONFIG_SYS_BOOT_RAMDISK_HIGH=y
CONFIG_SPL_MAX_SIZE=0x30000
CONFIG_SYS_BAUDRATE_TABLE="{ 9600, 19200, 38400, 57600, 115200, 230400, 460800, 921600 }"
CONFIG_SPL_BSS_MAX_SIZE=0x2000
CONFIG_SPL_BSS_START_ADDR=0x08033000
CONFIG_SPL_PAD_TO=$(CONFIG_SPL_MAX_SIZE)
CONFIG_SYS_SPL_MALLOC_START=0xA1100000
CONFIG_SYS_PBSIZE="(CONFIG_SYS_CBSIZE + sizeof(CONFIG_SYS_PROMPT) + 16)"
CONFIG_SYS_NONCACHED_MEMORY="(1 << 20)"
CONFIG_BOARDDIR="board/hobot/evm"
CONFIG_MALLOC_F_ADDR=0x08037000
