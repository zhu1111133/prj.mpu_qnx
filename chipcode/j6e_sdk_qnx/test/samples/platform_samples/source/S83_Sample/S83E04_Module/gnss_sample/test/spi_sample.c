#include <stdint.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <getopt.h>
#include <fcntl.h>
#include <time.h>
#include <sys/ioctl.h>
#include <linux/ioctl.h>
#include <sys/stat.h>
#include <linux/types.h>
#include <linux/spi/spidev.h>
#include <termios.h>
#include <pthread.h>
#include <errno.h>

#define SBME1_DEV "/dev/spidev0.0"
#define SBME2_DEV "/dev/spidev1.0"

#define GPIO_EXPORT_DIR                 "/sys/class/gpio"
#define GNSS_GPIO_PATH_BUFF_LENGTH      (64)
#define GPIO_DIR_OUT                    "out"
#define GPIO_DIR_IN                     "in"
#define GPIO_VAL_HI                     "1"
#define GPIO_VAL_LO                     "0"

#define SBME1_CS_GPIO                   (497)
#define SBME2_CS_GPIO                   (502)
#define GNSS_CS_1                       "/sys/class/gpio/gpio497/value"
#define GNSS_CS_2                       "/sys/class/gpio/gpio502/value"

/* spi default configuration */
static uint32_t mode = 0;
static uint8_t bits = 8;
static uint32_t speed = 5000000;  // set speed to 5M Hz for test

bool flag = false, flag2 = false;

static bool gpio_export(uint32_t gpio, char *direction, char *value)
{
    int ret, fd, len;
    bool export = false;
    char buf[GNSS_GPIO_PATH_BUFF_LENGTH], val[1], rd_buf[8], tmp_buf[GNSS_GPIO_PATH_BUFF_LENGTH];

    /* if has export done ? */
    snprintf(buf, sizeof(buf), GPIO_EXPORT_DIR "/gpio%d", gpio);
    printf("gpio node %s\n", buf);
    ret = access(buf, F_OK);
    if (ret == 0)
    {
        printf("gpio %s has already existed\n", buf);
        export = true;
    }

    if (!export)
    {
        fd = open(GPIO_EXPORT_DIR "/export", O_WRONLY);
        if (fd < 0)
        {
            printf("gpio/export %d open failed %d\n", gpio, fd);
            return export;
        }

        len = snprintf(buf, sizeof(buf), "%d", gpio);
        ret = write(fd, buf, len);
        if (ret != len)
        {
            printf("gpio/export %d write failed %d\n", gpio, ret);
        }
        else
        {
            export = true;
        }
        printf("gpio buf %s\n", buf);
        close(fd);
    }

    if (export)
    {
        snprintf(tmp_buf, sizeof(tmp_buf), GPIO_EXPORT_DIR "/gpio%d/direction", gpio);
        printf("gpio direction node %s\n", tmp_buf);
        fd = open(tmp_buf, O_RDWR);
        if (fd < 0)
        {
            printf("direction open failed %d\n", fd);
            return false;
        }
        if (!strcmp(direction, GPIO_DIR_OUT) && !strcmp(direction, GPIO_DIR_IN))
        {
            printf("direction illegal %s\n", direction);
            close(fd);
            return false;
        }
        len = sizeof(direction);
        ret = write(fd, direction, len);
        if (ret != len)
        {
            printf("gpio %d write direction %s failed %d\n", gpio, direction, ret);
            export = false;
        }
        len = sizeof(rd_buf);
        ret = read(fd, rd_buf, len);
        printf("gpio direction read %s\n", rd_buf);
        close(fd);
    }
    else
    {
        printf("gpio direction config failed %d\n", export);
    }

    if (export)
    {
        snprintf(tmp_buf, sizeof(tmp_buf), GPIO_EXPORT_DIR "/gpio%d/value", gpio);
        printf("gpio value node %s\n", tmp_buf);
        fd = open(tmp_buf, O_RDWR);
        if (fd < 0)
        {
            printf("value open failed %d\n", fd);
            return false;
        }
        if (!strcmp(value, GPIO_VAL_HI) && !strcmp(value, GPIO_VAL_LO))
        {
            printf("value illegal %s\n", value);
            close(fd);
            return false;
        }
        len = sizeof(value);
        ret = write(fd, value, len);
        if (ret != len)
        {
            printf("gpio %d write value %s failed %d\n", gpio, value, ret);
            export = false;
        }
        len = sizeof(val);
        ret = read(fd, val, len);
        printf("gpio value read %s\n", val);
        close(fd);
    }
    else
    {
        printf("gpio value config failed %d\n", export);
    }

    return export;
}

static bool gpio_unexport(uint32_t gpio)
{
    int ret, fd, len;
    bool export = false;
    char buf[GNSS_GPIO_PATH_BUFF_LENGTH];

    /* if has export done ? */
    snprintf(buf, sizeof(buf), GPIO_EXPORT_DIR "/gpio%d", gpio);
    printf("gpio unexport node %s\n", buf);
    ret = access(buf, F_OK);
    if (ret != 0)
    {
        printf("gpio %s does not existed\n", buf);
        export = true;
    }

    if (!export)
    {
        fd = open(GPIO_EXPORT_DIR "/unexport", O_WRONLY);
        if (fd < 0)
        {
            printf("gpio/unexport %d open failed %d\n", gpio, fd);
            return export;
        }

        len = snprintf(buf, sizeof(buf), "%d", gpio);
        ret = write(fd, buf, len);
        if (ret != len)
        {
            printf("gpio/unexport %d write failed %d\n", gpio, ret);
        }
        else
        {
            export = true;
        }
        close(fd);
    }

    return export;
}

static int spi_open(const char *name)
{
    int fd, ret = 0;
    fd = open(name, O_RDWR);
    if (fd < 0)
    {
        printf("can't open spi device\n");
        return -1;
    }

    // set spi mode
    ret = ioctl(fd, SPI_IOC_WR_MODE32, &mode);
    if (ret == -1)
        printf("can't set spi mode\n");

    ret = ioctl(fd, SPI_IOC_RD_MODE32, &mode);
    if (ret == -1)
        printf("can't get spi mode\n");

    // set bits per word
    ret = ioctl(fd, SPI_IOC_WR_BITS_PER_WORD, &bits);
    if (ret == -1)
        printf("can't set bits per word\n");

    ret = ioctl(fd, SPI_IOC_RD_BITS_PER_WORD, &bits);
    if (ret == -1)
        printf("can't get bits per word\n");

    // set max speed
    ret = ioctl(fd, SPI_IOC_WR_MAX_SPEED_HZ, &speed);
    if (ret == -1)
        printf("can't set max speed hz\n");

    ret = ioctl(fd, SPI_IOC_RD_MAX_SPEED_HZ, &speed);
    if (ret == -1)
        printf("can't get max speed hz\n");

    printf("spi mode: 0x%x\n", mode);
    printf("bits per word: %d\n", bits);
    printf("max speed: %d Hz (%d KHz)\n", speed, speed/1000);

    return fd;
}

static void spi_close(int fd)
{
    close(fd);
}

static uint32_t spi_write(int fd, const void *p_wr, const void *p_rd, uint32_t size)
{
    int ret = 0;

    if (fd < 0)
    {
        printf("spi device does not exist\n");
        return -1;
    }

    unsigned char *tx = (unsigned char *)p_wr;
    unsigned char *rx = (unsigned char *)p_rd;

    struct spi_ioc_transfer tr = {
        .tx_buf = (unsigned long)tx,
        .rx_buf = (unsigned long)rx,
        .len = size,
        .delay_usecs = 0,
        .speed_hz = speed,
        .bits_per_word = bits,
    };

    ret = ioctl(fd, SPI_IOC_MESSAGE(1), &tr);
    if (ret < 1)
    {
		printf("can't send spi message\n");
        return -1;
	}
    else
    {
        /* spi write success */
    }

    return size;
}

static uint32_t spi_read(int fd, void *p_rd, uint32_t size)
{
    int ret = 0;

    if (fd < 0)
    {
        printf("spi device does not exist\n");
        return -1;
    }

    /* setup a dummy 0xFF buffer to perform a read with dummy write */
    unsigned char *tmpBuf[size];
    memset(tmpBuf, 0xFF, sizeof(tmpBuf));
    unsigned char *rx = (unsigned char *)p_rd;

    struct spi_ioc_transfer tr = {
        .tx_buf = (unsigned long)tmpBuf,
        .rx_buf = (unsigned long)rx,
        .len = size,
        .delay_usecs = 0,
        .speed_hz = speed,
        .bits_per_word = bits,
    };

    ret = ioctl(fd, SPI_IOC_MESSAGE(1), &tr);
    if (ret < 1)
    {
		printf("can't send spi message\n");
        return -1;
	}
    else
    {
        /* spi read success */
    }

    return size;
}

uint32_t TIME_GET(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint32_t)(ts.tv_sec * 1000 + (ts.tv_nsec + 999999) / 1000000);
}

void *spi0_thread(void*)
{
    int fd, ret = 0;
    char tx[1024];
    char rx[1024];
    uint32_t time;

    fd = spi_open(SBME1_DEV);
    if (fd < 0)
    {
        printf("spi device 0 open failed, ret %d\n", fd);
        return NULL;
    }

    memset(tx, 0xFF, sizeof(tx));
    for(int i=0;i<2000;i++)
    {
        time = TIME_GET();
        ret = spi_write(fd, tx, rx, sizeof(tx));
        if (ret < 0)
            printf("spi0 write failed, ret %d\n", ret);
        else
            printf("spi0 successfully write bytes %d, time %u ms\n", ret, (TIME_GET() - time));

        memset(rx, 0x0, sizeof(rx));
        time = TIME_GET();
        ret = spi_read(fd, rx, sizeof(rx));
        if (ret < 0)
            printf("spi0 read failed, ret %d\n", ret);
        else
            printf("spi0 successfully read bytes %d, time %u ms\n", ret, (TIME_GET() - time));

        usleep(1000);
    }

    if (fd >= 0)
        spi_close(fd);

    flag = true;

    return NULL;
}

void *spi1_thread(void*)
{
    int fd, ret = 0;
    char tx[1024];
    char rx[1024];
    uint32_t time;

    fd = spi_open(SBME2_DEV);
    if (fd < 0)
    {
        printf("spi device 1 open failed, ret %d\n", fd);
        return NULL;
    }

    memset(tx, 0xFF, sizeof(tx));
    for(int i=0;i<2000;i++)
    {
        time = TIME_GET();
        ret = spi_write(fd, tx, rx, sizeof(tx));
        if (ret < 0)
            printf("spi1 write failed, ret %d\n", ret);
        else
            printf("spi1 successfully write bytes %d, time %u ms\n", ret, (TIME_GET() - time));

        memset(rx, 0x0, sizeof(rx));
        time = TIME_GET();
        ret = spi_read(fd, rx, sizeof(rx));
        if (ret < 0)
            printf("spi1 read failed, ret %d\n", ret);
        else
            printf("spi1 successfully read bytes %d, time %u ms\n", ret, (TIME_GET() - time));

        usleep(1000);
    }

    if (fd >= 0)
        spi_close(fd);

    flag2 = true;

    return NULL;
}

int main(void)
{
    int cs_fd, cs_fd2, ret = 0;
    pthread_t worker, worker2;

    ret = (int)gpio_export(SBME1_CS_GPIO, GPIO_DIR_OUT, GPIO_VAL_LO);
    ret = (int)gpio_export(SBME2_CS_GPIO, GPIO_DIR_OUT, GPIO_VAL_LO);
    cs_fd = open(GNSS_CS_1, O_WRONLY);
    cs_fd2 = open(GNSS_CS_2, O_WRONLY);
    if ((cs_fd < 0) || (cs_fd2 < 0))
    {
        printf("can't open cs_fd %d or cs_fd2 %d, %s\n", cs_fd, cs_fd2, strerror(errno));
    }

    ret = pthread_create(&worker, NULL, spi0_thread, NULL);
	if (ret)
    {
		printf("failed to create worker thread1: %s\n", strerror(ret));
		return -1;
	}
    ret = pthread_create(&worker2, NULL, spi1_thread, NULL);
	if (ret)
    {
		printf("failed to create worker thread2: %s\n", strerror(ret));
		return -1;
	}

    while (!flag || !flag2)
    {
        // waiting...
        sleep(1);
    }

    if (cs_fd >= 0)
    {
        close(cs_fd);
        cs_fd = -1;
    }
    if (cs_fd2 >= 0)
    {
        close(cs_fd2);
        cs_fd2 = -1;
    }

    ret = (int)gpio_unexport(SBME1_CS_GPIO);
    ret = (int)gpio_unexport(SBME2_CS_GPIO);

    return 0;
}