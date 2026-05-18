#define __SYS_TRUST_OPT__
#define __PAM_SECPOL_CONFIG__
#define __RANDOM_OTHER_ENTROPY__ -l devr-virtio.so:mem=0xa003a00
#define __STARTUP_OPTS__ -m 1G
#define __IO_USB_OTG_OPTIONS__ -d hcd-uhci -d hcd-ehci -d hcd-xhci
#define __SYS_SIZE__ 40960
#define __SYS_INODES__ 1000
#define __DATA_SIZE__ 122880
#define __DATA_INODES__ 3000
#define __TOOL_DIR__ /home/tor6hc/mnt/ws/chipcode/j6b_sdk/build_tools/Compiler/qnx800/host/linux/x86_64/../../common/mkqnximage
#define __EXTRA_PROC_OPTIONS__ 
#define __EXTRA_STARTUP_OPTIONS__ 
#define __MKFS_PATH__ /home/tor6hc/mnt/ws/chipcode/j6b_sdk/build_tools/Compiler/qnx800/target/qnx/aarch64le:/home/tor6hc/mnt/ws/chipcode/j6b_sdk/build_tools/Compiler/qnx800/target/qnx/aarch64le/boot/sys:/home/tor6hc/mnt/ws/chipcode/j6b_sdk/build_tools/Compiler/qnx800/target/qnx:.
#define __LIBBZ2__ libbz2.so.1
#define __LIBC__ libc.so.6
#define __LIBCPLUSPLUS__ libc++.so.2
#define __LIBCAM__ libcam.so.2
#define __LIBCARES__ libcares.so.8
#define __LIBCATALOG__ libcatalog.so.1
#define __LIBCRYPTO__ libcrypto.so.3
#define __LIBCURL__ libcurl.so.12
#define __LIBDNS_SD__ libdns_sd.so.1
#define __LIBEDIT__ libedit.so.0
#define __LIBEXPAT__ libexpat.so.2
#define __LIBFDT__ libfdt.so.1
#define __LIBFREETYPE__ libfreetype.so.24
#define __LIBFSNOTIFY__ libfsnotify.so.1
#define __LIBICONV__ libiconv.so.1
#define __LIBINTL__ libintl.so.1
#define __LIBIPERF__ libiperf.so.0
#define __LIBJAIL__ libjail.so.1
#define __LIBJSON__ libjson.so.1
#define __LIBLZ4__ liblz4.so.1
#define __LIBLZMA__ liblzma.so.5
#define __LIBM__ libm.so.3
#define __LIBNCURSESW__ libncursesw.so.1
#define __LIBPAM__ libpam.so.2
#define __LIBPANELW__ libpanelw.so.1
#define __LIBPCI__ libpci.so.3.0
#define __LIBPNG16__ libpng16.so.16
#define __LIBQCRYPTO__ libqcrypto.so.1.0
#define __LIBQH__ libqh.so.1
#define __LIBRCHECK__ librcheck.so.1
#define __LIBREGEX__ libregex.so.1
#define __LIBSECPOL__ libsecpol.so.1
#define __LIBSLOG2__ libslog2.so.1
#define __LIBSLOG2PARSE__ libslog2parse.so.1
#define __LIBSLOG2SHIM__ libslog2shim.so.1
#define __LIBSOCKET__ libsocket.so.4
#define __LIBSSL__ libssl.so.3
#define __LIBTRACELOG__ libtracelog.so.1
#define __LIBUBSAN__ libubsan.so.1
#define __LIBUNWIND__ libunwind.so.8
#define __LIBUSBDCI__ libusbdci.so.2
#define __LIBUSBDI__ libusbdi.so.2
#define __LIBXML2__ libxml2.so.2
#define __LIBZ__ libz.so.2
#define __LIBZSTD__ libzstd.so.1
#if defined(OPT_ARCH_x86_64)
@
#define __STARTUP__ startup-x86 -D8250..115200 -zz
#define __DEVB_NAME__ devb-eide
#define __DEVC_NAME__ devc-ser8250
#define __DEVC_PATH__ /dev/ser1
@
#if defined(OPT_BOOT_MODE_uefi)
#define __VIRTUAL__ x86_64,uefi
#else
#define __VIRTUAL__ x86_64,multiboot
#endif
#define __LD_QNX__ ldqnx-64.so.2
@
#define __BOOT_ADDR__ 20m
#define __IOPKT_OPTS__
#define __DEVB_OPTS__
#define __DEVC_OPTS__
#define __HAS_PCI__
#define __PCI_HW_MODULE__ pci_hw-Intel_x86.so
@
#define __NETDRIVER__ -d vtnet_pci
#define __NETDEVICE__ vtnet0
@
#elif defined(OPT_ARCH_aarch64le)
@
#define __BOOT_ADDR__ 0x40080000
#if defined(OPT_LARGE_PAGE_yes)
#define __VIRTUAL__ aarch64le,raw
#define __STARTUP__ startup-qemu-virt -Xpagesize=0x10000
#else
#define __VIRTUAL__ aarch64le,raw
#define __STARTUP__ startup-qemu-virt
#endif
#define __LD_QNX__ ldqnx-64.so.2
#define __DEVB_NAME__ devb-virtio
#define __DEVB_OPTS__ virtio smem=0xa003e00,irq=79
#define __DEVC_NAME__ devc-serpl011
#define __DEVC_OPTS__ -F 0x9000000,33
#define __DEVC_PATH__ /dev/ser1
#define __NETDRIVER__ -m fdt -d vtnet_mmio
#define __NETDEVICE__ vtnet0
@
#else
@#error Unknown architecture
#endif
@
#define __PCI_HW_CONFIG_FILE__
@
#define __GRAPHICS_VIRTIO_DRM__
