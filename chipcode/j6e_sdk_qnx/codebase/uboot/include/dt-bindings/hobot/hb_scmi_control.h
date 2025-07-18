#ifndef HB_SCMI_CONTROL_H
#define HB_SCMI_CONTROL_H

/*
 * HB_SCMI_CONTROL_VERSION
 */
 #define SCMI_CONTROL_VER_MAJOR 1
 #define SCMI_CONTROL_VER_MINOR 1
 #define SCMI_CONTROL_VER_PATCH 0

#define SCMI_CONTROL_MAJOR_VERSION(ver) ((ver >> 24) & 0xff)
#define SCMI_CONTROL_MINOR_VERSION(ver) ((ver >> 16) & 0xff)
#define SCMI_CONTROL_PATCH_VERSION(ver) ((ver >> 0) & 0xff)

#define SCMI_CONTROL_VERSION_MATCH(_major, _minor) \
	    ((_major == SCMI_CONTROL_VER_MAJOR) && (_minor >= SCMI_CONTROL_VER_MINOR))

#define MAKE_SCMI_CONTROL_VERSION(_major, _minor, _patch) \
	    ((((_major)) << 24UL) | (((_minor)) << 16UL) | (_patch))

/**
 * @x0: function id
 * @x1:	command
 * @x2~@x7: parameters
 */
#define HB_SIP_SCMI_CONTROL_CONTROL 0x82000050

/**
 * @x2: variable name
 *
 * return: a0: status, a1: variable value
 */
#define SCMI_CONTROL_GET      0

/**
 * @x2: variable name
 * @x3: variable value
 * return: a0: status.
 */
#define SCMI_CONTROL_SET      1


/**
 * return: a0: version.
 */
#define SCMI_CONTROL_VERSION  0x10

#endif
