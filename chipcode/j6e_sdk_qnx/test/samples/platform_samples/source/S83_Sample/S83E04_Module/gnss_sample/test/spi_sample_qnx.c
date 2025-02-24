// #if defined(__QNXNTO__)
#include <stdint.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <getopt.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/types.h>
#include <unistd.h>
#include <devctl.h>
#include <hw/io-spi.h>

#define SBME1_DEV "/dev/io-spi/spi0/dev0"
#define SBME2_DEV "/dev/io-spi/spi1/dev0"

#define SBME1_CS_GPIO                   (497)
#define SBME2_CS_GPIO                   (502)
#define GPIO_VAL_HI                     (1)
#define GPIO_VAL_LO                     (0)

#define SPI_CLOCK_RATE                  5000000  // 5000000Hz

bool flag = false, flag2 = false;

static int spi_open(const char *name)
{
    int fd, ret = 0;
    fd = open(name, O_RDWR);
    if (fd < 0)
    {
        printf("can't open spi device\n");
        return -1;
    }

    spi_cfg_t spi_cfg = {
        .mode = SPI_MODE_WORD_WIDTH_8 | SPI_MODE_CPHA_0 | SPI_MODE_CPOL_0 | SPI_MODE_BODER_MSB,  /* Word width 8-bit, MSB first, CPOL,CPHA=0,0 SPImode=0, CSPOL_HIGH=0 */
        .clock_rate = SPI_CLOCK_RATE,
    };

    // get drive info
    ret = devctl(fd, DCMD_SPI_GET_DRVINFO, &spi_drvinfo, sizeof(spi_drvinfo), NULL);
    if (ret == -1)
    {
        printf("[%s]Get %s device drvinfo failed\n", LOG_TAG_GNSS, name);
        return (HANDLE)0;
    }
    printf("[%s]Get %s device drvinfo: version=%u name=%s feature=%u verbosity=%u\n",
            LOG_TAG_GNSS,
            name,
            spi_drvinfo.version,
            spi_drvinfo.name,
            spi_drvinfo.feature,
            spi_drvinfo.verbosity);

    // set spi mode
    ret = devctl(fd, DCMD_SPI_SET_CONFIG, &spi_cfg, sizeof(spi_cfg), NULL);
    if (ret == -1)
    {
        printf("[%s]Set %s device config failed\n", LOG_TAG_GNSS, name);
        return (HANDLE)0;
    }

    // get device info
    ret = devctl(fd, DCMD_SPI_GET_DEVINFO, &spi_devinfo, sizeof(spi_devinfo), NULL);
    if (ret == -1)
    {
        printf("[%s]Get %s device devinfo failed\n", LOG_TAG_GNSS, name);
        return (HANDLE)0;
    }
    printf("[%s]Get %s device devinfo: devno=%d name=%s current_clkrate=%u mode=0x%x clock_rate=%u\n",
            LOG_TAG_GNSS,
            name,
            spi_devinfo.devno,
            spi_devinfo.name,
            spi_devinfo.current_clkrate,
            spi_devinfo.cfg.mode,
            spi_devinfo.cfg.clock_rate);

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
    spi_xchng_t *spi_xchng = NULL;
    int ret = 0;

    if (fd < 0)
    {
        printf("spi device does not exist\n");
        return -1;
    }

    unsigned char *tx = (unsigned char *)p_wr;
    unsigned char *rx = (unsigned char *)p_rd;

    spi_xchng = malloc(sizeof(spi_xchng_t) + size);
    if (spi_xchng == NULL)
    {
        printf("[%s]Alloc spi %d device xchng memory failed\n", LOG_TAG_GNSS, (int)h);
        exit(-1);
    }
    spi_xchng->nbytes = size;
    memset(&spi_xchng->data[0], 0, spi_xchng->nbytes);
    memcpy(&spi_xchng->data[0], tx, spi_xchng->nbytes);

    ret = devctl((int)h, DCMD_SPI_DATA_XCHNG, spi_xchng, sizeof(spi_xchng_t) + spi_xchng->nbytes, NULL);
    if (ret == -1)
    {
        printf("[%s]Exchange spi %d device data failed, errno %s\n", LOG_TAG_GNSS, (int)h, strerror(errno));
    }
    else
    {
        /* spi write success */
    }
    memcpy(rx, &spi_xchng->data[0], spi_xchng->nbytes);  // spi_xchng->data after calling DCMD_SPI_DATA_XCHNG has been fulfilled with received buffer

    free(spi_xchng);

    return size;
}

static uint32_t spi_read(int fd, void *p_rd, uint32_t size)
{
    spi_xchng_t *spi_xchng = NULL;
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

    spi_xchng = malloc(sizeof(spi_xchng_t) + size);
    if (spi_xchng == NULL)
    {
        printf("[%s]Alloc spi %d device xchng memory failed\n", LOG_TAG_GNSS, (int)h);
        exit(-1);
    }
    spi_xchng->nbytes = size1;
    memset(&spi_xchng->data[0], 0, spi_xchng->nbytes);
    memcpy(&spi_xchng->data[0], tx, spi_xchng->nbytes);  // fulfill tx buffer with dummy data

    ret = devctl((int)h, DCMD_SPI_DATA_XCHNG, spi_xchng, sizeof(spi_xchng_t) + spi_xchng->nbytes, NULL);
    if (ret == -1)
    {
        printf("[%s]Exchange spi %d device data failed, errno %s\n", LOG_TAG_GNSS, (int)h, strerror(errno));
    }
    else
    {
        /* spi read success */
    }
    memcpy(rx, &spi_xchng->data[0], spi_xchng->nbytes);  // get read buffer we want

    free(spi_xchng);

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

    if(gpio_request(SBME1_CS_GPIO) != 0)
    {
        printf("ME1 gpio %d request failed, errno: %s", SBME1_CS_GPIO, strerror(errno));
    }
    if(gpio_direction_output(SBME1_CS_GPIO, GPIO_VAL_LO) != 0)
    {
        printf("ME1 gpio %d set direction failed, errno: %s", SBME1_CS_GPIO, strerror(errno));
    }
    printf("ME1 gpio %d Direction: %d", SBME1_CS_GPIO, gpio_get_direction(SBME1_CS_GPIO));
    printf("ME1 gpio %d Value: %d", SBME1_CS_GPIO, gpio_get_value(SBME1_CS_GPIO));

    if(gpio_request(SBME2_CS_GPIO) != 0)
    {
        printf("ME2 gpio %d request failed, errno: %s", SBME2_CS_GPIO, strerror(errno));
    }
    if(gpio_direction_output(SBME2_CS_GPIO, GPIO_VAL_LO) != 0)
    {
        printf("ME2 gpio %d set direction failed, errno: %s", SBME2_CS_GPIO, strerror(errno));
    }
    printf("ME2 gpio %d Direction: %d", SBME2_CS_GPIO, gpio_get_direction(SBME2_CS_GPIO));
    printf("ME2 gpio %d Value: %d", SBME2_CS_GPIO, gpio_get_value(SBME2_CS_GPIO));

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

    gpio_free(SBME1_CS_GPIO);
    gpio_free(SBME2_CS_GPIO);

    return 0;
}

// #endif // __QNXNTO__