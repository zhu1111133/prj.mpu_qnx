#include <cstring>
#include <cstdint>
#include <cstdio>
#include <stdio.h>

#include "nxp_tja11xx_ut.h"

extern "C" {

#define MII_MODEL_xxNXP_1103 1
#define MII_MODEL_xxNXP_1120 2

int phy_write_value = 0;

int phy_read_values[10];
int phy_read_idx = 0;

int ALWAYS_ACCESSIBLE_read_times_1103 = 0;
int ALWAYS_ACCESSIBLE_read_times_1120 = 0;
int PHY_READEXT(struct mii_softc *phy, int devad, int reg)
{
    if(reg == ALWAYS_ACCESSIBLE)
    {
        int i = 0x4;
        if(phy->mii_mpd_model == MII_MODEL_xxNXP_1103 && ALWAYS_ACCESSIBLE_read_times_1103 == 0)
        {
            ALWAYS_ACCESSIBLE_read_times_1103++;
            i = 0x14;
        }
        return i;
    }
    else if(reg == FUSA_STATUS)
    {
        int j = 0;
        if(ALWAYS_ACCESSIBLE_read_times_1120 == 0)
        {            
            ALWAYS_ACCESSIBLE_read_times_1120++;
            j = 0x2000;
        }
        return j;
    }
    return phy_read_values[phy_read_idx++];
}

int PHY_WRITEEXT(mii_softc* phy, int devad, int reg, int val)
{
    return phy_write_value;
}

// ===== mock copyout =====
int mock_copyout_ret = 0;
int copyout(const void *src, void *dst, size_t len)
{
    return mock_copyout_ret;
}

struct timeval fake_times[10];
int time_idx = 0;
int gettimeofday(struct timeval *tv, void *tz)
{
    *tv = fake_times[time_idx++];
    return 0;
}

int mii_phy_dev_probe(void* dev, void* driver, int flags)
{
    return 0;
}

int mii_phy_setmedia(struct mii_softc *sc)
{
    return 0;
}

int mii_phy_update(struct mii_softc *sc, int cmd)
{
    return 0;
}

int mii_phy_tick(struct mii_softc *sc)
{
    if(sc->mii_mpd_model == 1)
    {
        return EJUSTRETURN;
    }
    else
    {
        return 0;
    }    
}

int PHY_STATUS(struct mii_softc *sc)
{
    return 0;
}

int IFM_MAKEWORD(int id, int rate, int ifm, u_int inst)
{
    return 0;
}

int MIIBUS_MEDIAINIT(device_t mii_dev)
{
    return 0;
}

int device_printf(void *dev, const char *fmt, ...) { return 0; }

int ofw_bus_get_node(void *dev) { return 0; }

int encprop = 0;
int OF_getencprop(int node, const char *name, unsigned int *buf, size_t len) 
{
    if(strcmp(name, "tx-internal-delay-ps"))
    {
        *buf = encprop;
    }    
    else
    {
        *buf = encprop -500;
    }
    return encprop;
}

int mii_phy_dev_attach(device_t dev, int flags, void *funcs, int addr)
{
    return 0;
}

void ifmedia_add(void *media, int word, int val, void *aux) {}

void dwceqos_set_tx_clk(int clk) {}

uint8_t fake_mem = 10;
void callout_reset(struct callout *phy_co, int time, void (*func_ptr)(void *arg), struct mii_softc *phy) 
{
    if (phy_co->has_run == 0)
    {
        phy_co->has_run = 1;
        if (phy != NULL)
        {
            phy->mem_mapped = &fake_mem;
            func_ptr((void *)phy);
        }
    }
}

void callout_init(struct callout *phy_co, int id) {}

void dwceqos_gpio_rest_by_index(int index) {}

int mmap_device_memory_time = 0;
void* mmap_device_memory(int i, int size, int port, int j, _uintptr address)
{
    if(mmap_device_memory_time == 0)
    {
        mmap_device_memory_time++;
        return MAP_FAILED;
    }
    else
    {
        return &fake_mem;
    }    
}

void mock_exit(int status) {}

}