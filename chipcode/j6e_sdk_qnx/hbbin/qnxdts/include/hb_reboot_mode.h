#ifndef HB_REBOOT_MODE_H
#define HB_REBOOT_MODE_H

/*
 * HB_REBOOT_MODE_VERSION
 */
 #define REBOOT_MODE_VER_MAJOR 1
 #define REBOOT_MODE_VER_MINOR 0
 #define REBOOT_MODE_VER_PATCH 0

#define REBOOT_MODE_MAJOR_VERSION(ver) ((ver >> 24) & 0xff)
#define REBOOT_MODE_MINOR_VERSION(ver) ((ver >> 16) & 0xff)
#define REBOOT_MODE_PATCH_VERSION(ver) ((ver >> 0) & 0xff)

#define REBOOT_MODE_VERSION_MATCH(_major, _minor) \
    ((_major == REBOOT_MODE_VER_MAJOR) && (_minor >= REBOOT_MODE_VER_MINOR))

#define MAKE_REBOOT_MODE_VERSION(_major, _minor, _patch) \
        ((((_major)) << 24UL) | (((_minor)) << 16UL) | (_patch))

/**
 * @x0: function id
 * @x1:	command
 * @x2~@x7: parameters
 */
#define HB_SIP_REBOOT_MODE_CONTROL 0x82000015

/**
 * @x2: os id
 *
 * return: a0: status, a1: reboot mode
 */
#define REBOOT_MODE_GET        0

/**
 * @x2: os id
 * @x3: reboot mode
 * return: a0: status.
 */
#define REBOOT_MODE_SET        1


/**
 * return: a0: version.
 */
#define REBOOT_MODE_VERSION    0x10

/* high 24 bits is tag, low 8 bits is type */
#define REBOOT_FLAG             0x5242C300
/* normal boot */
#define BOOT_NORMAL             (REBOOT_FLAG + 0)
/* enter loader rockusb mode */
/* #define BOOT_LOADER             (REBOOT_FLAG + 1) */
/* enter recovery */
#define BOOT_RECOVERY           (REBOOT_FLAG + 3)
/* enter fastboot mode */
#define BOOT_FASTBOOT           (REBOOT_FLAG + 9)
/* enter charging mode */
/* #define BOOT_CHARGING           (REBOOT_FLAG + 11) */
/* enter usb mass storage mode */
/* #define BOOT_UMS                (REBOOT_FLAG + 12) */
/* tftp boot */
/* #define BOOT_TFTP               (REBOOT_FLAG + 0x19) */
/* whole system reboot */
#define BOOT_WHOLE              (REBOOT_FLAG + 0x20)
/* VM/Acore shutdown */
#define BOOT_OS_SHUTDOWN        (REBOOT_FLAG + 0x21)
/* whole system shutdown */
#define BOOT_WHOLE_SHUTDOWN     (REBOOT_FLAG + 0x22)
/* main os reboot */
#define BOOT_OS_REBOOT        (REBOOT_FLAG + 0x23)
/* flash boot mode */
#define BOOT_WHOLE_FLASH         (REBOOT_FLAG + 0xf0)
/* usb download mode */
#define BOOT_WHOLE_UART         (REBOOT_FLAG + 0xf1)
/* emmc boot mode */
#define BOOT_WHOLE_USB          (REBOOT_FLAG + 0xf2)
/* flash boot mode */
#define BOOT_WHOLE_SFLASH        (REBOOT_FLAG + 0xf5)
/* usb download mode */
#define BOOT_WHOLE_SUART         (REBOOT_FLAG + 0xf6)
/* emmc boot mode */
#define BOOT_WHOLE_SUSB          (REBOOT_FLAG + 0xf7)

#endif
