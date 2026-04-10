#include "nxp_tja11xx.h"

uint64_t tx_delay = DEFAULT_ID_PS;
uint64_t rx_delay = DEFAULT_ID_PS;

static device_method_t tja11xxphy_methods[] = {
	/* device interface */
	DEVMETHOD(device_probe,		tja11xxphy_probe),
	DEVMETHOD(device_attach,	tja11xxphy_attach),
	DEVMETHOD(device_detach,	mii_phy_detach),
	DEVMETHOD(device_shutdown,	bus_generic_shutdown),
	DEVMETHOD_END
};

static driver_t tja11xxphy_driver = {
	"tja11xxphy",
	tja11xxphy_methods,
	sizeof(struct mii_softc)
};

DRIVER_MODULE(tja11xxphy, miibus, tja11xxphy_driver, 0, 0);

static const struct mii_phy_funcs tja11xxphy_funcs = {
	tja11xxphy_service,
	tja11xxphy_status,
	tja11xxphy_c45_soft_reset
};

static const struct mii_phydesc tja11xxphy[] = {
	MII_PHY_DESC(xxNXP, 1103),
	MII_PHY_DESC(xxNXP, 1120),
	MII_PHY_END
};

int tja11xxphy_probe(device_t dev)
{
	return mii_phy_dev_probe(dev, tja11xxphy, BUS_PROBE_DEFAULT);
}

static void phy_100ms_callout(void *arg)
{
    // uint16_t module_id = 0;
    // uint16_t event_id = 0;
	// uint8_t event_status = 0;
	// int32_t ret = 0;

    struct mii_softc *phy = arg;

	// static int count = 0;
	// count++;
	// if(count == 10)
	// {
	// 	phy_clear_bits_mmd(phy, CL45_MMD_VEND1, ALWAYS_ACCESSIBLE, BIT(4));
	// 	phy_set_bits_mmd(phy, CL45_MMD_VEND1, ALWAYS_ACCESSIBLE, BIT(3));
	// 	// Read core voltage
	// 	int value = PHY_READEXT(phy, CL45_MMD_VEND1, ALWAYS_ACCESSIBLE);

	// 	printf("set error ALWAYS ACCESSIBLE value is 0x%X\n", value);	
	// }

    // Read core voltage
	int value = PHY_READEXT(phy, CL45_MMD_VEND1, ALWAYS_ACCESSIBLE);

	// printf("ALWAYS ACCESSIBLE value is 0x%X\n", value);	

	if(phy->mii_mpd_model == MII_MODEL_xxNXP_1103)
	{
		if(((value & 0x20) != 0) || ((value & 0x10) == 0) || ((value & 0x08) != 0) || ((value & 0x04) == 0))
		{
			printf("Core voltage error with value = 0x%X\n", value);

			value = PHY_READEXT(phy, CL45_MMD_VEND1, CORE_SUPPLY_STATUS);

			printf("CORE SUPPLY STATUS value is 0x%X\n", value);

			dwceqos_gpio_rest_by_index(0);

			tja11xxphy_c45_soft_reset(phy);

    		tja11xxphy_c45_config_init(phy);

			// ret = hb_diag_send_event(module_id, event_id, event_status);
		}
	}
	else
	{
		int fusaStatus = PHY_READEXT(phy, CL45_MMD_VEND1, FUSA_STATUS);
		if(((value & 0x10) != 0) || ((value & 0x08) != 0) || ((value & 0x04) == 0) || (((fusaStatus >> 13) & 0x3) == 0x1))
		{
			printf("Core voltage error with value = 0x%X\n", value);

			value = PHY_READEXT(phy, CL45_MMD_VEND1, CORE_SUPPLY_STATUS);

			printf("CORE SUPPLY STATUS value is 0x%X\n", value);

			dwceqos_gpio_rest_by_index(0);

			tja11xxphy_c45_soft_reset(phy);

    		tja11xxphy_c45_config_init(phy);

			// ret = hb_diag_send_event(module_id, event_id, event_status);
		}
	}

    // recall 100ms task
    callout_reset(&phy->phy_co, 10000 / 100, phy_100ms_callout, phy);
}

int tja11xxphy_attach(device_t dev)
{
	struct mii_softc *sc;

	sc = device_get_softc(dev);

	mii_phy_dev_attach(dev, MIIF_NOMANPAUSE, &tja11xxphy_funcs, 0);

	tja11xxphy_c45_soft_reset(sc);

    tja11xxphy_c45_config_init(sc);

	device_printf(dev, "tja11xxphy init successfully\n");

#define ADD(m)          ifmedia_add(&sc->mii_pdata->mii_media, (m), 0, NULL)
	if(sc->mii_mpd_model == MII_MODEL_xxNXP_1120){
		ADD(IFM_MAKEWORD(IFM_ETHER, IFM_1000_T, IFM_FDX, sc->mii_inst));
		dwceqos_set_tx_clk(0, 125000000);
		device_printf(dev, "1000baseT1-FDX\n");
	}else{
		ADD(IFM_MAKEWORD(IFM_ETHER, IFM_100_TX, IFM_FDX, sc->mii_inst));
		dwceqos_set_tx_clk(0, 25000000);
		device_printf(dev, "100baseT1-FDX\n");
	}
#undef ADD
	MIIBUS_MEDIAINIT(sc->mii_dev);

	callout_init(&sc->phy_co, 1);

	callout_reset(&sc->phy_co, 10000 / 100, phy_100ms_callout, sc);

	return (0);
}

int tja11xxphy_service(struct mii_softc *sc, struct mii_data *mii, int cmd)
{

	switch (cmd) {
	case MII_POLLSTAT:
			//device_printf(sc->mii_dev, "MII_POLLSTAT\n");
			break;

	case MII_MEDIACHG:
			//device_printf(sc->mii_dev, "MII_MEDIACHG\n");
			mii_phy_setmedia(sc);
			break;

	case MII_TICK:
			if (mii_phy_tick(sc) == EJUSTRETURN)
					return (0);
			break;
	}

	/* Update the media status. */
	PHY_STATUS(sc);

	/* Callback if something changed. */
	mii_phy_update(sc, cmd);

	return (0);
}

void tja11xxphy_status(struct mii_softc *phy)
{
	struct mii_data *mii = phy->mii_pdata;
	//struct ifmedia_entry *ife = mii->mii_media.ifm_cur;

	//genphy_c45_read_link
	int val = PHY_READEXT(phy, CL45_MMD_PMAPMD, CL45_STAT1);

	if ((val < 0) || (!(val & CL45_AN_STAT1_LSTATUS))){
		mii->mii_media_active = IFM_NONE;
		mii->mii_media_status = 0;
		return;
	}

	mii->mii_media_status = IFM_AVALID;
	mii->mii_media_active = IFM_ETHER;

	//genphy_c45_read_pma
	val = PHY_READEXT(phy, CL45_MMD_PMAPMD, CL45_CTRL1);

	if (val < 0){
		mii->mii_media_active = IFM_NONE;
		mii->mii_media_status = 0;
		return;
	}

	switch (val & CL45_PMA_CTRL1_SPEEDSELEXT) {
		case CL45_PMA_CTRL1_100:
			mii->mii_media_active |= IFM_100_TX;
			mii->mii_media_status |= IFM_ACTIVE;
			break;
		case CL45_PMA_CTRL1_1000:
			mii->mii_media_active |= IFM_1000_T;
			mii->mii_media_status |= IFM_ACTIVE;
			break;
		default://never to this case
			mii->mii_media_active = IFM_NONE;
			mii->mii_media_status = 0;
			break;
	}

	mii->mii_media_active |= IFM_FDX;

}

/*
	mdio operation
*/

int phy_read_mmd_poll_timeout(struct mii_softc *phy, int devad, int regnum, int cond,
                              uint32_t timeout_us, uint32_t delay_us)
{
    struct timeval start, now;
    int val;
    gettimeofday(&start, NULL);

    while (1) {
        val = PHY_READEXT(phy, devad, regnum);
        if (val < 0) {
            return val;
        }

        if ((cond & val) == 0) {
            return 0;  
        }

        gettimeofday(&now, NULL);
        long elapsed_us = (now.tv_sec - start.tv_sec) * 1000000L +
                          (now.tv_usec - start.tv_usec);
        if (elapsed_us > timeout_us) {
            return -1;
        }

        DELAY(delay_us);
    }
}

int phy_set_bits_mmd(struct mii_softc *phy, int devad, uint32_t regnum, uint16_t set)
{
	int new, ret;

	ret = PHY_READEXT(phy, devad, regnum);
	if (ret < 0)
		return ret;

	new = (ret & ~0) | set;
	if (new == ret)
		return 0;

	ret = PHY_WRITEEXT(phy, devad, regnum, new);

	return ret < 0 ? ret : 1;
}

int phy_clear_bits_mmd(struct mii_softc *phy, int devad,
				     uint32_t regnum, uint16_t val)
{
	int value, ret;

	value = PHY_READEXT(phy, devad, regnum);
	if (value < 0)
		return value;

	value &= ~val;

	ret = PHY_WRITEEXT(phy, devad, regnum, value);
	if (ret < 0)
		return ret;

	return 0;
}

/*
	config_init
*/

int tja11xxphy_c45_config_init(struct mii_softc *phy)
{
	int ret;

	tja11xxphy_c45_config_enable(phy);

	/* Bug workaround for SJA1110 rev B: enable write access
	 * to MDIO_MMD_PMAPMD
	 */
	PHY_WRITEEXT(phy, CL45_MMD_VEND1, 0x01F8, 1);
	PHY_WRITEEXT(phy, CL45_MMD_VEND1, 0x01F9, 2);

	phy_set_bits_mmd(phy, CL45_MMD_VEND1, VEND1_PHY_CONFIG,
			 PHY_CONFIG_AUTO);

	ret = tja11xxphy_c45_set_phy_mode(phy);

	tja11xxphy_c45_counters_enable(phy);

	if (ret)
		return ret;

	return tja11xxphy_c45_start_op(phy);
}

void tja11xxphy_c45_config_enable(struct mii_softc *phy)
{
	PHY_WRITEEXT(phy, CL45_MMD_VEND1, VEND1_DEVICE_CONTROL,
		      DEVICE_CONTROL_CONFIG_GLOBAL_EN |
		      DEVICE_CONTROL_CONFIG_ALL_EN);
	DELAY(450);

	PHY_WRITEEXT(phy, CL45_MMD_VEND1, VEND1_PORT_CONTROL,
		      PORT_CONTROL_EN);
	PHY_WRITEEXT(phy, CL45_MMD_VEND1, VEND1_PHY_CONTROL,
		      PHY_CONFIG_EN);
	PHY_WRITEEXT(phy, CL45_MMD_VEND1, VEND1_PORT_INFRA_CONTROL,
		      PORT_INFRA_CONTROL_EN);
}

int tja11xxphy_c45_set_phy_mode(struct mii_softc *phy)
{
	struct dwceqos_softc *sc = device_get_softc(device_get_parent(phy->mii_dev));
	int ret;

	ret = PHY_READEXT(phy, CL45_MMD_VEND1, VEND1_ABILITIES); 
	device_printf(phy->mii_dev, "Clause 45 managed PHY abilities 0x%x\n", ret);

	switch (sc->phy_mode) {
	case MII_CONTYPE_RGMII:
		if (!(ret & RGMII_ABILITY)) {
			device_printf(phy->mii_dev, "rgmii mode not supported\n");
			return -EINVAL;
		}
		PHY_WRITEEXT(phy, CL45_MMD_VEND1, VEND1_MII_BASIC_CONFIG, 
			      MII_BASIC_CONFIG_RGMII);
		tja11xxphy_c45_disable_delays(phy); 
		break;
	case MII_CONTYPE_RGMII_ID:
	case MII_CONTYPE_RGMII_TXID:
	case MII_CONTYPE_RGMII_RXID:
		if (!(ret & RGMII_ID_ABILITY)) {
			device_printf(phy->mii_dev, "rgmii-id, rgmii-txid, rgmii-rxid modes are not supported\n");
			return -EINVAL;
		}
		PHY_WRITEEXT(phy, CL45_MMD_VEND1, VEND1_MII_BASIC_CONFIG,
			      MII_BASIC_CONFIG_RGMII);
		ret = tja11xxphy_c45_get_delays(phy);
		if (ret)
			return ret;

		tja11xxphy_c45_set_delays(phy);
		break;
	case MII_CONTYPE_MII:
		if (!(ret & MII_ABILITY)) {
			device_printf(phy->mii_dev, "mii mode not supported\n");
			return -EINVAL;
		}
		PHY_WRITEEXT(phy, CL45_MMD_VEND1, VEND1_MII_BASIC_CONFIG,
			      MII_BASIC_CONFIG_MII);
		break;
	case MII_CONTYPE_REVMII:
		if (!(ret & REVMII_ABILITY)) {
			device_printf(phy->mii_dev, "rev-mii mode not supported\n");
			return -EINVAL;
		}
		PHY_WRITEEXT(phy, CL45_MMD_VEND1, VEND1_MII_BASIC_CONFIG,
			      MII_BASIC_CONFIG_MII | MII_BASIC_CONFIG_REV);
		break;
	case MII_CONTYPE_RMII:
		if (!(ret & RMII_ABILITY)) {
			device_printf(phy->mii_dev, "rmii mode not supported\n");
			return -EINVAL;
		}

		PHY_WRITEEXT(phy, CL45_MMD_VEND1, VEND1_MII_BASIC_CONFIG,
			      MII_BASIC_CONFIG_RMII);
		break;
	case MII_CONTYPE_SGMII:
		if (!(ret & SGMII_ABILITY)) {
			device_printf(phy->mii_dev, "sgmii mode not supported\n");
			return -EINVAL;
		}
		PHY_WRITEEXT(phy, CL45_MMD_VEND1, VEND1_MII_BASIC_CONFIG,
			      MII_BASIC_CONFIG_SGMII);
		break;
	default:
		return -EINVAL;
	}

	return 0;
}

void tja11xxphy_c45_counters_enable(struct mii_softc *phy)
{

	phy_set_bits_mmd(phy, CL45_MMD_VEND1, VEND1_LINK_DROP_COUNTER,
			 COUNTER_EN);

	if(phy->mii_mpd_model == MII_MODEL_xxNXP_1120){
		phy_set_bits_mmd(phy, CL45_MMD_VEND1, VEND1_SYMBOL_ERROR_CNT_XTD,
			 EXTENDED_CNT_EN);
		phy_set_bits_mmd(phy, CL45_MMD_VEND1, VEND1_MONITOR_STATUS,
			 MONITOR_RESET);
		phy_set_bits_mmd(phy, CL45_MMD_VEND1, VEND1_MONITOR_CONFIG,
			 ALL_FRAMES_CNT_EN | LOST_FRAMES_CNT_EN);
	}else{
		phy_set_bits_mmd(phy, CL45_MMD_VEND1, VEND1_RX_PREAMBLE_COUNT,
			 COUNTER_EN);
		phy_set_bits_mmd(phy, CL45_MMD_VEND1, VEND1_TX_PREAMBLE_COUNT,
			 COUNTER_EN);
		phy_set_bits_mmd(phy, CL45_MMD_VEND1, VEND1_RX_IPG_LENGTH,
			 COUNTER_EN);
		phy_set_bits_mmd(phy, CL45_MMD_VEND1, VEND1_TX_IPG_LENGTH,
			 COUNTER_EN);
	}

}

int tja11xxphy_c45_start_op(struct mii_softc *phy)
{
    return phy_set_bits_mmd(phy, CL45_MMD_VEND1, VEND1_PHY_CONTROL, PHY_START_OP); 
}

/*
	time delay
*/

int tja11xxphy_c45_check_delay(struct mii_softc *phy, uint32_t delay)
{
	if (delay < MIN_ID_PS) {
		device_printf(phy->mii_dev, "delay value smaller than %u\n", MIN_ID_PS);
		return -EINVAL;
	}

	if (delay > MAX_ID_PS) {
		device_printf(phy->mii_dev, "delay value higher than %u\n", MAX_ID_PS);
		return -EINVAL;
	}

	return 0;
}

uint64_t tja11xxphy_c45_get_phase_shift(uint64_t phase_offset_raw)
{
	phase_offset_raw *= 10;
	phase_offset_raw -= 738;
	return div_u64(phase_offset_raw, 9);
}

void tja11xxphy_c45_disable_delays(struct mii_softc *phy)
{
	phy_clear_bits_mmd(phy, CL45_MMD_VEND1, VEND1_TXID, ID_ENABLE);
	phy_clear_bits_mmd(phy, CL45_MMD_VEND1, VEND1_RXID, ID_ENABLE);
}

void tja11xxphy_c45_set_delays(struct mii_softc *phy)
{
	struct dwceqos_softc *sc = device_get_softc(device_get_parent(phy->mii_dev));

	uint64_t degree;

	if (sc->phy_mode == MII_CONTYPE_RGMII_ID ||
	    sc->phy_mode == MII_CONTYPE_RGMII_TXID) {
		degree = div_u64(tx_delay, PS_PER_DEGREE);
		PHY_WRITEEXT(phy, CL45_MMD_VEND1, VEND1_TXID,
			      ID_ENABLE | tja11xxphy_c45_get_phase_shift(degree));
	} else {
		phy_clear_bits_mmd(phy, CL45_MMD_VEND1, VEND1_TXID,
				   ID_ENABLE);
	}

	if (sc->phy_mode == MII_CONTYPE_RGMII_ID ||
	    sc->phy_mode == MII_CONTYPE_RGMII_RXID) {
		degree = div_u64(rx_delay, PS_PER_DEGREE);
		PHY_WRITEEXT(phy, CL45_MMD_VEND1, VEND1_RXID,
			      ID_ENABLE | tja11xxphy_c45_get_phase_shift(degree));
	} else {
		phy_clear_bits_mmd(phy, CL45_MMD_VEND1, VEND1_RXID,
				   ID_ENABLE);
	}
}

int tja11xxphy_c45_get_delays(struct mii_softc *phy)
{
	struct dwceqos_softc *sc = device_get_softc(device_get_parent(phy->mii_dev));
	int ret;
	phandle_t node;
	pcell_t xref;

	node = ofw_bus_get_node(device_get_parent(phy->mii_dev));


	if (sc->phy_mode == MII_CONTYPE_RGMII_ID ||
	    sc->phy_mode == MII_CONTYPE_RGMII_TXID) {
		ret = OF_getencprop(node, "tx-internal-delay-ps", &xref, sizeof(uint32_t));
		if (ret <= 0)
			tx_delay = DEFAULT_ID_PS;
		else
			tx_delay = xref;

		//device_printf(phy->mii_dev,"tx_delay is %ld\n",tx_delay);

		ret = tja11xxphy_c45_check_delay(phy, tx_delay);
		if (ret<0) {
			device_printf(phy->mii_dev,
				   "tx-internal-delay-ps invalid value\n");
			return ret;
		}
	}

	if (sc->phy_mode == MII_CONTYPE_RGMII_ID ||
	    sc->phy_mode == MII_CONTYPE_RGMII_RXID) {
		ret = OF_getencprop(node, "rx-internal-delay-ps", &xref, sizeof(uint32_t));
		if (ret <= 0)
			rx_delay = DEFAULT_ID_PS;
		else
			rx_delay = xref;
		
		//device_printf(phy->mii_dev,"rx_delay is %ld\n",rx_delay);

		ret = tja11xxphy_c45_check_delay(phy, rx_delay);
		if (ret<0) {
			device_printf(phy->mii_dev,
				   "rx-internal-delay-ps invalid value\n");
			return ret;
		}
	}

	return 0;
}

/*
	reset
*/

void tja11xxphy_c45_soft_reset(struct mii_softc *phy)
{

 	PHY_WRITEEXT(phy, CL45_MMD_VEND1, VEND1_DEVICE_CONTROL,
			    DEVICE_CONTROL_RESET); 

	DELAY(2050);

	phy_read_mmd_poll_timeout(phy, CL45_MMD_VEND1, 
					 VEND1_DEVICE_CONTROL,  DEVICE_CONTROL_RESET, 20000,
					 240000); 
}

/*
	config aneg
*/

// int tja11xxphy_c45_config_aneg(struct mii_softc *phy)
// {
// 	int ctrl1, ctrl2, ret;
// 	struct mii_data *mii = phy->mii_pdata;

// 	ctrl1 = PHY_READEXT(phy, CL45_MMD_PMAPMD, CL45_CTRL1);
// 	if (ctrl1 < 0)
// 		return ctrl1;

// 	ctrl2 = PHY_READEXT(phy, CL45_MMD_PMAPMD, CL45_CTRL2);
// 	if (ctrl2 < 0)
// 		return ctrl2;

// 	ctrl1 &= ~(CL45_PMA_CTRL1_SPEEDSELEXT | 0x003c);
// 	/*
// 	 * PMA/PMD type selection is 1.7.5:0 not 1.7.3:0.  See 45.2.1.6.1
// 	 * in 802.3-2012 and 802.3-2015.
// 	 */
// 	ctrl2 &= ~(CL45_PMA_CTRL2_TYPE | 0x30);

// 	if((mii->mii_media_active & IFM_100_T1) == IFM_100_T1){
// 		ctrl1 |= 0x2000;
// 		ctrl2 |= 0x000e;
// 	}else if((mii->mii_media_active & IFM_1000_T1) == IFM_1000_T1){
// 		ctrl1 |= 0x0040;
// 		/* Assume 1000base-T */
// 		ctrl2 |= 0x000c;
// 	}

// 	ret = PHY_WRITEEXT(phy, CL45_MMD_PMAPMD, CL45_CTRL1, ctrl1);
// 	if (ret < 0)
// 		return ret;

// 	ret = PHY_WRITEEXT(phy, CL45_MMD_PMAPMD, CL45_CTRL2, ctrl2);
// 	if (ret < 0)
// 		return ret;

// 	return ret;
// }

int tja11xx_enable_test_mode(struct dwceqos_softc *sc, unsigned long cmd){

	printf("enter phy testmode%lu\n", cmd);

	// get first phy
	struct mii_softc *phy = LIST_FIRST(&sc->mii_softc->mii_phys);

	if (!phy) {
		return ENODEV;
	}

	int val = 0;

	if(phy->mii_mpd_model == MII_MODEL_xxNXP_1103)
	{
		if(cmd <= 5)
		{
			val = PHY_READEXT(phy, CL45_MMD_PMAPMD, PMA_TEST_CONTROL_REG);

			val &= ~(0x7 << 13); 

			val |= (cmd << 13);

			phy_set_bits_mmd(phy, CL45_MMD_VEND1, VEND1_PHY_CONFIG, 1<<1);//0x8108, enable test mode

			PHY_WRITEEXT(phy, CL45_MMD_PMAPMD, PMA_TEST_CONTROL_REG, val);
		}
		else
		{
			return EOPNOTSUPP;
		}
	}
	else
	{
		val = PHY_READEXT(phy, CL45_MMD_PMAPMD, PMA_TEST_CONTROL_REG_1120);

		val &= ~(0x7 << 13); 

		val |= (cmd << 13);

		phy_set_bits_mmd(phy, CL45_MMD_VEND1, VEND1_PHY_CONFIG, 1<<1);//0x8108, enable test mode

		PHY_WRITEEXT(phy, CL45_MMD_PMAPMD, PMA_TEST_CONTROL_REG_1120, val);
	}

	return 0;
}

int tja11xx_disable_test_mode(struct dwceqos_softc *sc){

	printf("exit phy testmode\n");

	// get first phy
	struct mii_softc *phy = LIST_FIRST(&sc->mii_softc->mii_phys);
	
	if (!phy) {
		return ENODEV;
	}

	phy_clear_bits_mmd(phy, CL45_MMD_VEND1, VEND1_PHY_CONFIG, 1<<1);//0x8108, diable test mode

	int val = 0;

	if(phy->mii_mpd_model == MII_MODEL_xxNXP_1103)
	{
		val = PHY_READEXT(phy, CL45_MMD_PMAPMD, PMA_TEST_CONTROL_REG);

		val &= ~(0x7 << 13); 

		PHY_WRITEEXT(phy, CL45_MMD_PMAPMD, PMA_TEST_CONTROL_REG, val);
	}
	else
	{
		val = PHY_READEXT(phy, CL45_MMD_PMAPMD, PMA_TEST_CONTROL_REG_1120);

		val &= ~(0x7 << 13); 

		PHY_WRITEEXT(phy, CL45_MMD_PMAPMD, PMA_TEST_CONTROL_REG_1120, val);
	}

	return 0;
}

int tja11xx_read_test_mode(struct dwceqos_softc *sc, struct ifdrv *ifd){

	printf("read phy testmode\n");

	// get first phy
	struct mii_softc *phy = LIST_FIRST(&sc->mii_softc->mii_phys);

	if (!phy) {
		return ENODEV;
	}

	if(ifd->ifd_len != sizeof(char)){
		return ENOBUFS;
	}

	int val = 0;

	if(phy->mii_mpd_model == MII_MODEL_xxNXP_1103)
	{
		val = PHY_READEXT(phy, CL45_MMD_PMAPMD, PMA_TEST_CONTROL_REG);
	}	
	else
	{
		val = PHY_READEXT(phy, CL45_MMD_PMAPMD, PMA_TEST_CONTROL_REG_1120);
	}

	printf("test mode status value is 0x%X\n", val);

	char retval = (val & (0x7<<13)) >> 13;

	if (copyout(&retval, ifd->ifd_data, sizeof(char))){
		return EFAULT;
	}

	return 0;
}

int tja11xx_get_link_status(struct dwceqos_softc *sc, struct ifdrv *ifd){

	printf("get link status\n");

	// get first phy
	struct mii_softc *phy = LIST_FIRST(&sc->mii_softc->mii_phys);
	
	if (!phy) {
		return ENODEV;
	}

	if(ifd->ifd_len != sizeof(char)){
		return ENOBUFS;
	}

	int value = PHY_READEXT(phy, CL45_MMD_VEND1, PHY_STATUS_REG);

	printf("link status value is 0x%X\n", value);

	char retval = (value & (1<<6)) >> 6;

	if (copyout(&retval, ifd->ifd_data, sizeof(char))){
		return EFAULT;
	}

	return 0;
}

int tja11xx_read_polarity_detection(struct dwceqos_softc *sc, struct ifdrv *ifd){

	printf("read polarity detection\n");

	// get first phy
	struct mii_softc *phy = LIST_FIRST(&sc->mii_softc->mii_phys);
	
	if (!phy) {
		return ENODEV;
	}

	if(ifd->ifd_len != sizeof(char)){
		return ENOBUFS;
	}

	int value = PHY_READEXT(phy, CL45_MMD_VEND1, PHY_STATUS_REG);

	printf("Polarity detection value is 0x%X\n", value);

	char retval = (value & (1<<7)) >> 7;

	if (copyout(&retval, ifd->ifd_data, sizeof(char))){
		return EFAULT;
	}

	return 0;
}

int tja11xx_get_link_losses_counter(struct dwceqos_softc *sc, struct ifdrv *ifd){

	printf("get link losses counter\n");

	// get first phy
	struct mii_softc *phy = LIST_FIRST(&sc->mii_softc->mii_phys);
	
	if (!phy) {
		return ENODEV;
	}

	if(ifd->ifd_len != sizeof(char)){
		return ENOBUFS;
	}

	int value = PHY_READEXT(phy, CL45_MMD_VEND1, PHY_LINK_LOSSES);

	printf("link losses value is 0x%X\n", value);

	char retval = (value & (1 << 10 | 1 <<11 | 1 << 12 | 1 << 13 | 1 << 14 | 1 << 15)) >> 10; 

	if (copyout(&retval, ifd->ifd_data, sizeof(char))){
		return EFAULT;
	}

	return 0;
}

int tja11xx_get_sqi(struct dwceqos_softc *sc, struct ifdrv *ifd){

	printf("get sqi\n");

	// get first phy
	struct mii_softc *phy = LIST_FIRST(&sc->mii_softc->mii_phys);
	
	if (!phy) {
		return ENODEV;
	}

	if(ifd->ifd_len != sizeof(char)){
		return ENOBUFS;
	}

	int value = PHY_READEXT(phy, CL45_MMD_VEND1, IGNAL_QUALITY_REG);

	printf("sqi value is 0x%X\n", value);

	char retval = value & (1<<2 | 1<<1 | 1<<0);

	if (copyout(&retval, ifd->ifd_data, sizeof(char))){
		return EFAULT;
	}

	return 0;
}

int tja11xx_get_sqi_worst(struct dwceqos_softc *sc, struct ifdrv *ifd){

	printf("get sqi worst\n");

	// get first phy
	struct mii_softc *phy = LIST_FIRST(&sc->mii_softc->mii_phys);
	
	if (!phy) {
		return ENODEV;
	}

	if(ifd->ifd_len != sizeof(char)){
		return ENOBUFS;
	}

	int value = PHY_READEXT(phy, CL45_MMD_VEND1, IGNAL_QUALITY_REG);

	printf("sqi worst value is 0x%X\n", value);

	char retval = (value & (1<<6 | 1<<5 | 1<<4)) >> 4;

	if (copyout(&retval, ifd->ifd_data, sizeof(char))){
		return EFAULT;
	}

	return 0;
}

int tja11xx_set_master_slave(struct dwceqos_softc *sc, struct ifdrv *ifd){

	int set_value = atoi(ifd->ifd_data);

	printf("enter phy set master slave %d\n", set_value);

	// get first phy
	struct mii_softc *phy = LIST_FIRST(&sc->mii_softc->mii_phys);

	if (!phy) {
		return ENODEV;
	}

	if(ifd->ifd_len != sizeof(char)){
		return ENOBUFS;
	}

	int value = PHY_READEXT(phy, CL45_MMD_PMAPMD, PMA_CONTROL_REG);

	printf("master slave value is 0x%X\n", value);

	value &= ~(0x1 << 14);

	value |= (set_value << 14);

	PHY_WRITEEXT(phy, CL45_MMD_PMAPMD, PMA_CONTROL_REG, value);

	value = PHY_READEXT(phy, CL45_MMD_PMAPMD, PMA_CONTROL_REG);

	printf("master slave value is 0x%X\n", value);

	return 0;
}

int tja11xx_read_master_slave(struct dwceqos_softc *sc, struct ifdrv *ifd){

	printf("read master slave\n");

	// get first phy
	struct mii_softc *phy = LIST_FIRST(&sc->mii_softc->mii_phys);

	if (!phy) {
		return ENODEV;
	}

	if(ifd->ifd_len != sizeof(char)){
		return ENOBUFS;
	}

	int value = PHY_READEXT(phy, CL45_MMD_PMAPMD, PMA_CONTROL_REG);

	printf("master slave value is 0x%X\n", value);

	char retval = (value & (0x1<<14)) >> 14;

	if (copyout(&retval, ifd->ifd_data, sizeof(char))){
		return EFAULT;
	}

	return 0;
}

int tja11xx_activate_deactivate_phy(struct dwceqos_softc *sc, struct ifdrv *ifd){

	int set_value = atoi(ifd->ifd_data);

	printf("enter phy activate deactivate %d\n", set_value);

	// get first phy
	struct mii_softc *phy = LIST_FIRST(&sc->mii_softc->mii_phys);

	if (!phy) {
		return ENODEV;
	}

	if(ifd->ifd_len != sizeof(char)){
		return ENOBUFS;
	}		

	int register_value = PHY_READEXT(phy, CL45_MMD_PMAPMD, PORT_FUNC_ENABLE);
	
	printf("Before set, EPHY register value is %d\n", register_value);

	register_value &= ~(0x1 << 2);

	register_value |= (set_value << 2);

	PHY_WRITEEXT(phy, CL45_MMD_PMAPMD, PORT_FUNC_ENABLE, register_value);

	register_value = PHY_READEXT(phy, CL45_MMD_PMAPMD, PORT_FUNC_ENABLE);

	printf("After set, EPHY register value is %d\n", register_value);

	int enable_value = 0x1 & (register_value >> 2);

	printf("EPHY enable value is %d\n", enable_value);

	return 0;
}

int tja11xx_reset(struct dwceqos_softc *sc)
{
	printf("enter phy reset\n");

	// get first phy
	struct mii_softc *phy = LIST_FIRST(&sc->mii_softc->mii_phys);

	if (!phy) {
		return ENODEV;
	}

	tja11xxphy_c45_soft_reset(phy);

	PHY_WRITEEXT(phy, CL45_MMD_VEND1, VEND1_DEVICE_CONTROL, DEVICE_CONTROL_CONFIG_GLOBAL_EN | DEVICE_CONTROL_CONFIG_ALL_EN);

	int DEVICE_CONTROL_value = PHY_READEXT(phy, CL45_MMD_VEND1, VEND1_DEVICE_CONTROL);

	printf("After reset, DEVICE_CONTROL_value is 0x%X\n", DEVICE_CONTROL_value);

	return 0;
}

int tja11xx_get_cable_fault(struct dwceqos_softc *sc, struct ifdrv *ifd){

	printf("get cable fault\n");

	// get first phy
	struct mii_softc *phy = LIST_FIRST(&sc->mii_softc->mii_phys);
	
	if (!phy) {
		return ENODEV;
	}

	if(ifd->ifd_len != sizeof(char)){
		return ENOBUFS;
	}

	phy_set_bits_mmd(phy, CL45_MMD_VEND1, VEND1_PHY_CONFIG, 1<<1);//0x8108, enable test mode

	if(phy->mii_mpd_model == MII_MODEL_xxNXP_1103)
	{
		int value = PHY_READEXT(phy, CL45_MMD_VEND1, CABLE_TEST_REG);

		printf("CABLE_TEST_REG value is 0x%X\n", value);

		phy_set_bits_mmd(phy, CL45_MMD_VEND1, CABLE_TEST_REG, CABLE_TEST_EN);
		phy_set_bits_mmd(phy, CL45_MMD_VEND1, CABLE_TEST_REG, CABLE_TEST_START);

		while(1)
		{
			value = PHY_READEXT(phy, CL45_MMD_VEND1, CABLE_TEST_REG);
			if(value & CABLE_TEST_VALID)
			{
				printf("CABLE_TEST_VALID is 0x%X\n", value);
				break;
			}
			DELAY(500);
		}	

		printf("After enable, CABLE_TEST_REG value is 0x%X\n", value);

		char retvalid = (value & (0x1 << 13)) >> 13;

		char retval = (value & (1<<2 | 1<<1 | 1<<0)) | (retvalid << 3);

		if (copyout(&retval, ifd->ifd_data, sizeof(char))){
			return EFAULT;
		}

		phy_clear_bits_mmd(phy, CL45_MMD_VEND1, CABLE_TEST_REG, CABLE_TEST_EN);
	}
	else
	{
		int valueControl = PHY_READEXT(phy, CL45_MMD_VEND1, CABLE_TEST_TDR_CONTROL);
		int value = PHY_READEXT(phy, CL45_MMD_VEND1, CABLE_TEST_TDR_STATUS);
		printf("CABLE_TEST_TDR_CONTROL value is 0x%X, CABLE_TEST_TDR_STATUS value is 0x%X\n", valueControl, value);

		phy_set_bits_mmd(phy, CL45_MMD_VEND1, WAVELET_CONFIG_REG, LOG2_T1);
		phy_set_bits_mmd(phy, CL45_MMD_VEND1, CABLE_TEST_TDR_CONTROL, CABLE_TEST_TDR_LINK_TEST);
		phy_set_bits_mmd(phy, CL45_MMD_VEND1, CABLE_TEST_TDR_CONTROL, CABLE_TEST_TDR_EN);	
		phy_set_bits_mmd(phy, CL45_MMD_VEND1, CABLE_TEST_TDR_CONTROL, CABLE_TEST_TDR_START);		

		valueControl = PHY_READEXT(phy, CL45_MMD_VEND1, CABLE_TEST_TDR_CONTROL);
		value = PHY_READEXT(phy, CL45_MMD_VEND1, CABLE_TEST_TDR_STATUS);
		printf("After enable, CABLE_TEST_TDR_CONTROL value is 0x%X, CABLE_TEST_TDR_STATUS value is 0x%X\n", valueControl, value);
		
		while(1)
		{
			value = PHY_READEXT(phy, CL45_MMD_VEND1, CABLE_TEST_TDR_STATUS);
			if(value & CABLE_TEST_TDR_VALID)
			{
				printf("CABLE_TEST_TDR_VALID is 0x%X\n", value);
				break;
			}
			DELAY(500);
		}

		char tdr_state = (value & (0x7 << 12)) >> 12;
		char retval = (value & (1<<2 | 1<<1 | 1<<0)) | (tdr_state << 3);

		if (copyout(&retval, ifd->ifd_data, sizeof(char))){
			return EFAULT;
		}

		phy_clear_bits_mmd(phy, CL45_MMD_VEND1, CABLE_TEST_TDR_CONTROL, CABLE_TEST_TDR_EN);
		phy_clear_bits_mmd(phy, CL45_MMD_VEND1, CABLE_TEST_TDR_CONTROL, CABLE_TEST_TDR_START);	
		phy_clear_bits_mmd(phy, CL45_MMD_VEND1, WAVELET_CONFIG_REG, LOG2_T1);			
	}

	phy_clear_bits_mmd(phy, CL45_MMD_VEND1, VEND1_PHY_CONFIG, 1<<1);//0x8108, disable test mode

	return 0;
}

int tja11xx_get_crc_error_count(struct dwceqos_softc *sc, struct ifdrv *ifd)
{
	printf("get crc error count\n");

	// get first phy
	struct mii_softc *phy = LIST_FIRST(&sc->mii_softc->mii_phys);
	
	if (!phy) {
		return ENODEV;
	}

	if(ifd->ifd_len != sizeof(int)){
		return ENOBUFS;
	}

	int value = PHY_READEXT(phy, CL45_MMD_VEND1, R_BAD_FRAME_CNT_REG);

	printf("Crc error count value is 0x%X\n", value);	

	if (copyout(&value, ifd->ifd_data, sizeof(int))){
		return EFAULT;
	}

	return 0;
}

int tja11xx_get_code_error_count(struct dwceqos_softc *sc, struct ifdrv *ifd)
{
	printf("get code error count\n");

	// get first phy
	struct mii_softc *phy = LIST_FIRST(&sc->mii_softc->mii_phys);
	
	if (!phy) {
		return ENODEV;
	}

	if(ifd->ifd_len != sizeof(int)){
		return ENOBUFS;
	}

	int value = PHY_READEXT(phy, CL45_MMD_VEND1, R_SYMBOL_ERROR_COUNTER);

	printf("Code error count value is 0x%X\n", value);	

	if (copyout(&value, ifd->ifd_data, sizeof(int))){
		return EFAULT;
	}

	return 0;
}

int tja11xx_activate_deactivate_port(struct dwceqos_softc *sc, struct ifdrv *ifd)
{
	int set_value = atoi(ifd->ifd_data);

	printf("enter port activate deactivate %d\n", set_value);

	// get first phy
	struct mii_softc *phy = LIST_FIRST(&sc->mii_softc->mii_phys);

	if (!phy) {
		return ENODEV;
	}

	if(ifd->ifd_len != sizeof(char)){
		return ENOBUFS;
	}		

	int register_value = PHY_READEXT(phy, CL45_MMD_VEND1, PORT_CONFIG_REG);
	
	printf("Before set, PORT register value is 0x%X\n", register_value);

	register_value &= ~(0x1 << 14);

	register_value |= (set_value << 14);

	PHY_WRITEEXT(phy, CL45_MMD_VEND1, PORT_CONFIG_REG, register_value);

	register_value = PHY_READEXT(phy, CL45_MMD_VEND1, PORT_CONFIG_REG);

	printf("After set, PORT register value is 0x%X\n", register_value);

	int enable_value = 0x1 & (register_value >> 14);

	printf("PORT enable value is %d\n", enable_value);

	return 0;
}