/************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2016-2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include "spi_imu_test.h"
int is_running = 1;

bool spi_setup(struct spi_cfg *cfg, int fd)
{
    struct spi_cfg cfg_check;
    int ret = 0;

    // spi mode
    ret = ioctl(fd, SPI_IOC_WR_MODE32, &cfg->spi_mode);
    if (ret == -1) {
        pr_warn("can't set spi mode");
        return false;
    }

    ret = ioctl(fd, SPI_IOC_RD_MODE32, &cfg_check.spi_mode);
    if (ret == -1 || cfg->spi_mode != cfg_check.spi_mode) {
        pr_warn("can't get spi mode");
        return false;
    }

    // bits per word
    ret = ioctl(fd, SPI_IOC_WR_BITS_PER_WORD, &cfg->spi_bits);
    if (ret == -1) {
        pr_warn("can't set bits per word");
        return false;
    }

    ret = ioctl(fd, SPI_IOC_RD_BITS_PER_WORD, &cfg_check.spi_bits);
    if (ret == -1 || cfg->spi_bits != cfg_check.spi_bits) {
        pr_warn("can't get bits per word");
        return false;
    }

    // max speed hz
    ret = ioctl(fd, SPI_IOC_WR_MAX_SPEED_HZ, &cfg->spi_speed);
    if (ret == -1) {
        pr_warn("can't set max speed hz");
        return false;
    }

    ret = ioctl(fd, SPI_IOC_RD_MAX_SPEED_HZ, &cfg_check.spi_speed);
    if (ret == -1 || cfg->spi_speed != cfg_check.spi_speed) {
        pr_warn("can't get max speed hz");
        return false;
    }

    pr_info("spi mode: 0x%x\n", cfg->spi_mode);
    pr_info("spi bits per word: %u\n", cfg->spi_bits);
    pr_info("spi max speed: %u Hz (%u kHz)\n", cfg->spi_speed, cfg->spi_speed/1000);
    pr_info("spi setup success\n");

    return true;
}

static uint8_t iam20685_spi_crc(struct iam20685_frame* frame)
{
    int i = 0;
    uint32_t data = (frame->byte << 16) | (frame->data_h << 8) | frame->data_l;
    uint8_t crc     = 0xff;
    uint8_t crc_new = 0x00;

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

int32_t iam20685_frame_data(struct iam20685_frame* frame) {
    return (int32_t)((frame)->data_h << 8 | (frame)->data_l);
}

void dump_frames(struct iam20685_frame* frames, int len)
{
    int i = 0;
    for (i = 0; i < len; i++) {
        pr_info("frame: %04x, crc:%02x, status:%d\n", *(int32_t*)frames, frames->crc, frames->header.status);
        frames++;
    }
}

static bool iam20685_send_frames(
                        struct sensor *sensor,
                        struct iam20685_frame* frames,
                        struct iam20685_frame* response,
                        struct spi_ioc_transfer *ioc,
                        int len)
{
    int i = 0, ret = 0;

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

static bool iam20685_check_response(struct iam20685_frame* rsp, int len)
{
    int i = 0;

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

static bool iam20685_bank_sel(struct sensor *sensor, int bank)
{
    struct iam20685_frame frame_write[2] = {0}, response[2] = {0};
    struct spi_ioc_transfer ioc[2] = { 0 };
    static int oldbank = 99;  // anyway reselect bank at first call
    if (oldbank == bank || bank == IAM20685_REG_BANK_FULL)
        return true;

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

static bool sensor_write_one_reg(struct sensor *sensor, uint32_t reg_offs, iam20685_reg reg_value)
{
    struct iam20685_frame frame_write[2] = {0}, response[2] = {0};
    struct spi_ioc_transfer ioc[2] = { 0 };
    unsigned char offs = IAM20685_REG_OFFS(reg_offs);
    unsigned char bank = IAM20685_REG_BANK(reg_offs);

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

static bool sensor_read_one_reg(struct sensor *sensor, uint32_t reg_offs, iam20685_reg *reg_value)
{
    struct iam20685_frame frame_write[2] = {0}, response[2] = {0};
    struct spi_ioc_transfer ioc[2] = { 0 };
    unsigned char offs = IAM20685_REG_OFFS(reg_offs);
    unsigned char bank = IAM20685_REG_BANK(reg_offs);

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

static bool sensor_change_bits(struct sensor *sensor, uint8_t offs, iam20685_reg bits_mask, iam20685_reg bits_set)
{
    iam20685_reg value;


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

static bool iam20685_reset(struct sensor *sensor, int type)
{
    struct iam20685_frame response = {0};
    struct spi_ioc_transfer ioc = {0};
    iam20685_frame_create(frame, IAM20685_REG_RST_CTL, IAM20685_FLAGS_WRITE, 0, type, iam20685_spi_crc(&frame));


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

static bool iam20685_unlock_chip(struct sensor *sensor)
{
    struct iam20685_frame frame[7] = {0};
    struct iam20685_frame response[7] = {0};
    struct spi_ioc_transfer ioc[7] = {0};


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

static bool iam20685_capmode_enable(struct sensor *sensor, int enable)
{

    if (!sensor_change_bits(sensor, IAM20685_REG_MODE, 0xfff7, enable ? 0x08 : 0x00)) {
        pr_err("set capture mode fail\n");
        return false;
    }
    return true;
}

static bool sensor_init(struct sensor *sensor, char *dev)
{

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
    return true;
}

static bool write_read_test(struct sensor *sensor)
{
    bool ret = false;
	int i = 0;
    struct iam20685_frame frame[14] = {0};
    struct iam20685_frame response[14] = {0};
    struct spi_ioc_transfer ioc[14] = {0};
    clock_gettime(FD_TO_CLOCKID(sensor->clkfd), &sensor->ts);

	for(i = 0; i < 12; i++){
        iam20685_frame_init(&frame[i],i , IAM20685_FLAGS_READ, 0, 0, iam20685_spi_crc(&frame[i]));
	}
	frame[i] = frame_dummy;

    if (!iam20685_send_frames(sensor, frame, response, ioc, i+1)) {
        pr_err("test failed\n");
        ret = false;
        goto exit;
    }

    if (!iam20685_check_response(response, i+1)) {
        pr_err("test failed\n");
        ret = false;
        goto exit;
    }

    if (0xaa55 != (iam20685_frame_data(&response[12]))) {
		pr_err("read id = 0x%x, expected value:0xaa55\n", iam20685_frame_data(&response[12]));  
        pr_err("test failed\n");
	}

    ret = true;
exit:
    return ret;
}

static int sensor_probe(struct sensor *sensor)
{
    iam20685_reg reg = 0;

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

    //do anything after deivce unlocked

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

    return true;
}

static void sensor_release(struct sensor *sensor)
{
    if (sensor->fd >= 0)
        close(sensor->fd);
    if (sensor->clkfd >= 0)
        close(sensor->clkfd);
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
    .write_read_test = write_read_test,
    .release = sensor_release
};

void usage(char *progname) {
    (void)fprintf(stderr,
        "\nusage: %s [options]\n\n"
        "   -d      spi device(default:/dev/spidev0.0)\n"
        "   -t      test count(default:10)\n"
        "   -p      print interval(default:1)\n"
        "   -i      test interval(default:1000ms)\n"
        "   -m      spi mode\n"
        "   -s      spi speed\n"
        "   -h      help message\n"
        "\n",
        progname);
}
void sigint_handler(int sig) {
    if (sig == SIGINT){
        is_running = 0;
		pr_info("stop spi-imu press test\n");
    }
}


int main(int argc, char **argv){
    int ret;
    int opt;
	int test_cycle = 10;/*expected test count*/
	int test_count = 0; /*already test count*/
	int print_cycle = 1; /*info print interval*/
	int spi_mode = 0;
	int spi_speed = 2000000;
	int test_interval = 1000;/*default: 1000ms*/
	struct sensor * sensor = &iam20685;
	char *dev = "/dev/spidev0.0";
    char *optstring = (char *)"d:t:i:p:m:s:h";

    signal(SIGINT, sigint_handler);
	while ((opt = getopt(argc, argv, optstring)) != -1) {
        switch (opt) {
        case 'd':
			dev = optarg;
            break;
        case 't':
            test_cycle = atoi(optarg);
            break;
        case 'p':
			print_cycle = atoi(optarg);
            break;
        case 'm':
            spi_mode = atoi(optarg);
			break;
        case 's':
            spi_speed = atoi(optarg);
			break;
        case 'i':
            test_interval = atoi(optarg);
			break;
        case 'h':
            usage(argv[0]);
            return 0;
        }
    }

    if (!(sensor->init != NULL && sensor->init(sensor, dev) == true)) {
        pr_err("sensor init fail\n");
        goto exit;
    }

    if (!(sensor->probe != NULL && sensor->probe(sensor) == true)) {
        pr_err("sensor probe fail\n");
        goto exit;
    }

    while (is_running == 1 && test_count <= test_cycle) {
        if (sensor->write_read_test) {
            ret = sensor->write_read_test(sensor);
            if (ret == false)
            {
                pr_err("SPI press test failed\n");
                goto exit;
            }
			else
			{
				if( test_count % print_cycle == 0) {
			        pr_info("test cycle:%d succeed...\n",test_count);
				}
			}
            usleep(1000 * test_interval);
			test_count++;
        } else {
		    pr_err("write_read_test() is NULL\n");
            goto exit;
		}
    }
exit:
    if (sensor && sensor->release) {
        sensor->release(sensor);
    }
err:
    return ret ? 0 : -1;
}
