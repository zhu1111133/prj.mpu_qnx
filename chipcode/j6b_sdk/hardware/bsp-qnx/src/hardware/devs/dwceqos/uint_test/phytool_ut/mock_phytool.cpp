extern "C" {

#include <string.h>
#include <stddef.h>
#include <stdint.h>
#include <errno.h>

#include "phytool_ut.h"

// fake struct
struct dwceqos_softc {
    int dummy;
};

dwceqos_softc g_fake_sc;

// stub: if_getsoftc
void* if_getsoftc(struct ifnet *ifp)
{
    return &g_fake_sc;
}

int g_last_mode = -1;

// stub: test mode
int tja11xx_enable_test_mode(struct dwceqos_softc *sc, int mode)
{
    g_last_mode = mode;
    return 0;
}

// //test mode
int tja11xx_disable_test_mode(struct dwceqos_softc *sc)
{
    return 0;
}
int tja11xx_read_test_mode(struct dwceqos_softc *sc, struct ifdrv *ifd)
{
    return 0;
}

//link status
int tja11xx_get_link_status(struct dwceqos_softc *sc, struct ifdrv *ifd)
{
    return 0;
}

//link losses counter
int tja11xx_get_link_losses_counter(struct dwceqos_softc *sc, struct ifdrv *ifd)
{
    return 0;
}

//SQI
int tja11xx_get_sqi(struct dwceqos_softc *sc, struct ifdrv *ifd)
{
    return 0;
}

int tja11xx_get_sqi_worst(struct dwceqos_softc *sc, struct ifdrv *ifd)
{
    return 0;
}

//Phy master slave
int tja11xx_set_master_slave(struct dwceqos_softc *sc, struct ifdrv *ifd)
{
    return 0;
}
int tja11xx_read_master_slave(struct dwceqos_softc *sc, struct ifdrv *ifd)
{
    return 0;
}

//Polarity detection
int tja11xx_read_polarity_detection(struct dwceqos_softc *sc, struct ifdrv *ifd)
{
    return 0;
}

//Phy activate deactivate
int tja11xx_activate_deactivate_phy(struct dwceqos_softc *sc, struct ifdrv *ifd)
{
    return 0;
}

//Phy reset
int tja11xx_reset(struct dwceqos_softc *sc)
{
    return 0;
}

//CABLE_TEST
int tja11xx_get_cable_fault(struct dwceqos_softc *sc, struct ifdrv *ifd)
{
    return 0;
}

//CRC error
int tja11xx_get_crc_error_count(struct dwceqos_softc *sc, struct ifdrv *ifd)
{
    return 0;
}

//Code error
int tja11xx_get_code_error_count(struct dwceqos_softc *sc, struct ifdrv *ifd)
{
    return 0;
}

//Port activate deactivate
int tja11xx_activate_deactivate_port(struct dwceqos_softc *sc, struct ifdrv *ifd)
{
    return 0;
}

int copyout(const void *src, void *dst, size_t len)
{
    return 0;
}

}