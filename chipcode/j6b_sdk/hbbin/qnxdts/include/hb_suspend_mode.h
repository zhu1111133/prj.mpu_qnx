#ifndef HB_SUSPEND_MODE_H
#define HB_SUSPEND_MODE_H

/*
 * HB_SUSPEND_MODE_VERSION
 */
 #define SUSPEND_MODE_VER_MAJOR 1
 #define SUSPEND_MODE_VER_MINOR 0
 #define SUSPEND_MODE_VER_PATCH 0

#define SUSPEND_MODE_MAJOR_VERSION(ver) ((ver >> 24) & 0xff)
#define SUSPEND_MODE_MINOR_VERSION(ver) ((ver >> 16) & 0xff)
#define SUSPEND_MODE_PATCH_VERSION(ver) ((ver >> 0) & 0xff)

#define SUSPEND_MODE_VERSION_MATCH(_major, _minor) \
    ((_major == SUSPEND_MODE_VER_MAJOR) && (_minor >= SUSPEND_MODE_VER_MINOR))

#define MAKE_SUSPEND_MODE_VERSION(_major, _minor, _patch) \
        ((((_major)) << 24UL) | (((_minor)) << 16UL) | (_patch))

/**
 * @x0: function id
 * @x1:	command
 * @x2~@x7: parameters
 */
#define HB_SIP_SUSPEND_MODE_CONTROL 0x82000016

/**
 * @x2: os id
 *
 * return: a0: status, a1: suspend mode
 */
#define SUSPEND_MODE_GET        0

/**
 * @x2: os id
 * @x3: suspend mode
 * return: a0: status.
 */
#define SUSPEND_MODE_SET        1

/**
 * @x2: os id
 * @x3: info ptr
 * return: a0: status.
 */
#define SUSPEND_MODE_INFO_GET    2

/**
 * return: a0: version.
 */
#define SUSPEND_MODE_VERSION    0x10


#define SUSPEND_MODE_READY      (0xdead5a10)
#endif
