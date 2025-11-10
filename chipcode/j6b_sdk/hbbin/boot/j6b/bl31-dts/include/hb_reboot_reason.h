#ifndef HB_REBOOT_REASON_H
#define HB_REBOOT_REASON_H

/*
 * HB_REBOOT_REASON_VERSION
 */
 #define REBOOT_REASON_VER_MAJOR 1
 #define REBOOT_REASON_VER_MINOR 0
 #define REBOOT_REASON_VER_PATCH 0

#define REBOOT_REASON_MAJOR_VERSION(ver) ((ver >> 24) & 0xff)
#define REBOOT_REASON_MINOR_VERSION(ver) ((ver >> 16) & 0xff)
#define REBOOT_REASON_PATCH_VERSION(ver) ((ver >> 0) & 0xff)

#define REBOOT_REASON_VERSION_MATCH(_major, _minor) \
    ((_major == REBOOT_REASON_VER_MAJOR) && (_minor >= REBOOT_REASON_VER_MINOR))

#define MAKE_REBOOT_REASON_VERSION(_major, _minor, _patch) \
        ((((_major)) << 24UL) | (((_minor)) << 16UL) | (_patch))

/**
 * @x0: function id
 * @x1:	command
 * @x2~@x7: parameters
 */
#define HB_SIP_REBOOT_REASON_CONTROL 0x82000014

/**
 * @x2: os id
 *
 * return: a0: status, a1: reboot reason
 */
#define REBOOT_REASON_GET      0

/**
 * @x2: os id
 * @x3: reboot reason
 * return: a0: status.
 */
#define REBOOT_REASON_SET      1


/**
 * return: a0: version.
 */
#define REBOOT_REASON_VERSION  0x10

#define RESET_REASON_BASE          (0xdead0000)

#define REBOOT_REASON_NORMAL    (RESET_REASON_BASE + 0x1)
#define REBOOT_REASON_PANIC     (RESET_REASON_BASE + 0x2)

#endif
