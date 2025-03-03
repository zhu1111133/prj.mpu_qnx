/*
 *spidev_test.c

 * SPI testing utility (using spidev driver)
 *
 * Copyright (c) 2007  MontaVista Software, Inc.
 * Copyright (c) 2007  Anton Vorontsov <avorontsov@ru.mvista.com>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License.
 *
 * Cross-compile with cross-gcc -I/path/to/cross-kernel/include
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <getopt.h>
#include <time.h>

#include <signal.h>
#include <stdint.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/types.h>
#include <linux/spi/spidev.h>

#define ARRAY_SIZE(a) (sizeof(a) / sizeof((a)[0]))
#define IAM20685_WHO_AM_I       0x0B
#define BANK_SEL_REG      		0x1F  /* [15:0] bank_select, Default: 0x0000 */
#define RESET_SOFT_MASK    0x1
#define RESET_HARD_MASK    0x1
#define RESET_SOFT_POS    1
#define RESET_HARD_POS    2
#define RESET_CONTROL_REG    0x18
static void pabort(const char *s)
{
	perror(s);
	abort();
}

enum inv_reg_rw {
  INV_REG_R,
  INV_REG_W
};

enum inv_iam_rst_type {
  INV_RST_NONE,
  INV_RST_SOFT,
  INV_RST_HARD,
  INV_RST_MAX
};

static const char *device = "/dev/spidev0.0";
static uint8_t mode = 0;
static uint8_t bits = 8;
static uint32_t speed = 100000;
static uint16_t delay = 0;

static char tx[1024] = {0};
static char rx[1024] = {0};

static int transfer(int fd, const char* buf, size_t len)
{
	int ret;
	memset(tx, 0, 1024);
	memset(rx, 0, 1024);

	memcpy(tx, buf, len);
  /*
	uint8_t tx[] = {
	0xEE, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
	0x40, 0x00, 0x00, 0x00, 0x00, 0x95,
	0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
	0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
	0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
	0xDE, 0xAD, 0xBE, 0xEF, 0xBA, 0xAD,
	0xF0, 0x0D,
	};

	uint8_t rx[ARRAY_SIZE(tx)] = {0, };
	*/
	struct spi_ioc_transfer tr = {
		.tx_buf = (unsigned long)tx,
		.rx_buf = (unsigned long)rx,
		/*  .len = ARRAY_SIZE(tx),*/
		.len = 4,
		.delay_usecs = delay,
		.speed_hz = speed,
		.bits_per_word = bits,
		.cs_change = 1,
	};
	ret = ioctl(fd, SPI_IOC_MESSAGE(1), &tr);
	if (ret < 1)
		pabort("can't send spi message");

	if (ret != tr.len) {
    	fprintf(stderr, "Error: We read %d instead %d", tr.len, ret);
    	ret = -1;
    	goto exit;
  	}

  	return 0;

exit:
	return ret;
}

static void print_usage(const char *prog)
{
	printf("Usage: %s [-DsbdlHOLC3]\n", prog);
	puts("  -D --device   device to use (default /dev/spidev1.1)\n"
		"  -s --speed    max speed (Hz)\n"
		"  -d --delay    delay (usec)\n"
		"  -b --bpw      bits per word \n"
		"  -l --loop     loopback\n"
		"  -H --cpha     clock phase\n"
		"  -O --cpol     clock polarity\n"
		"  -L --lsb      least significant bit first\n"
		"  -C --cs-high  chip select active high\n"
		"  -3 --3wire    SI/SO signals shared\n");
	exit(1);
}

static void parse_opts(int argc, char *argv[])
{
	while (1) {
	static const struct option lopts[] = {
		{ "device",  1, 0, 'D' },
		{ "speed",   1, 0, 's' },
		{ "delay",   1, 0, 'd' },
		{ "bpw",     1, 0, 'b' },
		{ "loop",    0, 0, 'l' },
		{ "cpha",    0, 0, 'H' },
		{ "cpol",    0, 0, 'O' },
		{ "lsb",     0, 0, 'L' },
		{ "cs-high", 0, 0, 'C' },
		{ "3wire",   0, 0, '3' },
		{ "no-cs",   0, 0, 'N' },
		{ "ready",   0, 0, 'R' },
		{ NULL, 0, 0, 0 },
	};
	int c;
	c = getopt_long(argc, argv, "D:s:d:b:lHOLC3NR", lopts, NULL);
	if (c == -1)
		break;
	switch (c) {
		case 'D':
			device = optarg;
			break;
		case 's':
			speed = atoi(optarg);
			break;
		case 'd':
			delay = atoi(optarg);
			break;
		case 'b':
			bits = atoi(optarg);
			break;
		case 'l':
			mode |= SPI_LOOP;
			break;
		case 'H':
			mode |= SPI_CPHA;
			break;
		case 'O':
			mode |= SPI_CPOL;
			break;
		case 'L':
			mode |= SPI_LSB_FIRST;
			break;
		case 'C':
			mode |= SPI_CS_HIGH;
			break;
		case '3':
			mode |= SPI_3WIRE;
			break;
		case 'N':
			mode |= SPI_NO_CS;
			break;
		case 'R':
			mode |= SPI_READY;
			break;
		default:
			print_usage(argv[0]);
			break;
		}
	}
}
void spi_init(int fd)
{
/*
* spi mode
*/
	int ret = 0;
	ret = ioctl(fd, SPI_IOC_WR_MODE, &mode);
	if (ret == -1)
		pabort("can't set spi mode");

	ret = ioctl(fd, SPI_IOC_RD_MODE, &mode);
	if (ret == -1)
		pabort("can't get spi mode");

/*
* bits per word
*/
	ret = ioctl(fd, SPI_IOC_WR_BITS_PER_WORD, &bits);
	if (ret == -1)
		pabort("can't set bits per word");

	ret = ioctl(fd, SPI_IOC_RD_BITS_PER_WORD, &bits);
	if (ret == -1)
		pabort("can't get bits per word");

/*
* max speed hz
*/
	ret = ioctl(fd, SPI_IOC_WR_MAX_SPEED_HZ, &speed);
	if (ret == -1)
		pabort("can't set max speed hz");

	ret = ioctl(fd, SPI_IOC_RD_MAX_SPEED_HZ, &speed);
	if (ret == -1)
		pabort("can't get max speed hz");

	return;
}

uint8_t get_crc(uint32_t data) {
  int i;
  uint8_t crc = 0xff;
  uint8_t crc_new = 0x00;
  /* Generate CRC following datasheet */
  /* The implementation is strictly following the datasheet
    * even though there is a space for optimization.
    */
  for (i = 23; i >= 0; i--) {
    /* CRC_New[7] = CRC[6] */
    crc_new =  (uint8_t)0x80 & (crc << 1);
    /* CRC_New[6] = CRC[5] */
    crc_new |= (uint8_t)0x40 & (crc << 1);
    /* CRC_New[5] = CRC[4] */
    crc_new |= (uint8_t)0x20 & (crc << 1);
    /* CRC_New[4] = CRC[3] ^ CRC[7] */
    crc_new |= (uint8_t)0x10 & ((crc << 1) ^ (crc >> 3));
    /* CRC_New[3] = CRC[2] ^ CRC[7] */
    crc_new |= (uint8_t)0x08 & ((crc << 1) ^ (crc >> 4));
    /* CRC_New[2] = CRC[1] ^ CRC[7] */
    crc_new |= (uint8_t)0x04 & ((crc << 1) ^ (crc >> 5));
    /* CRC_New[1] = CRC[0] */
    crc_new |= (uint8_t)0x02 & (crc << 1);
    /* CRC_New[0] = Input_data[i] ^ CRC[7] */
    crc_new |= (uint8_t)0x01 & ((uint8_t)(data >> (uint32_t)i) ^ (crc >> 7));
    crc = crc_new;
  }
  crc = crc ^ (uint8_t)0xff;
  return crc;
}

int check_crc(uint32_t data) {
  int ret = 0;
  uint8_t crc;

  crc = get_crc(data >> 8);
  if (crc != (uint8_t)(data & (uint32_t)0xff)) {
    ret = -1;
  }

  return ret;
}

int check_rsp(uint32_t data) {
  int ret = 0;
  uint8_t status;

  status = (uint8_t)(data >> 24) & (uint8_t)0x3;

  if (status != (uint8_t)1) {
    ret = -1;
  }

  return ret;
}

static int spi_write(int fd, const char* buf, size_t len)
{
	int ret = 0;
	ret = transfer(fd, buf, len);
	return ret;
}

static int spi_read(int fd, char* buf, size_t len)
{
	int ret = 0;
	memcpy(buf, rx, len);
	return ret;
}

static int imu_spi_transmit(int fd, uint32_t *cmd, uint32_t *rsp, int len) {
  int ret = 0, i, t, shift;
  // send data 4 bytes
  // // read data 4 bytes
  // uint32_t res = 0;
  uint8_t tx_buff[4];
  uint8_t rx_buff[4];

  for (i = 0; i < len; i++) {
    //printf("cmd: %08x\n", cmd[i]);
    for (t = 0; t < 4; t++) {
      shift = 24 - (t * 8);
      tx_buff[t] = (uint8_t)(cmd[i] >> (uint32_t)shift);
    }

    ret = spi_write(fd, (const char*)tx_buff, 4);
    ret |= spi_read(fd, (char*)rx_buff, 4);

    if (ret == 0) {
      rsp[i] = 0;
      for (t = 0; t < 4; t++) {
        shift = 24 - (t * 8);
        rsp[i] |= (uint32_t)rx_buff[t] << (uint32_t)shift;
      }
      //printf("rsp: %08x\n", rsp[i]);
      if (check_crc(rsp[i]) != 0) {
        printf("cmd: %08x rsp: %08x crc cal: %0x check crc failed!\n",
             cmd[i], rsp[i], get_crc(rsp[i] >> 8));
				// imu_get_regs_data();
      }
    }
  }
  return ret;
}

static int get_cmd(uint8_t offset, uint16_t data, enum inv_reg_rw rw)
{
  uint32_t cmd;

  /* data is 0 for read command */
  if (rw != INV_REG_W) {
    data = 0;
  }

  cmd = ((uint32_t)rw << 31)      & (uint32_t)0x80000000;
  cmd |= ((uint32_t)offset << 26) & (uint32_t)0x7c000000;
  cmd |= ((uint32_t)data << 8)    & (uint32_t)0x00ffff00;
  cmd |= get_crc(cmd >> 8)        & (uint32_t)0x000000ff;

  return cmd;
}

static int read_reg(int fd, uint8_t reg, uint16_t *wdata, uint16_t *rdata, enum inv_reg_rw rw)
{
	int ret;
	uint32_t cmd;
	uint32_t rsp = 0;
	do {
		/* send cmd */
		cmd = get_cmd(reg, *wdata, rw);
		ret = imu_spi_transmit(fd, &cmd, &rsp, 1);
		if (ret != 0) {
			break;
		}

		/* dummy to receive read data */
		rsp = 0;
		cmd = get_cmd(BANK_SEL_REG, 0, INV_REG_R);
		ret = imu_spi_transmit(fd, &cmd, &rsp, 1);
		if (ret != 0) {
			break;
		}

		/* check response */
		ret = check_rsp(rsp);
		if (ret != 0) {
			break;
		}

		/* read data */
		*rdata = (uint16_t)(rsp >> 8) & (uint16_t)0xffff;
	} while (0);


  	return ret;
}

static int get_device_id(int fd, uint16_t *val)
{
	int ret = 0;
	uint16_t wdata = 0;
	ret = read_reg(fd, IAM20685_WHO_AM_I, &wdata, val, INV_REG_R);
	return ret;
}

int reset(int fd, enum inv_iam_rst_type type) {
  int ret;
  uint32_t cmd, rsp;
  uint16_t wdata = 0;

  printf("chip reset type= %d\n", type);

  switch (type) {
  case INV_RST_SOFT:
    wdata = (uint16_t)RESET_SOFT_MASK << (uint16_t)RESET_SOFT_POS;
    break;
  case INV_RST_HARD:
    wdata = (uint16_t)RESET_HARD_MASK << (uint16_t)RESET_HARD_POS;
    break;
  default:
    /* do nothing */
    break;
  }

  if ((type == INV_RST_SOFT) || (type == INV_RST_HARD)) {
    /* send reset command */
    cmd = get_cmd(RESET_CONTROL_REG, wdata, INV_REG_W);
    ret = imu_spi_transmit(fd ,&cmd, &rsp, 1);
  } else {
    ret = -1;
  }

  /* no response check as this is reset */
  return ret;
}

int imu_set_bank(int fd, uint16_t bank) {
	int ret;
	uint16_t wdata;
	uint16_t rdata;

	wdata = bank;
	ret = read_reg(fd, BANK_SEL_REG, &wdata, &rdata, INV_REG_W);

	return ret;
}

int main(int argc, char *argv[])
{
	int fd = 0;
	int ret = 0;
	uint32_t cmd;
	uint32_t rsp;
	uint16_t device_id = 0;


	fd = open(device, O_RDWR);
	if (fd < 0)
		pabort("can't open device");

	parse_opts(argc, argv);
	spi_init(fd);

	//hobot::spConfig config;
	//初始化imu_config
	printf("spi mode: %d\n", mode);
	printf("bits per word: %d\n", bits);
	printf("max speed: %d Hz (%d KHz)\n", speed, speed/1000);

	/* set bank 0 */
	cmd = get_cmd(BANK_SEL_REG, 0, INV_REG_R);
	ret = imu_spi_transmit(fd, &cmd, &rsp, 1);
	if (ret != 0) {
		printf("get spi transmit error");
		return 0;
	}

	/* reset */
	ret = reset(fd, INV_RST_HARD);
	usleep(300000); /* 200ms is from power-up */
	if (ret != 0) {
		printf("reset failed!");
		return 0;
	} else {
		printf("reset success!\n");
	}

	ret |= imu_set_bank(fd, 0);

	//读取device_id
	get_device_id(fd, &device_id);
	printf("device id: 0x%.4X\n", device_id);
	close(fd);
	return 0;
}
