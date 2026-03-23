/************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2016-2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/

#include "./sensor.h"

// register offset define
#define IAM20685_REG(bank, offset)       ((uint16_t)(bank) << 0x08 | (offset))
#define IAM20685_REG_BANK(reg)          ((reg) >> 0x08)
#define IAM20685_REG_OFFS(reg)          ((reg) & 0xff)

#define IAM20685_REG_BANK_FULL  0x0F  // only bank 0~7, so bank:0x0f represent full banks

#define IAM20685_REG_GDATA_X    IAM20685_REG(0, 0x00)  // gyro_x_data[15:0]
#define IAM20685_REG_GDATA_Y    IAM20685_REG(0, 0x01)  // gyro_y_data[15:0]
#define IAM20685_REG_GDATA_Z    IAM20685_REG(0, 0x02)  // gyro_z_data[15:0]
#define IAM20685_REG_TEMPER1    IAM20685_REG(0, 0x03)  // temp1_data[15:0]
#define IAM20685_REG_ADATA_X    IAM20685_REG(0, 0x04)  // accel_x_data[15:0]
#define IAM20685_REG_ADATA_Y    IAM20685_REG(0, 0x05)  // accel_y_data[15:0]
#define IAM20685_REG_ADATA_Z    IAM20685_REG(0, 0x06)  // accel_z_data[15:0]
#define IAM20685_REG_TEMPER2    IAM20685_REG(0, 0x07)  // temp2_data[15:0]
#define IAM20685_REG_FIXVAL     IAM20685_REG(0, 0x0B)  // fixed value 0xAA55
#define IAM20685_REG_TEST       IAM20685_REG(0, 0x17)  // for test
#define IAM20685_REG_RST_CTL    IAM20685_REG(0, 0x18)  // RESET CONTROL, W/C reg , can't be read
#define IAM20685_REG_MODE       IAM20685_REG(0, 0x19)  // MODE REGISTERS
#define IAM20685_REG_BANKSEL    IAM20685_REG(IAM20685_REG_BANK_FULL, 0x1F)  // bank_select[15:0], available for all banks
#define IAM20685_REG_ID         IAM20685_REG(1, 0x0E)  // fix ID value 0xF2

// reset type
#define IAM20685_REG_HARD_RESET_MASK 0x04
#define IAM20685_REG_SOFT_RESET_MASK 0x02

// id and fixvalue
#define IAM20685_ID 0xF2
#define IAM20685_FIX_VALUE 0xAA55

// flags
#define IAM20685_FLAGS_READ   0
#define IAM20685_FLAGS_WRITE  1
#define IAM20685_STATUS_OK    1

// register data for iam20685
typedef uint16_t iam20685_reg;

// align to one byte
#pragma pack(push, 1)

// a frame, 4 bytes, same order with spi out
struct iam20685_frame {
    union {
#if __BYTE_ORDER == __LITTLE_ENDIAN
        struct {
            uint8_t status:2;
            uint8_t offs:5;
            uint8_t rw:1;
        } header;
#else
        struct {
            uint8_t rw:1;
            uint8_t offs:5;
            uint8_t status:2;
        } header;
#endif
        uint8_t byte;
    };
    uint8_t data_h;
    uint8_t data_l;
    uint8_t crc;
};
#pragma pack(pop)

// frame fast init utils
#define iam20685_frame_init(frame, offs_, rw_, dh, dl, crc_) \
((struct iam20685_frame*)(frame))->header.offs = IAM20685_REG_OFFS((offs_)); \
((struct iam20685_frame*)(frame))->header.rw = (rw_); \
((struct iam20685_frame*)(frame))->data_h = (dh); \
((struct iam20685_frame*)(frame))->data_l = (dl); \
((struct iam20685_frame*)(frame))->crc = (crc_);

#define iam20685_frame_create(name, offs_, rw_, dh, dl, crc_) \
struct iam20685_frame name = { \
    .header.offs = IAM20685_REG_OFFS((offs_)), \
    .header.rw = (rw_), \
    .data_h = (dh), \
    .data_l = (dl), \
    .crc = (crc_) \
}

// pick 2 bytes data frome frame
#define iam20685_frame_data(frame) (int16_t)((frame)->data_h << 8 | (frame)->data_l)  // encoded in 2’s complement


// dummy frame for read data back (can be any harmless command)
iam20685_frame_create(frame_dummy, IAM20685_REG_BANKSEL, IAM20685_FLAGS_READ, 0, 0, 0xAD);

#if 0
/**
 * @brief generate CRC (following iam20685 offical code)
 * e.g. the CRC of 0xA0CA85 is 2F, the CRC of 0x3B007C is C2.
 *
 * @param frame - frame to be calc
 * @return uint8_t - crc result
 */
static uint8_t iam20685_spi_crc(struct iam20685_frame* frame)
{
    int i = 0;
    uint32_t data = (frame->byte << 16) | (frame->data_h << 8) | frame->data_l;
    uint8_t crc     = 0xff;
    uint8_t crc_new = 0x00;

    pr_debug("enter %s at line %d\n", __func__, __LINE__);

    for (i = 23; i >= 0; i--) {
        crc_new = (uint8_t)0x80 & (crc << 1);
        crc_new |= (uint8_t)0x40 & (crc << 1);
        crc_new |= (uint8_t)0x20 & (crc << 1);
        crc_new |= (uint8_t)0x10 & ((crc << 1) ^ (crc >> 3));
        crc_new |= (uint8_t)0x08 & ((crc << 1) ^ (crc >> 4));
        crc_new |= (uint8_t)0x04 & ((crc << 1) ^ (crc >> 5));
        crc_new |= (uint8_t)0x02 & (crc << 1);
        crc_new |= (uint8_t)0x01 & ((uint8_t)(data >> (uint32_t)i) ^ (crc >> 7));
        crc = crc_new;
    }
    crc = crc ^ (uint8_t)0xff;
    return crc;
}

/**
 * @brief dump frames data
 *
 * @param frames - frames array
 * @param len - sizeof frames array
 */
void dump_frames(struct iam20685_frame* frames, int len)
{
    int i = 0;
    for (i = 0; i < len; i++) {
        pr_info("frame: %04x, crc:%02x, status:%d\n", *(int32_t*)frames, frames->crc, frames->header.status);
        frames++;
    }
}
/**
 * @brief send multy frames with one ioctl
 *
 * @param sensor - sensor handle
 * @param frames - frames to be send (with toltally initialized)
 * @param response - out : store frame response from MISO when send frame frome MOSI
 * @param ioc - ioc structs preallocate
 * @param len - sizeof frames
 * @return true - success
 * @return false - fail
 */
static bool iam20685_send_frames(
                        struct sensor *sensor,
                        struct iam20685_frame* frames,
                        struct iam20685_frame* response,
                        struct spi_ioc_transfer *ioc,
                        int len)
{
    int i = 0, ret = 0;

    pr_debug("enter %s at line %d\n", __func__, __LINE__);

    for (i = 0; i < len; i++) {
        ioc[i].tx_buf = (__u64)&frames[i];
        ioc[i].rx_buf = (__u64)&response[i];
        ioc[i].len = 4;
    }

    ret = ioctl(sensor->fd, SPI_IOC_MESSAGE(len), ioc);

    if (ret < 1) {
        pr_err("spi ioc msg fail, %d\n", ret);
        return false;
    }
    return true;
}

/**
 * @brief check responses of frames (crc and status)
 *
 * @param rsp - response array
 * @param len - sizeof response
 * @return true - success
 * @return false - fail
 */
static bool iam20685_check_response(struct iam20685_frame* rsp, int len)
{
    int i = 0;

    pr_debug("enter %s at line %d\n", __func__, __LINE__);

    for (i = 0; i < len; i++) {
        if (rsp[i].crc != iam20685_spi_crc(&rsp[i])) {  // check crc on every frame
            dump_frames(&rsp[i], 1);
            return false;
        }
        if (rsp[i].header.status != IAM20685_STATUS_OK) {
            dump_frames(&rsp[i], 1);
            return false;
        }
    }
    return true;
}

/**
 * @brief select witch register bank to be read
 *
 * @param sensor - sensor handle
 * @param bank - new bank to select
 * @return true - success
 * @return false - fail
 */
static bool iam20685_bank_sel(struct sensor *sensor, int bank)
{
    struct iam20685_frame frame_write[2] = {0}, response[2] = {0};
    struct spi_ioc_transfer ioc[2] = { 0 };
    static int oldbank = 99;  // anyway reselect bank at first call
    if (oldbank == bank || bank == IAM20685_REG_BANK_FULL)
        return true;

    pr_debug("enter %s at line %d\n", __func__, __LINE__);

    iam20685_frame_init(&frame_write[0], IAM20685_REG_BANKSEL, IAM20685_FLAGS_WRITE, 0, bank, iam20685_spi_crc(&frame_write[0]));
    frame_write[1] = frame_dummy;

    if (!iam20685_send_frames(sensor, frame_write, response, ioc, 2)) {
        pr_err("%s send frames fail\n", __func__);
        return false;
    }

    if (!iam20685_check_response(response, 2)) {
        pr_err("%s check response fail\n", __func__);
        return false;
    }

    pr_debug("bank switched to %d\n", bank);
    oldbank = bank;
    return true;
}

/**
 * @brief write one register with new value
 *
 * @param sensor - sensor handle
 * @param reg_offs - register offset with bank info
 * @param reg_value - new value
 * @return true - success
 * @return false - fail
 */
static bool sensor_write_one_reg(struct sensor *sensor, uint32_t reg_offs, iam20685_reg reg_value)
{
    struct iam20685_frame frame_write[2] = {0}, response[2] = {0};
    struct spi_ioc_transfer ioc[2] = { 0 };
    unsigned char offs = IAM20685_REG_OFFS(reg_offs);
    unsigned char bank = IAM20685_REG_BANK(reg_offs);

    pr_debug("enter %s at line %d\n", __func__, __LINE__);
    pr_debug("write 0x%04x:%04x\n", reg_offs, reg_value);

    if (!iam20685_bank_sel(sensor, bank)) {
        pr_err("bank select fail\n");
        return false;
    }
    iam20685_frame_init(&frame_write[0], offs, IAM20685_FLAGS_WRITE, reg_value >> 8, reg_value & 0xff, iam20685_spi_crc(&frame_write[0]));
    frame_write[1] = frame_dummy;

    if (!iam20685_send_frames(sensor, frame_write, response, ioc, 2)) {
        pr_err("%s send frames fail\n", __func__);
        return false;
    }

    if (!iam20685_check_response(response, 2)) {
        pr_err("%s check response fail\n", __func__);
        return false;
    }

    pr_debug("write 0x%04x:0x%04x success\n", reg_offs, reg_value);
    return true;
}

/**
 * @brief read one register
 *
 * @param sensor - sensor handle
 * @param reg_offs - register offset with bank info
 * @param reg_value - pointer to store read value
 * @return true - success
 * @return false - fail
 */
static bool sensor_read_one_reg(struct sensor *sensor, uint32_t reg_offs, iam20685_reg *reg_value)
{
    struct iam20685_frame frame_write[2] = {0}, response[2] = {0};
    struct spi_ioc_transfer ioc[2] = { 0 };
    unsigned char offs = IAM20685_REG_OFFS(reg_offs);
    unsigned char bank = IAM20685_REG_BANK(reg_offs);

    pr_debug("enter %s at line %d\n", __func__, __LINE__);
    pr_debug("read 0x%04x\n", reg_offs);

    if (!iam20685_bank_sel(sensor, bank)) {
        pr_err("bank select fail\n");
        return false;
    }

    iam20685_frame_init(&frame_write[0], offs, IAM20685_FLAGS_READ, 0, 0, iam20685_spi_crc(&frame_write[0]));
    frame_write[1] = frame_dummy;

    if (!iam20685_send_frames(sensor, frame_write, response, ioc, 2)) {
        pr_err("%s send frames fail\n", __func__);
        return false;
    }

    if (!iam20685_check_response(response, 2)) {
        pr_err("%s check response fail\n", __func__);
        return false;
    }

    *reg_value = (uint16_t)response[1].data_h << 8 | response[1].data_l;

    pr_debug("read 0x%04x:0x%04x success\n", reg_offs, *reg_value);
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
static bool sensor_change_bits(struct sensor *sensor, uint8_t offs, iam20685_reg bits_mask, iam20685_reg bits_set)
{
    iam20685_reg value;

    pr_debug("enter %s at line %d\n", __func__, __LINE__);

    if (!sensor_read_one_reg(sensor, offs, &value)) {
        pr_err("change bits, read fail\n");
        return false;
    }
    value &= bits_mask;
    value |= bits_set;
    if (!sensor_write_one_reg(sensor, offs, value)) {
        pr_err("change bits, write fail\n");
        return false;
    }
    return true;
}

/**
 * @brief do sensor reset
 *
 * @param sensor - sensor handle
 * @param type - hard(IAM20685_REG_HARD_RESET_MASK) reset or
 * software(IAM20685_REG_SOFT_RESET_MASK, keep some register unchange) reset
 * @return true - success
 * @return false - fail
 */
static bool iam20685_reset(struct sensor *sensor, int type)
{
    struct iam20685_frame response = {0};
    struct spi_ioc_transfer ioc = {0};
    iam20685_frame_create(frame, IAM20685_REG_RST_CTL, IAM20685_FLAGS_WRITE, 0, type, iam20685_spi_crc(&frame));

    pr_debug("enter %s at line %d\n", __func__, __LINE__);

    // status is fine, but offical code didn't do check 'response.header.status == IAM20685_STATUS_OK'
    if (!(iam20685_send_frames(sensor, &frame, &response, &ioc, 1) && response.crc == iam20685_spi_crc(&response))) {
        return false;
    }
    usleep(300*1000);

    // first frame may has wrong status after reset, so shift out with dummy frame
    iam20685_send_frames(sensor, &frame_dummy, &response, &ioc, 1);

    pr_info("device reset success\n");
    return true;
}

/**
 * @brief chip must be unlock when access outside bank0
 *
 * @param sensor - sensor handle
 * @return true - success
 * @return false - fail
 */
static bool iam20685_unlock_chip(struct sensor *sensor)
{
    struct iam20685_frame frame[7] = {0};
    struct iam20685_frame response[7] = {0};
    struct spi_ioc_transfer ioc[7] = {0};

    pr_debug("enter %s at line %d\n", __func__, __LINE__);

    iam20685_frame_init(&frame[0], IAM20685_REG_MODE, IAM20685_FLAGS_WRITE, 0, 2, 0x88);
    iam20685_frame_init(&frame[1], IAM20685_REG_MODE, IAM20685_FLAGS_WRITE, 0, 1, 0x8B);
    iam20685_frame_init(&frame[2], IAM20685_REG_MODE, IAM20685_FLAGS_WRITE, 0, 4, 0x8E);
    iam20685_frame_init(&frame[3], IAM20685_REG_MODE, IAM20685_FLAGS_WRITE, 3, 0, 0xAD);
    iam20685_frame_init(&frame[4], IAM20685_REG_MODE, IAM20685_FLAGS_WRITE, 1, 0x80, 0x17);
    iam20685_frame_init(&frame[5], IAM20685_REG_MODE, IAM20685_FLAGS_WRITE, 2, 0x80, 0x30);
    frame[6] = frame_dummy;

    if (!(iam20685_send_frames(sensor, &frame[0], &response[0], &ioc[0], 7) && iam20685_check_response(&response[0], 7))) {
        return false;
    }

    pr_info("device unlock success\n");
    return true;
}

/**
 * @brief if enter capture mode, stop refresh output regs, all data is frozen
 *
 * @param sensor - sensor handler
 * @param enable - 1:enable, 0:disable
 * @return true - success
 * @return false - fail
 */
static bool iam20685_capmode_enable(struct sensor *sensor, int enable)
{
    pr_debug("enter %s at line %d\n", __func__, __LINE__);

    if (!sensor_change_bits(sensor, IAM20685_REG_MODE, 0xfff7, enable ? 0x08 : 0x00)) {
        pr_err("set capture mode fail\n");
        return false;
    }
    return true;
}
#endif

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
#if 0
    pr_debug("enter %s at line %d\n", __func__, __LINE__);

    if ((sensor->fd = open(dev, O_RDWR)) < 0) {
        pr_err("device %s open fail\n", dev);
        return false;
    }

    if ((sensor->clkfd = open("/dev/ptp0", O_RDWR)) < 0) {
        pr_err("ptp device open fail\n");
        return false;
    }

    if (!spi_setup(&sensor->spi_cfg, sensor->fd)) {
        pr_err("spi setup fail\n");
        return false;
    }

    pr_info("device init success\n");
#endif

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
#if 0
    bool ret = false;
    struct iam20685_frame frame[7] = {0};
    struct iam20685_frame response[7] = {0};
    struct spi_ioc_transfer ioc[7] = {0};
    clock_gettime(FD_TO_CLOCKID(sensor->clkfd), &sensor->ts);
    pr_debug("enter %s at line %d\n", __func__, __LINE__);

    // gyro xyz
    iam20685_frame_init(&frame[0], IAM20685_REG_GDATA_X, IAM20685_FLAGS_READ, 0, 0, iam20685_spi_crc(&frame[0]));
    iam20685_frame_init(&frame[1], IAM20685_REG_GDATA_Y, IAM20685_FLAGS_READ, 0, 0, iam20685_spi_crc(&frame[1]));
    iam20685_frame_init(&frame[2], IAM20685_REG_GDATA_Z, IAM20685_FLAGS_READ, 0, 0, iam20685_spi_crc(&frame[2]));
    // accel xyz
    iam20685_frame_init(&frame[3], IAM20685_REG_ADATA_X, IAM20685_FLAGS_READ, 0, 0, iam20685_spi_crc(&frame[3]));
    iam20685_frame_init(&frame[4], IAM20685_REG_ADATA_Y, IAM20685_FLAGS_READ, 0, 0, iam20685_spi_crc(&frame[4]));
    iam20685_frame_init(&frame[5], IAM20685_REG_ADATA_Z, IAM20685_FLAGS_READ, 0, 0, iam20685_spi_crc(&frame[5]));

    frame[6] = frame_dummy;

    if (!iam20685_send_frames(sensor, frame, response, ioc, 7)) {
        pr_err("update_gryo_accel send fail\n");
        ret = false;
        goto exit;
    }

    if (!iam20685_check_response(response, 7)) {
        pr_err("update_gryo_accel response fail\n");
        ret = false;
        goto exit;
    }

    sensor->g_x = iam20685_frame_data(&response[1]);  // data frome second frame response
    sensor->g_y = iam20685_frame_data(&response[2]);
    sensor->g_z = iam20685_frame_data(&response[3]);
    sensor->a_x = iam20685_frame_data(&response[4]);
    sensor->a_y = iam20685_frame_data(&response[5]);
    sensor->a_z = iam20685_frame_data(&response[6]);

    pr_info("update_gryo_accel success\n");
    pr_info("raw: gyro %d, %d, %d   accel %d, %d, %d\n", sensor->g_x, sensor->g_y, sensor->g_z, sensor->a_x, sensor->a_y, sensor->a_z);
    pr_info("cov: gyro %.02f dps, %.02f dps, %.02f dps   accel %.02f g, %.02f g, %.02f g\n",
        sensor->g_x * 655.0 / 32768,  // default full scale '±655 dps'
        sensor->g_y * 655.0 / 32768,  // 2^15 = 32768
        sensor->g_z * 655.0 / 32768,
        sensor->a_x * 16.384 / 32768,  // default full scale '65.536g'
        sensor->a_y * 16.384 / 32768,
        sensor->a_z * 16.384 / 32768);
    pr_info("timestamp: %lu us\n", (sensor->ts.tv_sec*1000*1000*1000 + sensor->ts.tv_nsec)/1000);

    ret = true;
exit:
    return ret;
#endif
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
#if 0
    iam20685_reg reg = 0;
    pr_debug("enter %s at line %d\n", __func__, __LINE__);

    if (sensor == NULL) {
        pr_err("invalid args\n");
        return false;
    }

    if (sizeof(struct iam20685_frame) != sizeof(uint32_t)) {
        pr_err("struct iam20685_frame size err\n");
        return false;
    }

    // Reset device
    if (!iam20685_reset(sensor, IAM20685_REG_HARD_RESET_MASK)) {
        pr_err("hard reset fail\n");
        return false;
    }

    // Unlock the chip, so we can access regs outside bank0
    if (!iam20685_unlock_chip(sensor)) {
        pr_err("unlock chip fail\n");
        return false;
    }  // this cause bank select to 1, why?

    // ** do anything after deivce unlocked

    // Check Fixed Value
    if (sensor_read_one_reg(sensor, IAM20685_REG_FIXVAL, &reg) && reg == IAM20685_FIX_VALUE) {
        pr_info("check fixvalue should 0x%02x, read 0x%02x, success\n", IAM20685_FIX_VALUE, reg);
    } else {
        pr_err("check fixvalue should 0x%02x, read 0x%02x, fail\n", IAM20685_FIX_VALUE, reg);
        return false;
    }

    // Check WHOAMI value
    if (sensor_read_one_reg(sensor, IAM20685_REG_ID, &reg) && reg == IAM20685_ID) {
        pr_info("check id should 0x%02x, read 0x%02x, success\n", IAM20685_ID, reg);
    } else {
        pr_err("check id should 0x%02x, read 0x%02x, fail\n", IAM20685_ID, reg);
        return false;
    }

    // test REG_TEST
    sensor_write_one_reg(sensor, IAM20685_REG_TEST, 0x1234);
    if (sensor_read_one_reg(sensor, IAM20685_REG_TEST, &reg) && reg == 0x1234) {
        pr_info("test reg check w:0x1234,r:0x%04x, success\n", reg);
    } else {
        pr_err("test reg check w:0x1234,r:0x%04x, fail\n", reg);
        return false;
    }

    // disable capture mdoe
    iam20685_capmode_enable(sensor, 0);

    pr_info("probe sensor <%s> success\n", sensor->name);
    pr_info("\n");
#endif

    return true;
}

static void sensor_release(struct sensor *sensor)
{
#if 0
    pr_debug("enter %s at line %d\n", __func__, __LINE__);
    if (sensor->fd >= 0)
        close(sensor->fd);
    if (sensor->clkfd >= 0)
        close(sensor->clkfd);
#endif
}

struct sensor iam20685 = {
    .name = "iam20685",
    .spi_cfg = {
        .spi_mode = SPI_MODE_0,
        .spi_bits = 8,             // data 8 bits width
        .spi_speed = 2*1000*1000,  // 2MHz
    },
    .probe = sensor_probe,
    .init = sensor_init,
    .update_gryo_accel = sensor_update_gryo_accel,
    .release = sensor_release
};
