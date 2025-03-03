/************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2016-2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <linux/spi/spidev.h>
#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>
#include <string.h>
#include <time.h>
#include <signal.h>
#include <limits.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <ctype.h>
#include <math.h>
#include <stdint.h>

#define pr_err(fmt, ...)     printf("[ERR] spi: "fmt, ## __VA_ARGS__)
#define pr_debug(fmt, ...)   printf("[DBG] spi: "fmt, ## __VA_ARGS__)
#define pr_verbose(fmt, ...) printf("[VER] spi: "fmt, ## __VA_ARGS__)
#define pr_warn(fmt, ...)    printf("[WARN] spi war: "fmt, ## __VA_ARGS__)
#define pr_fatal(fmt, ...)   printf("[FATAL] spi: "fmt, ## __VA_ARGS__)
#define pr_info(fmt, ...)    printf("[INFO] spi: "fmt, ## __VA_ARGS__)
#define pr_raw(fmt, ...)    printf(fmt, ## __VA_ARGS__)

#define true 1
#define false 0
typedef int bool;

#define CLOCKFD 3
#define FD_TO_CLOCKID(fd)       ((clockid_t)((((uint32_t)~(fd)) << 3) | CLOCKFD))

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

struct spi_cfg {
    uint32_t spi_mode;  // modes like SPI_MODE_0 ..
    uint8_t spi_bits;   // 8bits / 16bits ...
    uint32_t spi_speed; // spi clock
};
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

// dummy frame for read data back (can be any harmless command)
iam20685_frame_create(frame_dummy, IAM20685_REG_BANKSEL, IAM20685_FLAGS_READ, 0, 0, 0xAD);

/**
 * @brief construct one structure in every sensor driver
 *
 */
struct sensor {
    char *name;  // sensor name, can match sensor with this
    int clkfd;   // get system time with this clock
    char buspath[PATH_MAX];  // spi device path
    int fd;         // opend spi bus device
    struct spi_cfg spi_cfg;  // spi configs
    bool (*probe)(struct sensor *);  // sensor probe - explicit call this in user code
    bool (*init)(struct sensor *, char *dev); // sensor init - explicit call this in user code
    void (*release)(struct sensor *);  // release resource  - explicit call this in user code
    bool (*write_read_test)(struct sensor *);  // fetch sensor data - explicit call this in user code
    struct timespec ts;  // timestamp when the last sensor data fetched
    int32_t g_x;  // gyroscope
    int32_t g_y;
    int32_t g_z;
    int32_t a_x;  // accelerometer
    int32_t a_y;
    int32_t a_z;
};
