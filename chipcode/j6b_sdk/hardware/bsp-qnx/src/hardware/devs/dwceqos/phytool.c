#include "phytool.h"
#include "nxp_tja11xx.h"

int phytool_ioctl(struct ifnet *ifp, caddr_t data)
{
#ifdef DV_TEST
	struct ifdrv *ifd = (struct ifdrv *)data;
	struct dwceqos_softc *sc;
	sc = if_getsoftc(ifp);

	if (!ifd)
		return EFAULT;

	if (strcmp(ifd->ifd_name, ifp->if_xname) != 0)
		return EINVAL;

	int ret;

	switch (ifd->ifd_cmd) {
		case DWCEQOS_CMD_TESTMODE1:
		case DWCEQOS_CMD_TESTMODE2:
		case DWCEQOS_CMD_TESTMODE4:
		case DWCEQOS_CMD_TESTMODE5:
			ret = tja11xx_enable_test_mode(sc, ifd->ifd_cmd - DWCEQOS_CMD_TESTMODE1 + 1);
			break;
		case DWCEQOS_CMD_EXITTESTMODE:
			ret = tja11xx_disable_test_mode(sc);
			break;
		case DWCEQOS_CMD_LINKSTATUS:
			ret = tja11xx_get_link_status(sc, ifd);
			break;
		case DWCEQOS_CMD_SQI:
			ret = tja11xx_get_sqi(sc, ifd);
			break;
		case DWCEQOS_CMD_MASTER_SLAVE:
			ret = tja11xx_set_master_slave(sc, ifd);
			break;
		default:
			ret = EOPNOTSUPP;
			break;
	}

	return ret;
#else
	printf("Enter phytool ioctl\n");
	return 0;
#endif
}
