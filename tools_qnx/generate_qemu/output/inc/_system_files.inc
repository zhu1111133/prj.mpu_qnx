@lib/__LIBSSL__=usr/lib/__LIBSSL__
@lib/__LIBCURL__=usr/lib/__LIBCURL__
@lib/__LIBCARES__=usr/lib/__LIBCARES__
@/bin/setkey=sbin/setkey
@lib/__LIBLZMA__=usr/lib/__LIBLZMA__
@[perms=555] bin/cleanup_tmp=__TOOL_DIR__/inputs/cleanup_tmp
@# local/snippets/system_files.custom
@# Placeholder for local list of files to add to system partition
@xbin/secpol=bin/secpol
@lib/dll/devr-virtio.so=lib/dll/devr-virtio.so
@xbin/io-usb-otg=sbin/io-usb-otg
@lib/dll/devu-hcd-xhci.so=lib/dll/devu-hcd-xhci.so
@lib/dll/devu-hcd-ehci.so=lib/dll/devu-hcd-ehci.so
@lib/dll/devu-hcd-uhci.so=lib/dll/devu-hcd-uhci.so
@lib/__LIBUSBDI__=lib/__LIBUSBDI__
@lib/dll/fs-dos.so=lib/dll/fs-dos.so
@etc/systemupdate.sh=output/build/systemupdate.sh
@xbin/diskimage=usr/bin/diskimage
#if defined(OPT_ARCH_aarch64le)
#if defined(OPT_IO_SOCK_DIAG_yes)
@lib/dll/devs-vtnet_mmio-diag.so=lib/dll/devs-vtnet_mmio-diag.so
#else
@lib/dll/devs-vtnet_mmio.so=lib/dll/devs-vtnet_mmio.so
#endif
#elif defined(OPT_ARCH_x86_64)
#if defined(OPT_IO_SOCK_DIAG_yes)
@lib/dll/devs-vtnet_pci-diag.so=lib/dll/devs-vtnet_pci-diag.so
#else
@lib/dll/devs-vtnet_pci.so=lib/dll/devs-vtnet_pci.so
#endif
#endif
