/************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2016-2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/

#include "./sensor.h"

// register define
#define ASM330_REG_ID         0x0F  // fix ID value 0x6B
#define ASM330_REG_CTRL1_XL   0x10  // Accelerometer control
#define ASM330_REG_CTRL2_G    0x11  // Gyroscope control
#define ASM330_REG_CTRL3_C    0x12  // Control
#define ASM330_REG_STATUS     0x1E  // Status
#define ASM330_REG_OUTX_L_G   0x22  // Gyroscope pitch axis output expressed in 2’s complement
#define ASM330_REG_OUT_START  ASM330_REG_OUTX_L_G  // output start here, 12 bytes

#define ASM330_ID 0x6B  // chip id
#define ASM330_SPI_READ_FLAG  0x80
#define ASM330_ADDR_CONVERT_TO_READ(addr) ((addr & 0xff) | ASM330_SPI_READ_FLAG)
#define ASM330_ADDR_CONVERT_TO_WRITE(addr) ((addr & 0xff))
#define ASM330_REG_TOTAL_SIZE 0x7Fu

typedef uint8_t asm330_reg;

#define MAX_RX_BUFSIZE_DEFUALT (ASM330_REG_TOTAL_SIZE + 1)*sizeof(asm330_reg)  // additional address byte

asm330_reg asm330_tx_buf[MAX_RX_BUFSIZE_DEFUALT];
asm330_reg asm330_xchng_buf[sizeof(spi_xchng_t) + MAX_RX_BUFSIZE_DEFUALT];

/**
 * @brief register read
 *
 * @param sensor - sensor handle
 * @param offs - reg offset start to read
 * @param buf - buf store read back registers
 * @param bytes - how many regs to be read
 * @return true - success
 * @return false - fail
 */
static bool sensor_read_burst(struct sensor *sensor, unsigned int offs, asm330_reg *buf, unsigned int bytes)
{
    int ret = 0;
    char addr = 0;
    spi_xchng_t *spi_xchng = (spi_xchng_t *)asm330_xchng_buf;
    pr_debug("enter %s at line %d\n", __func__, __LINE__);

    if (bytes > ASM330_REG_TOTAL_SIZE) {
        pr_err("too long to read\n");
        return false;
    }
    addr = ASM330_ADDR_CONVERT_TO_READ(offs);

    asm330_tx_buf[0] = addr;
    memcpy(spi_xchng->data, asm330_tx_buf, sizeof(addr));
    spi_xchng->nbytes  = bytes + sizeof(addr);

    ret = devctl(sensor->fd, DCMD_SPI_DATA_XCHNG, spi_xchng, sizeof(spi_xchng_t) + spi_xchng->nbytes, NULL);

    if (ret) {
        pr_err("spi ioc read msg fail, %d\n", ret);
        return false;
    }

    memcpy(buf, spi_xchng->data + sizeof(addr), bytes);
    return true;
}

/**
 * @brief write registers
 *
 * @param sensor - sensor handle
 * @param offs - reg offset start to write
 * @param buf - buf store registers value to be write
 * @param bytes - how many regs to be write
 * @return true - success
 * @return false - fail
 */
static bool sensor_write_burst(struct sensor *sensor, unsigned int offs, asm330_reg *buf, unsigned int bytes)
{
    int ret = 0;
    char addr = 0;
    spi_xchng_t *spi_xchng = (spi_xchng_t *)asm330_xchng_buf;
    pr_debug("enter %s at line %d\n", __func__, __LINE__);

    if (bytes > ASM330_REG_TOTAL_SIZE) {
        pr_err("out of internal buf\n");
        return false;
    } else {
        memcpy(asm330_tx_buf + sizeof(addr), buf, bytes);
    }

    addr = ASM330_ADDR_CONVERT_TO_WRITE(offs);
    asm330_tx_buf[0] = addr;
    memcpy(spi_xchng->data, asm330_tx_buf, bytes + sizeof(addr));
    spi_xchng->nbytes  = bytes + sizeof(addr);

    ret = devctl(sensor->fd, DCMD_SPI_DATA_XCHNG, spi_xchng, sizeof(spi_xchng_t) + spi_xchng->nbytes, NULL);

    if (ret) {
        pr_err("spi ioc write msg fail, %d\n", ret);
        return false;
    }

    memcpy(buf, spi_xchng->data + sizeof(addr), bytes);
    return true;
}

/**
 * @brief changes register bits (read then write)
 *
 * @param sensor - sensor handle
 * @param offs - reg offset
 * @param bits_mask - bits need keep unchange
 * @param bits_set - bits will set
 * @return true - success
 * @return false - fail
 */
static bool sensor_change_bits(struct sensor *sensor, uint8_t offs, asm330_reg bits_mask, asm330_reg bits_set)
{
    asm330_reg value;
    pr_debug("enter %s at line %d\n", __func__, __LINE__);

    if (!sensor_read_burst(sensor, offs, &value, 1)) {
        pr_err("change bits, read fail\n");
        return false;
    }
    value &= bits_mask;
    value |= bits_set;
    if (!sensor_write_burst(sensor, offs, &value, 1)) {
        pr_err("change bits, write fail\n");
        return false;
    }

    return true;
}

/**
 * @brief update sensor movement data, acceleration_x,y,z and angular_x,y,z
 *
 * @param sensor - sensor handle
 * @return true - success
 * @return false - fail
 */
static bool sensor_update_gryo_accel(struct sensor *sensor)
{
    asm330_reg rx_buf[12];
    bool ret = false;

    pr_debug("enter %s at line %d\n", __func__, __LINE__);
    clock_gettime(CLOCK_MONOTONIC, &sensor->ts);
    if (!sensor_read_burst(sensor, ASM330_REG_OUT_START, rx_buf, 12)) {
        pr_info("dump reg fail\n");
        goto exit;
    } else {
        sensor->g_x = (int16_t)(rx_buf[0] | rx_buf[1] << 8);
        sensor->g_y = (int16_t)(rx_buf[2] | rx_buf[3] << 8);
        sensor->g_z = (int16_t)(rx_buf[4] | rx_buf[5] << 8);
        sensor->a_x = (int16_t)(rx_buf[6] | rx_buf[7] << 8);
        sensor->a_y = (int16_t)(rx_buf[8] | rx_buf[9] << 8);
        sensor->a_z = (int16_t)(rx_buf[10] | rx_buf[11] << 8);
        pr_info("raw: gyro %d, %d, %d   accel %d, %d, %d\n", sensor->g_x, sensor->g_y, sensor->g_z, sensor->a_x, sensor->a_y, sensor->a_z);
        //  FS1_XL 2g (default), Linear acceleration sensitivity - 0.061 mg/LSB (2g/2^15 = 2/32768 = 0.000061)
        //  FS[1:0]_G  250 dps, Angular rate sensitivity - 8.75 mdps/LSB
        pr_info("cov: gyro %.02f dps, %.02f dps, %.02f dps   accel %.02f g, %.02f g, %.02f g\n",
            sensor->g_x * 8.75 / 1000.0f,
            sensor->g_y * 8.75 / 1000.0f,
            sensor->g_z * 8.75 / 1000.0f,
            sensor->a_x * 0.061 / 1000.0f,
            sensor->a_y * 0.061 / 1000.0f,
            sensor->a_z * 0.061 / 1000.0f);
        pr_info("timestamp: %lu us\n", (sensor->ts.tv_sec*1000*1000*1000 + sensor->ts.tv_nsec)/1000);
    }
    ret = true;
exit:
    return ret;

}

/**
 * @brief do some init stuf
 *
 * @param sensor - sensor handle
 * @param dev - spi device path
 * @return true - success
 * @return false - fail
 */
static bool sensor_init(struct sensor *sensor, char *dev)
{
    pr_debug("enter %s at line %d\n", __func__, __LINE__);
    if ((sensor->fd = open(dev, O_RDWR)) < 0) {
        pr_err("device %s open fail\n", dev);
        return 1;
    }

#if 0
    if ((sensor->clkfd = open("/dev/ptp0", O_RDWR)) < 0) {
        pr_err("ptp device open fail\n");
        return false;
    }
#endif

    if (!spi_setup(&sensor->spi_cfg, sensor->fd)) {
        pr_err("spi setup fail\n");
    }

    pr_info("device init success\n");
    return true;
}

/**
 * @brief probe the sensor (check id, do some init ...)
 *
 * @param sensor - sensor handle
 * @return true - success
 * @return false - fail
 */
static bool sensor_probe(struct sensor *sensor)
{
    asm330_reg reg = 0;
    pr_debug("enter %s at line %d\n", __func__, __LINE__);
    if (sensor == NULL) {
        pr_err("invalid args\n");
        return false;
    }

    if (sensor_read_burst(sensor, ASM330_REG_ID, &reg, 1) && reg == ASM330_ID) {
        pr_info("check id should 0x%02x, read 0x%02x, success\n", ASM330_ID, reg);
    } else {
        pr_err("check id should 0x%02x, read 0x%02x, fail\n", ASM330_ID, reg);
        return false;
    }

    // Software reset
    if (sensor_change_bits(sensor, ASM330_REG_CTRL3_C, 0xFE, 0x01)) {
        pr_info("software reset success\n");
    } else {
        pr_err("software reset fail\n");
        return false;
    }

    // Block Data Update (updated until MSB and LSB have been read)
    if (sensor_change_bits(sensor, ASM330_REG_CTRL3_C, 0xBF, 0x40)) {
        pr_info("update mode config success\n");
    } else {
        pr_err("update mode config fail\n");
        return false;
    }

    // ODR: 104Hz, full-scale: 2g, high-resolution: first stage
    if (sensor_change_bits(sensor, ASM330_REG_CTRL1_XL, 0x00, 0x40)) {
        pr_info("accelerometer control init success\n");
    } else {
        pr_err("accelerometer control init fail\n");
        return false;
    }

    // ODR: 104Hz, full-scale: 250 dps
    if (sensor_change_bits(sensor, ASM330_REG_CTRL2_G, 0x00, 0x40)) {
        pr_info("gyroscope control init success\n");
    } else {
        pr_err("gyroscope control init fail\n");
        return false;
    }

    usleep(100*1000);  // wait data stable ( or get some corrupted data)

    pr_info("probe sensor <%s> success\n", sensor->name);
    pr_info("\n");

    return true;
}

/**
 * @brief release resource
 *
 * @param sensor - sensor handle
 */
static void sensor_release(struct sensor *sensor)
{
    pr_debug("enter %s at line %d\n", __func__, __LINE__);
    if (sensor->fd >= 0)
        close(sensor->fd);
#if 0
    if (sensor->clkfd >= 0)
        close(sensor->clkfd);
#endif
}

/**
 * @brief main strucure represent the sensor
 *
 */
struct sensor asm330 = {
    .name = "asm330",
    .spi_cfg = {
        .spi_mode = SPI_MODE_3,
        .spi_bits = 8,             // data 8 bits width
        .spi_speed = 5*1000*1000,     // 200kHz
    },
    .probe = sensor_probe,
    .init = sensor_init,
    .update_gryo_accel = sensor_update_gryo_accel,
    .release = sensor_release
};
