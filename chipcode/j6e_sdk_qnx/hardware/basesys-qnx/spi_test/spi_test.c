#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>
#include <devctl.h>
#include <hw/io-spi.h>

#define WORDWIDTH 8
#define BUFFERLEN 10

int main(int argc, char **argv)
{
    int ret = 0;
    int fd = -1;
    int i = 0;
    char *dev = NULL;
    int xchng_bytes = 2;
    spi_drvinfo_t spi_drvinfo;
    spi_devinfo_t spi_devinfo;
    spi_cfg_t spi_cfg = {
        .mode = 0x708,  /* Word width 8-bit, MSB first, CPOL,CPHA=1,1 SPImode=3, CSPOL_HIGH=0 */
        .clock_rate = 5000000,  /* 5000000Hz */
    };
    spi_xchng_t *spi_xchng = NULL;

    /* ASM330LHHTR on target /dev/io-spi/spi0/dev0 */
    printf("ASM330LHHTR on target /dev/io-spi/spi0/dev0\n");
    dev = "/dev/io-spi/spi0/dev0";
    fd = open(dev, O_RDWR);
    if(fd == -1) {
        printf("Open %s device failed\n", dev);
        exit(-1);
    }
    printf("Open %s device successed\n", dev);

    ret = devctl(fd, DCMD_SPI_GET_DRVINFO, &spi_drvinfo, sizeof(spi_drvinfo), NULL);
    if (ret == -1) {
        printf("Get %s device drvinfo failed\n", dev);
        exit(-1);
    }
    printf("Get %s device drvinfo: version=%u name=%s feature=%u verbosity=%u\n",
            dev,
            spi_drvinfo.version,
            spi_drvinfo.name,
            spi_drvinfo.feature,
            spi_drvinfo.verbosity);

    ret = devctl(fd, DCMD_SPI_SET_CONFIG, &spi_cfg, sizeof(spi_cfg), NULL);
    if (ret == -1) {
        printf("Set %s device config failed\n", dev);
        exit(-1);
    }
    printf("Set %s device config: mode=0x%x clock_rate=%u\n",
            dev,
            spi_cfg.mode,
            spi_cfg.clock_rate);

    ret = devctl(fd, DCMD_SPI_GET_DEVINFO, &spi_devinfo, sizeof(spi_devinfo), NULL);
    if (ret == -1) {
        printf("Get %s device devinfo failed\n", dev);
        exit(-1);
    }
    printf("Get %s device devinfo: devno=%d name=%s current_clkrate=%u mode=0x%x clock_rate=%u\n",
            dev,
            spi_devinfo.devno,
            spi_devinfo.name,
            spi_devinfo.current_clkrate,
            spi_devinfo.cfg.mode,
            spi_devinfo.cfg.clock_rate);

    /* test 1.1: read register 0x0f on SPI target ASM330LHHTR on target /dev/io-spi/spi0/dev0 */
    /* returned first data is invalid, returned second data is 0x6b (expected) */
    printf("test 1.1: read register 0x0f on SPI target ASM330LHHTR on target /dev/io-spi/spi0/dev0\n");
    printf("returned first data is invalid, returned second data is 0x6b (expected)\n");
    spi_xchng = malloc(sizeof(spi_xchng_t) + xchng_bytes);
    if (spi_xchng == NULL) {
        printf("Alloc %s device xchng memory failed\n", dev);
        exit(-1);
    }
    spi_xchng->nbytes = xchng_bytes;
    spi_xchng->data[0] = 0x8f;
    spi_xchng->data[1] = 0xff;
    printf("Data sent: 0x%x 0x%x\n", spi_xchng->data[0], spi_xchng->data[1]);
    ret = devctl(fd, DCMD_SPI_DATA_XCHNG, spi_xchng, sizeof(spi_xchng_t) + spi_xchng->nbytes, NULL);
    if (ret == -1) {
        printf("Exchange %s device data failed\n", dev);
    }
    printf("Data recv: 0x%x 0x%x\n", spi_xchng->data[0], spi_xchng->data[1]);

    /* test 1.2: write and read register 0x02 on SPI target ASM330LHHTR /dev/io-spi/spi0/dev0 */
    /* read register 0x02 */
    printf("test 1.2: write and read register 0x02 on SPI target ASM330LHHTR /dev/io-spi/spi0/dev0\n");
    printf("read register 0x02\n");
    spi_xchng->nbytes = xchng_bytes;
    spi_xchng->data[0] = 0x82;
    spi_xchng->data[1] = 0xff;
    printf("Data sent: 0x%x 0x%x\n", spi_xchng->data[0], spi_xchng->data[1]);
    ret = devctl(fd, DCMD_SPI_DATA_XCHNG, spi_xchng, sizeof(spi_xchng_t) + spi_xchng->nbytes, NULL);
    if (ret == -1) {
        printf("Exchange %s device data failed\n", dev);
    }
    printf("Data recv: 0x%x 0x%x\n", spi_xchng->data[0], spi_xchng->data[1]);

    /* write register 0x02 with value 0x4f */
    printf("write register 0x02 with value 0x4f\n");
    spi_xchng->nbytes = xchng_bytes;
    spi_xchng->data[0] = 0x02;
    spi_xchng->data[1] = 0x4f;
    printf("Data sent: 0x%x 0x%x\n", spi_xchng->data[0], spi_xchng->data[1]);
    ret = devctl(fd, DCMD_SPI_DATA_XCHNG, spi_xchng, sizeof(spi_xchng_t) + spi_xchng->nbytes, NULL);
    if (ret == -1) {
        printf("Exchange %s device data failed\n", dev);
    }
    printf("Data recv: 0x%x 0x%x\n", spi_xchng->data[0], spi_xchng->data[1]);

    /* read register 0x02 return 0x4f (expected) */
    printf("read register 0x02 return 0x4f (expected)\n");
    spi_xchng->nbytes = xchng_bytes;
    spi_xchng->data[0] = 0x82;
    spi_xchng->data[1] = 0xff;
    printf("Data sent: 0x%x 0x%x\n", spi_xchng->data[0], spi_xchng->data[1]);
    ret = devctl(fd, DCMD_SPI_DATA_XCHNG, spi_xchng, sizeof(spi_xchng_t) + spi_xchng->nbytes, NULL);
    if (ret == -1) {
        printf("Exchange %s device data failed\n", dev);
    }
    printf("Data recv: 0x%x 0x%x\n", spi_xchng->data[0], spi_xchng->data[1]);

    /* write back register 0x02 with default value 0x3f */
    printf("write back register 0x02 with default value 0x3f\n");
    spi_xchng->nbytes = xchng_bytes;
    spi_xchng->data[0] = 0x02;
    spi_xchng->data[1] = 0x3f;
    printf("Data sent: 0x%x 0x%x\n", spi_xchng->data[0], spi_xchng->data[1]);
    ret = devctl(fd, DCMD_SPI_DATA_XCHNG, spi_xchng, sizeof(spi_xchng_t) + spi_xchng->nbytes, NULL);
    if (ret == -1) {
        printf("Exchange %s device data failed\n", dev);
    }
    printf("Data recv: 0x%x 0x%x\n", spi_xchng->data[0], spi_xchng->data[1]);

    /* read register 0x02 return 0x3f (expected) */
    printf("read register 0x02 return 0x3f (expected)\n");
    spi_xchng->nbytes = xchng_bytes;
    spi_xchng->data[0] = 0x82;
    spi_xchng->data[1] = 0xff;
    printf("Data sent: 0x%x 0x%x\n", spi_xchng->data[0], spi_xchng->data[1]);
    ret = devctl(fd, DCMD_SPI_DATA_XCHNG, spi_xchng, sizeof(spi_xchng_t) + spi_xchng->nbytes, NULL);
    if (ret == -1) {
        printf("Exchange %s device data failed\n", dev);
    }
    printf("Data recv: 0x%x 0x%x\n", spi_xchng->data[0], spi_xchng->data[1]);
    close(fd);

    /* ASM330LHB on target /dev/io-spi/spi0/dev1 */
    printf("ASM330LHB on target /dev/io-spi/spi0/dev1\n");
    dev = "/dev/io-spi/spi0/dev1";
    fd = open(dev, O_RDWR);
    if(fd == -1) {
        printf("Open %s device failed\n", dev);
        exit(-1);
    }
    printf("Open %s device successed\n", dev);

    ret = devctl(fd, DCMD_SPI_GET_DRVINFO, &spi_drvinfo, sizeof(spi_drvinfo), NULL);
    if (ret == -1) {
        printf("Get %s device drvinfo failed\n", dev);
        exit(-1);
    }
    printf("Get %s device drvinfo: version=%u name=%s feature=%u verbosity=%u\n",
            dev,
            spi_drvinfo.version,
            spi_drvinfo.name,
            spi_drvinfo.feature,
            spi_drvinfo.verbosity);

    ret = devctl(fd, DCMD_SPI_SET_CONFIG, &spi_cfg, sizeof(spi_cfg), NULL);
    if (ret == -1) {
        printf("Set %s device config failed\n", dev);
        exit(-1);
    }
    printf("Set %s device config: mode=0x%x clock_rate=%u\n",
            dev,
            spi_cfg.mode,
            spi_cfg.clock_rate);

    ret = devctl(fd, DCMD_SPI_GET_DEVINFO, &spi_devinfo, sizeof(spi_devinfo), NULL);
    if (ret == -1) {
        printf("Get %s device devinfo failed\n", dev);
        exit(-1);
    }
    printf("Get %s device devinfo: devno=%d name=%s current_clkrate=%u mode=0x%x clock_rate=%u\n",
            dev,
            spi_devinfo.devno,
            spi_devinfo.name,
            spi_devinfo.current_clkrate,
            spi_devinfo.cfg.mode,
            spi_devinfo.cfg.clock_rate);

    /* test 2.1: read register 0xf on SPI target ASM330LHB on target /dev/io-spi/spi0/dev1 */
    /* returned first data is invalid, returned second data is 0x6b (expected) */
    printf("test 2.1: read register 0xf on SPI target ASM330LHB on target /dev/io-spi/spi0/dev1\n");
    printf("returned first data is invalid, returned second data is 0x6b (expected)\n");
    spi_xchng->nbytes = xchng_bytes;
    spi_xchng->data[0] = 0x8f;
    spi_xchng->data[1] = 0xff;
    printf("Data sent: 0x%x 0x%x\n", spi_xchng->data[0], spi_xchng->data[1]);
    ret = devctl(fd, DCMD_SPI_DATA_XCHNG, spi_xchng, sizeof(spi_xchng_t) + spi_xchng->nbytes, NULL);
    if (ret == -1) {
        printf("Exchange %s device data failed\n", dev);
    }
    printf("Data recv: 0x%x 0x%x\n", spi_xchng->data[0], spi_xchng->data[1]);
    free(spi_xchng);
    close(fd);

    /* No target on /dev/io-spi/spi0/dev1 */
    printf("No target on /dev/io-spi/spi0/dev1\n");
    dev = "/dev/io-spi/spi1/dev0";
    fd = open(dev, O_RDWR);
    if(fd == -1) {
        printf("Open %s device failed\n", dev);
        exit(-1);
    }
    printf("Open %s device successed\n", dev);

    ret = devctl(fd, DCMD_SPI_GET_DRVINFO, &spi_drvinfo, sizeof(spi_drvinfo), NULL);
    if (ret == -1) {
        printf("Get %s device drvinfo failed\n", dev);
        exit(-1);
    }
    printf("Get %s device drvinfo: version=%u name=%s feature=%u verbosity=%u\n",
            dev,
            spi_drvinfo.version,
            spi_drvinfo.name,
            spi_drvinfo.feature,
            spi_drvinfo.verbosity);

    ret = devctl(fd, DCMD_SPI_SET_CONFIG, &spi_cfg, sizeof(spi_cfg), NULL);
    if (ret == -1) {
        printf("Set %s device config failed\n", dev);
        exit(-1);
    }
    printf("Set %s device config: mode=0x%x clock_rate=%u\n",
            dev,
            spi_cfg.mode,
            spi_cfg.clock_rate);

    ret = devctl(fd, DCMD_SPI_GET_DEVINFO, &spi_devinfo, sizeof(spi_devinfo), NULL);
    if (ret == -1) {
        printf("Get %s device devinfo failed\n", dev);
        exit(-1);
    }
    printf("Get %s device devinfo: devno=%d name=%s current_clkrate=%u mode=0x%x clock_rate=%u\n",
            dev,
            spi_devinfo.devno,
            spi_devinfo.name,
            spi_devinfo.current_clkrate,
            spi_devinfo.cfg.mode,
            spi_devinfo.cfg.clock_rate);

    /* test 3.1: there is no target on spi1 bus, so do the loopback on master /dev/io-spi/spi1/dev0 */
    printf("test 3.1: there is no target on spi1 bus, so do the loopback on master /dev/io-spi/spi1/dev0\n");
    xchng_bytes = 100;
    spi_xchng = malloc(sizeof(spi_xchng_t) + xchng_bytes);
    if (spi_xchng == NULL) {
        printf("Alloc %s device xchng memory failed\n", dev);
        exit(-1);
    }
    spi_xchng->nbytes = xchng_bytes;
    for (i = 0; i < 100; i++) {
        spi_xchng->data[i] = i;
    }
    printf("Data sent: \n");
    for (i = 0; i < 100; i++) {
        printf("0x%x\t", spi_xchng->data[i]);
        if ((i + 1) % 10 == 0) {
            printf("\n");
        }
    }
    printf("\n");
    ret = devctl(fd, DCMD_SPI_DATA_XCHNG, spi_xchng, sizeof(spi_xchng_t) + spi_xchng->nbytes, NULL);
    if (ret == -1) {
        printf("Exchange %s device data failed\n", dev);
    }
    printf("Data recv: \n");
    for (i = 0; i < 100; i++) {
        printf("0x%x\t", spi_xchng->data[i]);
        if ((i + 1) % 10 == 0) {
            printf("\n");
        }
    }
    printf("\n");

    free(spi_xchng);
    close(fd);

    return 0;
}
