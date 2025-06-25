## Boot parameters
define(`__LD_QNX__',            `ldqnx-64.so.2')
define(`__BOOT_ADDR__',         `0x90000000')
define(`__ARCH__',              `aarch64le')
define(`__TYPE__',              `raw')
define(`__COMPRESS_ATTR__',     `+compress')
define(`__PROCNTO_MODULES__',   `')
define(`__STARTUP__',           `startup-hobotj6x-evm')
define(`__STARTUP_OPTS__',      `-W10000 -u arg')
define(`__PROCNTO__',           `procnto-smp-instr')
define(`__PROCNTO_OPTS__',      `-v')

## Console
define(`__CONSOLE__',           `__DEVC_DEV__')

## Network driver
define(`__NET_DRVR__', `devs-dwceqos.so')
define(`__NET_PHY_OPTS__', `')
define(`__NET_OPTS__', `-m fdt -m phy_fdt -d dwceqos')
define(`__NET_DEV__', `dwceqos0 dwceqos1')

## Serial driver
define(`__DEVC_DRVR__', `devc-ser8250-dw')
define(`__DEVC_OPTS__', `-b921600 -c200000000/16 -e -F 0x394b0000^2,186')
define(`__DEVC_DEV__', `/dev/ser1')

## DMA
define(`__DMA_DRVR__', `libdma-j6e-mdma.so,libdma-j6e-pdma.so')

define(`__DEVC_START__', `
    #######################################################################
    ## Console SERIAL driver
    #######################################################################
    display_msg "Starting serial driver (__DEVC_DEV__) ..."
    __DEVC_DRVR__ __DEVC_OPTS__
    waitfor __DEVC_DEV__ 4
')

## WDT kick
define(`__WDT_DRVR__', `wdtkick')
define(`__WDT_OPTS__', `-a 0x30100000 -t 5000 -W0x0c:0x76')

define(`__WDT_START__', `
    ############################################################################################
    ## WatchDog utility
    ## Watchdog 0: kick every 5 seconds timeout set to ~10 seconds that startup is given -W parameter
    ############################################################################################
    display_msg "Starting watchdog kick ..."
    __WDT_DRVR__ __WDT_OPTS__
')

## SPI driver
define(`__IO_SPI_DRVR__', `spi-dwc-hobotj6x')

define(`__IO_SPI_CFG_CONTENTS__', `
[globals]
verbose=7

[bus]
busno=0
name=spi0
base=0x39800000
irq=195
input_clock=200000000
bs=cs_max=2

[dev]
parent_busno=0
devno=0
name=dev0
clock_rate=5000000
cpha=1
cpol=1
bit_order=msb
word_width=8

[dev]
parent_busno=0
devno=1
name=dev1
clock_rate=5000000
cpha=1
cpol=1
bit_order=msb
word_width=8

[bus]
busno=1
name=spi1
base=0x39810000
irq=196
input_clock=200000000
bs=cs_max=2,loopback

[dev]
parent_busno=1
devno=0
name=dev0
clock_rate=5000000
cpha=1
cpol=1
bit_order=msb
word_width=32
')

## Graphics support
define(`__GRAPHICS_LIB_PATH__', `/usr/lib/graphics/j6e')
define(`__GRAPHICS_SCREEN_CFG_PATH__', `/usr/lib/graphics/j6e/graphics.conf')
define(`__GRAPHICS_SCREEN_OPT__', `-c __GRAPHICS_SCREEN_CFG_PATH__')
define(`__GRAPHICS_SCREEN_CFG_CONTENTS__', `
begin khronos
  begin egl display 1
    egl-dlls = libmali-gles.so
    glesv1-dlls = libmali-gles.so
    glesv2-dlls = libmali-gles.so
    gpu-dlls = libmali-kbase-TBAX.so
  end egl display
end khronos

begin winmgr
  begin globals
    alloc-config = stdbuf
    blit-config = sw
  end globals

  begin virtual display
    id_string = virtual-1
    video-mode = 1280 x 768 @ 60
    format = rgba8888
    usage =  sw
  end virtual display
end winmgr
')
define(`__GRAPHICS_BOARD_SPECIFIC_FILES__', `
################################################################################################
## Screen Board Support hobotj6x
################################################################################################
[uid=0 gid=0 perms=0755] /usr/lib/graphics/j6e/libmali-gles.so=graphics/j6e/libmali-gles.so
[uid=0 gid=0 perms=0755] /usr/lib/graphics/j6e/libmali-kbase-TBAX.so=graphics/j6e/libmali-kbase-TBAX.so

[uid=0 gid=0 perms=0755] /usr/lib/libeventfd.so=libeventfd.so

[uid=0 gid=0 perms=0755] __GRAPHICS_SCREEN_CFG_PATH__ = {
ifdef(`__GRAPHICS_SCREEN_CFG_CONTENTS__', `__GRAPHICS_SCREEN_CFG_CONTENTS__')
}
')

define(`__GRAPHICS_START__', `
    ############################################################################################
    ## Start the screen graphics
    ############################################################################################
    display_msg "Starting Screen Graphics ..."
    screen __GRAPHICS_SCREEN_OPT__
    waitfor /dev/screen
')

## Block driver
define(`__BLOCK_DRVR__', `devb-sdmmc-hobotj6x, devb-ufs')

define(`__DEVB_SDMMC_DRVR__', `devb-sdmmc-hobotj6x')
define(`__DEVB_SDMMC_OPTS__', `sdio addr=0x394e0200,irq=197,emmc')
define(`__DEVB_SDMMC_DEV__', `/dev/hd0')

define(`__DEVB_SDMMC_START__', `
    #######################################################################
    ## SD memory card / eMMC driver
    #######################################################################
    display_msg "Starting SDMMC driver..."
    __DEVB_SDMMC_DRVR__ __DEVB_SDMMC_OPTS__
    waitfor __DEVB_SDMMC_DEV__ 4
')

define(`__DEVB_UFS_DRVR__', `devb-ufs')
define(`__DEVB_UFS_LIB__', `devb-ufs-hobot-j6x.so')
define(`__DEVB_UFS_OPTS__', `ufs hc=/lib/dll/__DEVB_UFS_LIB__,ioport=0x39410000,irq=203')
define(`__DEVB_UFS_DEV__', `/dev/hd1')

define(`__DEVB_UFS_START__', `
    #######################################################################
    ## UFS driver
    #######################################################################
    display_msg "Starting UFS driver..."
    __DEVB_UFS_DRVR__ __DEVB_UFS_OPTS__
    waitfor __DEVB_UFS_DEV__ 4
')

define(`__DEVB_DRVR_START__', `
    __DEVB_SDMMC_START__
    __DEVB_UFS_START__
')

## USB xHCI host driver
define(`__USB_HOST_DRVR__', `devu-hcd-hobot_j6x-dwc3-xhci.so')
define(`__USB_HOST_OPTS__', `-d hobot_j6x-dwc3-xhci ioport=0x39820000,irq=199')
define(`__USB_HOST_DEV__', `/dev/usb/__USB_HOST_DRVR__')

define(`__PCI_HW_MODULE__', `')

define(`__BOARD_EARLY_START__', `
################################################################################################
## j6e-dma need resource_seed
################################################################################################
	display_msg "Resource seed mdma 0-3"
	resource_seed dma=dwc-mdma,0,3
	display_msg "Resource seed pdma 0-27"
	resource_seed dma=dwc-pdma,0,27
')

define(`__BOARD_FILES__', `
################################################################################################
## j6e-dma need resource_seed
################################################################################################
[uid=0 gid=0 perms=0755] /bin/resource_seed=resource_seed
')