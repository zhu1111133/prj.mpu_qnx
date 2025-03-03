#include <unistd.h>
#include "impl_type_portspeed.h"

#define EQOS_RETURN_VALUE      1

uint8_t GetEqosLinkstatus(void);
uint8_t GetEqosSqiValue(void);
uint8_t GetEqosPortMode(void);
void SetEqosPortMode(uint8_t mode);
PortSpeed GetEqosSpeed(void);
void EqosManageInit(void);

uint16_t eqos_drvspec_phy_register_read(uint16_t dev, uint16_t reg);
bool eqos_drvspec_phy_register_write(uint16_t dev, uint16_t reg, uint16_t regval);
