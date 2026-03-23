#ifndef HB_PWR_RECOVERY_H
#define HB_PWR_RECOVERY_H

/*
 * HB_PWR_RECOVERY_VERSION
 */
 #define PWR_RECOVERY_VER_MAJOR 1
 #define PWR_RECOVERY_VER_MINOR 0
 #define PWR_RECOVERY_VER_PATCH 0

#define PWR_RECOVERY_MAJOR_VERSION(ver) ((ver >> 24) & 0xff)
#define PWR_RECOVERY_MINOR_VERSION(ver) ((ver >> 16) & 0xff)
#define PWR_RECOVERY_PATCH_VERSION(ver) ((ver >> 0) & 0xff)

#define PWR_RECOVERY_VERSION_MATCH(_major, _minor) \
    ((_major == PWR_RECOVERY_VER_MAJOR) && (_minor >= PWR_RECOVERY_VER_MINOR))

#define MAKE_PWR_RECOVERY_VERSION(_major, _minor, _patch) \
        ((((_major)) << 24UL) | (((_minor)) << 16UL) | (_patch))

/**
 * @x0: function id
 * @x1:	command
 * @x2~@x7: parameters
 */
#define HB_SIP_PWR_RECOVERY_CONTROL 0x82000019

/**
 * @x2: power domain id
 *
 * return: a0: status
 */
#define PWR_RECOVERY_SAVE      0

/**
 * @x2: power domain id
 *
 * return: a0: status.
 */
#define PWR_RECOVERY_RECOVERY   1


/**
 * return: a0: version.
 */
#define PWR_RECOVERY_VERSION    0x10


#endif
