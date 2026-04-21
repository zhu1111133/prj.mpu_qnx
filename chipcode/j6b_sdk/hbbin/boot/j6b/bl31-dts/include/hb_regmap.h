#ifndef HB_REGMAP_H
#define HB_REGMAP_H

/*
 * HB_REGMAP VERSION
 */
#define REGMAP_VER_MAJOR (1U)
#define REGMAP_VER_MINOR (0U)
#define REGMAP_VER_PATCH (0U)

#define REGMAP_MAJOR_VERSION(ver) (((ver) >> (24)) & (0xffU))
#define REGMAP_MINOR_VERSION(ver) (((ver) >> (16)) & (0xffU))
#define REGMAP_PATCH_VERSION(ver) (((ver) >> (0)) & (0xffU))

#define REGMAP_VERSION_MATCH(_major, _minor) \
        (((_major) == REGMAP_VER_MAJOR) && ((_minor) >= REGMAP_VER_MINOR))

#define MAKE_REGMAP_VERSION(_major, _minor, _patch) \
        ((((_major)) << (24)) | (((_minor)) << (16)) | (_patch))

/**
 * @x0: function id
 * @x1:	command
 * @x2~@x7: parameters
 */
#define HB_SIP_REGMAP_CONTROL (0x82000009U)

/**
 * @x2: address
 *
 * If some bit marked protected, always read as 0.
 *
 * return: a0: status, a1: read value
 */
#define REGMAP_READ			(0U)

/**
 * @x2: address
 * @x3: value to write
 * return: a0: status.
 */
#define REGMAP_WRITE		        (1U)

/**
 * @x2: address
 * @x3: val
 * @x4: mask
 * return: a0: status.
 */
#define REGMAP_UPDATE                   (2U)

/**
 * return: a0: version.
 */
#define REGMAP_VERSION                  (0x10U)

/**
 * Dump regmap status
 *
 * return: a0: status.
 */
#define REGMAP_DUMP                     (0xdeedf00dU)

/**
 * Bit representing write permission
 */
#define REGMAP_PERM_WRITE  BIT_32(0U)

/**
 * Bit representing read permission
 */
#define REGMAP_PERM_READ   BIT_32(1U)

#endif
