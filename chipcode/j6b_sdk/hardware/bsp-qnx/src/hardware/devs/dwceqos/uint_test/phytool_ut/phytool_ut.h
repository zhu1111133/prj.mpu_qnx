#ifndef PHYTOOL_UT_H
#define PHYTOOL_UT_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <errno.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef char* caddr_t;

#define	EFAULT		14	/* Bad address */
#define	EINVAL		22	/* Invalid argument */
#define	EOPNOTSUPP	95	/* Operation not supported on transport endpoint */

#define DWCEQOS_CMD_TESTMODE1    1000
#define DWCEQOS_CMD_TESTMODE2    1001
#define DWCEQOS_CMD_TESTMODE3    1002
#define DWCEQOS_CMD_TESTMODE4    1003
#define DWCEQOS_CMD_TESTMODE5    1004
#define DWCEQOS_CMD_EXITTESTMODE    1005

#define DWCEQOS_CMD_TESTMODE1_1120    1120
#define DWCEQOS_CMD_TESTMODE6_1120    1125
#define DWCEQOS_CMD_TESTMODE7_1120    1126

#define DWCEQOS_CMD_LINKSTATUS    1006
#define DWCEQOS_CMD_SQI    1007
#define DWCEQOS_CMD_MASTER_SLAVE    1008
#define DWCEQOS_CMD_ACTIVATE_DEACTIVATE_PHY    1009
#define DWCEQOS_CMD_RESET    1010
#define DWCEQOS_CMD_CABLE_TEST    1011
#define DWCEQOS_CMD_CRC_ERROR_COUNT    1012
#define DWCEQOS_CMD_ACTIVATE_DEACTIVATE_PORT    1013
#define DWCEQOS_CMD_LINK_LOSSES_COUNT    1014
#define DWCEQOS_CMD_CODE_ERROR_COUNT    1015
#define DWCEQOS_CMD_SQI_WORST  1016
#define DWCEQOS_CMD_READ_TESTMODE  1017
#define DWCEQOS_CMD_READ_MASTER_SLAVE  1018
#define DWCEQOS_CMD_READ_POLARITY_DETECTION  1019
#define DWCEQOS_CMD_READ_IPACKETS  1100
#define DWCEQOS_CMD_READ_IDROPPACKETS  1101

#define DWCEQOS_CMD_DEFAULT  1200

typedef enum {
	IFCOUNTER_IPACKETS = 0,
	IFCOUNTER_IERRORS,
	IFCOUNTER_OPACKETS,
	IFCOUNTER_OERRORS,
	IFCOUNTER_COLLISIONS,
	IFCOUNTER_IBYTES,
	IFCOUNTER_OBYTES,
	IFCOUNTER_IMCASTS,
	IFCOUNTER_OMCASTS,
	IFCOUNTER_IQDROPS,
	IFCOUNTER_OQDROPS,
	IFCOUNTER_NOPROTO,
	IFCOUNTERS /* Array size. */
} ift_counter;

typedef struct ifnet * if_t;

typedef	uint64_t (*if_get_counter_t)(if_t, ift_counter);

// minimal struct
struct ifnet {
    char if_xname[16];
    if_get_counter_t if_get_counter; /* get counter values */
};

struct ifdrv {
    char ifd_name[16];
    int ifd_cmd;
    size_t		ifd_len;
	void		*ifd_data;
};

struct mii_phydesc {
	uint32_t mpd_oui;		/* the PHY's OUI */
	uint32_t mpd_model;		/* the PHY's model */
	const char *mpd_name;		/* the PHY's name */
};

int phytool_ioctl(struct ifnet *ifp, caddr_t data);

#ifdef __cplusplus
}
#endif

#endif