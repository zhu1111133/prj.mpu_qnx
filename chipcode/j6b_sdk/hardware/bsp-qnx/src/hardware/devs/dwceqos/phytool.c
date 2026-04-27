#ifdef UNIT_TEST
#include "unit_test/phytool_ut/phytool_ut.h"
#else
#include "phytool.h"
#include "nxp_tja11xx.h"
#endif

int phytool_ioctl(struct ifnet *ifp, caddr_t data)
{
	struct ifdrv *ifd = (struct ifdrv *)data;
	struct dwceqos_softc *sc;
	sc = if_getsoftc(ifp);

	if (!ifd)
		return EFAULT;

	if (strcmp(ifd->ifd_name, ifp->if_xname) != 0)
		return EINVAL;

	int ret = 0;
	
	uint64_t ipackets = 0;

	switch (ifd->ifd_cmd) {
		case DWCEQOS_CMD_TESTMODE1:
		case DWCEQOS_CMD_TESTMODE2:
		case DWCEQOS_CMD_TESTMODE4:
		case DWCEQOS_CMD_TESTMODE5:
			ret = tja11xx_enable_test_mode(sc, ifd->ifd_cmd - DWCEQOS_CMD_TESTMODE1 + 1);
			break;
		case DWCEQOS_CMD_TESTMODE6_1120:
		case DWCEQOS_CMD_TESTMODE7_1120:
			ret = tja11xx_enable_test_mode(sc, ifd->ifd_cmd - DWCEQOS_CMD_TESTMODE1_1120 + 1);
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
		case DWCEQOS_CMD_ACTIVATE_DEACTIVATE_PHY:
			ret = tja11xx_activate_deactivate_phy(sc, ifd);
			break;
		case DWCEQOS_CMD_RESET:
			ret = tja11xx_reset(sc);			
			break;
		case DWCEQOS_CMD_CABLE_TEST:		
			ret = tja11xx_get_cable_fault(sc, ifd);
			break;
		case DWCEQOS_CMD_CRC_ERROR_COUNT:
			ret = tja11xx_get_crc_error_count(sc, ifd);
			break;
		case DWCEQOS_CMD_ACTIVATE_DEACTIVATE_PORT:
			ret = tja11xx_activate_deactivate_port(sc, ifd);
			break;
		case DWCEQOS_CMD_LINK_LOSSES_COUNT:
			ret = tja11xx_get_link_losses_counter(sc, ifd);
			break;
		case DWCEQOS_CMD_CODE_ERROR_COUNT:
			ret = tja11xx_get_code_error_count(sc, ifd);
			break;
		case DWCEQOS_CMD_SQI_WORST:
			ret = tja11xx_get_sqi_worst(sc, ifd);
			break;
		case DWCEQOS_CMD_READ_TESTMODE:
			ret = tja11xx_read_test_mode(sc, ifd);
			break;
		case DWCEQOS_CMD_READ_MASTER_SLAVE:
			ret = tja11xx_read_master_slave(sc, ifd);
			break;
		case DWCEQOS_CMD_READ_POLARITY_DETECTION:
			ret = tja11xx_read_polarity_detection(sc, ifd);
			break;
		case DWCEQOS_CMD_READ_IPACKETS:
			ipackets = ifp->if_get_counter(ifp, IFCOUNTER_IPACKETS);
			ret = copyout(&ipackets, ifd->ifd_data, sizeof(ipackets));
			break;
		case DWCEQOS_CMD_READ_IDROPPACKETS:
			ipackets = ifp->if_get_counter(ifp, IFCOUNTER_IQDROPS);
			ret = copyout(&ipackets, ifd->ifd_data, sizeof(ipackets));
			break;
		default:
			ret = EOPNOTSUPP;
			break;
	}

	return ret;
}
