#include "eqos_phy.h"

uint8_t GetEqosLinkstatus(void)
{
    return EQOS_RETURN_VALUE;
}

uint8_t GetEqosSqiValue(void)
{
    return EQOS_RETURN_VALUE;
}
uint8_t GetEqosPortMode(void)
{
    return EQOS_RETURN_VALUE;
}
void SetEqosPortMode(uint8_t mode)
{
    return;
}
PortSpeed GetEqosSpeed(void)
{
    return PortSpeed::SPEED_1G;
}
void EqosManageInit(void)
{
    return;
}

uint16_t eqos_drvspec_phy_register_read(uint16_t dev, uint16_t reg)
{
    return EQOS_RETURN_VALUE;
}

bool eqos_drvspec_phy_register_write(uint16_t dev, uint16_t reg, uint16_t regval)
{
    return true;
}