#include <stdint.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <getopt.h>
#include <fcntl.h>
#include <time.h>
#include <sys/ioctl.h>
#include <linux/ioctl.h>
#include <sys/stat.h>
#include <linux/types.h>
#include <termios.h>
#include <stdbool.h>

#define D9_DEV "/dev/ttyS1"

/* spi default configuration */
static uint32_t baudrate_def = 115200;  // set baudrate for test

static int uart_open(const char *name)
{
    int fd;

    // open the serial port with the NDELAY option
    // otherwise this may block forever because u-blox chips
    // don't support the DCD line
    fd = open(name, O_RDWR | O_NOCTTY | O_NDELAY);
    if (fd < 0)
    {
        return -1;
    }

    // remove the NDELAY option again, it will be
    // handled on the lower layer when setting the baudrate
    fcntl(fd, F_SETFL, 0);

    return fd;
}

static void uart_close(int fd)
{
    close(fd);
}

static bool uart_baudrate(int fd, uint32_t br)
{
    struct termios tp;
    int baudrate;

    switch(br)
    {
        case 921600:
            baudrate=B921600;
            break;
        case 460800:
            baudrate=B460800;
            break;
        case 230400:
            baudrate=B230400;
            break;
        case 115200:
            baudrate=B115200;
            break;
        case 57600:
            baudrate=B57600;
            break;
        case 38400:
            baudrate=B38400;
            break;
        case 19200:
            baudrate=B19200;
            break;
        case 9600:
            baudrate=B9600;
            break;
        default:
            baudrate=B9600;
    }

    tcgetattr(fd, &tp);

    tp.c_lflag = 0;
    tp.c_iflag = 0;
    tp.c_oflag = 0;
    tp.c_cflag &= ~(CSIZE|PARENB);
    tp.c_cflag |= CLOCAL | CS8;
    tp.c_cflag |= baudrate;
    tp.c_cflag &= ~CSTOPB;
    tp.c_cc[VMIN] = 0;
    tp.c_cc[VTIME] = 0;

    cfsetospeed(&tp, baudrate);
    cfsetispeed(&tp, baudrate);

    if (tcsetattr(fd, TCSANOW, &tp) < 0)
    {
        /* set uart configuration failed */
        return false;
    }

    /* set uart configuration successfully */
    return true;
}

static uint32_t uart_write(int fd, const void *data, uint32_t size)
{
    if (fd < 0)
    {
        printf("uart device does not exist\n");
        return -1;
    }
    int32_t dw = write(fd, data, size);
    return dw > 0 ? (uint32_t)dw : 0;
}

static uint32_t uart_read(int fd, void *data, uint32_t size)
{
    if (fd < 0)
    {
        printf("uart device does not exist\n");
        return -1;
    }
    int32_t dw = read(fd, data, size);
    return dw > 0 ? (uint32_t)dw : 0;
}

int main(void)
{
    int fd, ret = 0;
    char *data = "take this for an example";
    char read_buf[1024];

    fd = uart_open(D9_DEV);
    if (fd < 0)
    {
        printf("uart device open failed, ret %d\n", fd);
        return -1;
    }

    /* set the baudrate according to your need */
    ret = uart_baudrate(fd, baudrate_def);
    if (!ret)
        printf("uart set baudrate failed, ret %d\n", ret);

    ret = uart_write(fd, data, sizeof(data));
    if (ret < 0)
        printf("uart write failed, ret %d\n", ret);
    else
        printf("uart successfully write bytes %d\n", ret);

    memset(read_buf, 0x0, sizeof(read_buf));
    ret = uart_read(fd, read_buf, sizeof(read_buf));
    if (ret < 0)
        printf("uart read failed, ret %d\n", ret);
    else
        printf("uart successfully read bytes %d\n", ret);

    if (fd >= 0)
        uart_close(fd);

    return 0;
}