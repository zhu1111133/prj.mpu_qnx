#ifndef HOBOT_SPI_STL_H_
#define HOBOT_SPI_STL_H_

#define  SPI_READBACK_CHECK_TWICE 3U
#define  SPI_STL_ENABLE true
#define  SPI_STL_DISABLE false
void hobot_spi_readback_check(dw_spi_t *dws, unsigned int reg, unsigned int value);
int32_t hobot_spi_stl_init(dw_spi_t *dws);
void hobot_spi_stl_deinit(dw_spi_t *dws);
void hobot_spi_stl_toggle(dw_spi_t *dws, bool is_enable);
#endif
