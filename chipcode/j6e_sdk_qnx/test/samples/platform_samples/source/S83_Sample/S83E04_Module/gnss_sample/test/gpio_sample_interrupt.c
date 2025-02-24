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
#include <stdbool.h>
#include <errno.h>
#include <sys/poll.h>
#include <sys/types.h>
#include <sys/time.h>

#define GPIO_EXPORT_DIR                 "/sys/class/gpio"
#define GNSS_GPIO_PATH_BUFF_LENGTH      (64)
#define GPIO_DIR_OUT                    "out"
#define GPIO_DIR_IN                     "in"
#define GPIO_VAL_HI                     "1"
#define GPIO_VAL_LO                     "0"

#define SBME1_RST_GPIO                  (426)
#define GNSS_SBME1_RESET_VALUE          "/sys/class/gpio/gpio426/value"
#define SBME1_ERRN_GPIO                 (423)
#define GNSS_SBME1_ERRN_VALUE           "/sys/class/gpio/gpio423/value"
#define SBME1_TX_READY_GPIO             (425)
#define GNSS_SBME1_TX_READY_VALUE       "/sys/class/gpio/gpio425/value"
#define SBME2_TX_READY_GPIO             (430)
#define GNSS_SBME2_TX_READY_VALUE       "/sys/class/gpio/gpio430/value"
#define D9_RST_GPIO                     (431)
#define GNSS_D9_RESET_VALUE             "/sys/class/gpio/gpio431/value"
#define TEST1_READY_GPIO                (480)
#define GNSS_TEST1_VALUE                "/sys/class/gpio/gpio480/value"
#define TEST2_READY_GPIO                (481)
#define GNSS_TEST2_VALUE                "/sys/class/gpio/gpio481/value"
#define PCA9539_INT_GPIO                (478)
#define PCA9539_INT_EDGE                "/sys/class/gpio/gpio478/edge"
#define PCA9539_INT_VALUE               "/sys/class/gpio/gpio478/value"

uint32_t TIME_GET(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint32_t)(ts.tv_sec * 1000 + (ts.tv_nsec + 999999) / 1000000);
}

static bool gpio_export(uint32_t gpio, char *direction, char *value)
{
    int ret, fd, len;
    bool export = false;
    char buf[GNSS_GPIO_PATH_BUFF_LENGTH], val[1], tmp_buf[GNSS_GPIO_PATH_BUFF_LENGTH];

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

    /* set default direction configuration */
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
        close(fd);
    }
    else
    {
        printf("gpio direction config failed %d\n", export);
    }

    /* set default value configuration, only if the direction set to output!!! */
    if (export && !strcmp(direction, GPIO_DIR_OUT))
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
        lseek(fd, 0, SEEK_SET);
        ret = read(fd, val, len);
        printf("gpio value read %c\n", val[0]);
        close(fd);
    }
    else
    {
        printf("gpio value config exit %d\n", export);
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
    printf("gpio node %s\n", buf);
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

int main(void)
{
    int rdy_fd, rdy_fd_2, int_fd, int_edge_fd, ret = 0, times = 0;
    char *str = "falling";
    unsigned char rd_buf[3];
    // struct pollfd fds;
    // uint32_t time_stamp = 0, time_stamp_diff = 0;

    /* export gpio and set its default config */
    ret = (int)gpio_export(SBME1_TX_READY_GPIO, GPIO_DIR_IN, GPIO_VAL_HI);
    rdy_fd = open(GNSS_SBME1_TX_READY_VALUE, O_RDONLY);
    if (ret == 0)
    {
        printf("gpio_export failed %d\n", ret);
        return 0;
    }
    else if (rdy_fd < 0)
    {
        printf("can't open tx ready %d, %s\n", rdy_fd, strerror(errno));
        return 0;
    }

    ret = (int)gpio_export(SBME2_TX_READY_GPIO, GPIO_DIR_IN, GPIO_VAL_HI);
    rdy_fd_2 = open(GNSS_SBME2_TX_READY_VALUE, O_RDONLY);
    if (ret == 0)
    {
        printf("gpio_export failed %d\n", ret);
        return 0;
    }
    else if (rdy_fd_2 < 0)
    {
        printf("can't open tx ready 2 %d, %s\n", rdy_fd_2, strerror(errno));
        return 0;
    }

    ret = (int)gpio_export(PCA9539_INT_GPIO, GPIO_DIR_IN, GPIO_VAL_HI);
    int_edge_fd = open(PCA9539_INT_EDGE, O_WRONLY);
    if (ret == 0)
    {
        printf("gpio_export failed %d\n", ret);
        return 0;
    }
    else if (int_edge_fd < 0)
    {
        printf("can't open int_edge_fd %d, %s\n", int_edge_fd, strerror(errno));
        return 0;
    }
    ret = write(int_edge_fd, str, sizeof(str));
    if (ret != sizeof(str))
    {
        printf("write int_edge_fd failed ret %d\n", ret);
        return 0;
    }

    close(int_edge_fd);

    int_fd = open(PCA9539_INT_VALUE, O_RDONLY);
    if (int_fd < 0)
    {
        printf("can't open int_fd %d, %s\n", int_fd, strerror(errno));
        return 0;
    }

    {
        /* if you want to read the gpio value */
        for (;;)
        {
            // fds.fd = int_fd;
            // fds.events = POLLERR | POLLPRI | POLLRDBAND;
            // fds.revents = 0;
        //     ret = poll(&fds, 1, -1);
        //     if (ret == -1)
        //     {
        //         printf("int_fd %d poll fail\n", int_fd);
        //     }

        //     if (fds.revents & (POLLPRI | POLLRDBAND))
        //     {
        //         times++;
        //         time_stamp = TIME_GET();
        //         time_stamp_diff = time_stamp - time_stamp_diff;
        //         printf("gpio interrupt %d times in diff: %dms\n", times, time_stamp_diff);
        //         // if (time_stamp_diff > 55 || time_stamp_diff < 45)
        //         // {
        //         //     times++;
        //         //     sprintf(buff, "echo \"err wjy %d times gpio interrupt time_stamp_diff: %d\" > /dev/kmsg", times, time_stamp_diff);
        //         //     system(buff);
        //         //     ret = write(gpio_fd_out, "1", sizeof("1"));
        //         //     if (ret < 0)
        //         //         printf("%s write fail \n", gpio_path_out);
        //         //     ret = write(gpio_fd_out, "0", sizeof("0"));
        //         //     if (ret < 0)
        //         //         printf("%s write fail \n", gpio_path_out);

        //         //     printf("err %d times time_stamp_diff: %d \n", times, time_stamp_diff);
        //         // }
        //         time_stamp_diff = time_stamp;

        //         memset(rd_buf, 0, sizeof(rd_buf));
        //         ret = lseek(int_fd, 0, SEEK_SET);
        //         ret = read(int_fd, &rd_buf[0], 1);
        //         if (ret != 1)
        //         {
        //             printf("read int_fd failed ret %d\n", ret);
        //             return 0;
        //         }

        //         ret = lseek(rdy_fd, 0, SEEK_SET);
        //         ret = read(rdy_fd, &rd_buf[1], 1);
        //         if (ret != 1)
        //         {
        //             printf("read rdy_fd failed ret %d\n", ret);
        //             return 0;
        //         }

        //         ret = lseek(rdy_fd_2, 0, SEEK_SET);
        //         ret = read(rdy_fd_2, &rd_buf[2], 1);
        //         if (ret != 1)
        //         {
        //             printf("read rdy_fd_2 failed ret %d\n", ret);
        //             return 0;
        //         }
        //         printf("gpio interrupt %d times int level %c tx ready level: %c tx ready2 level: %c\n", times, rd_buf[0], rd_buf[1], rd_buf[2]);
        //     }
        //     else if (fds.revents & POLLERR)
        //     {
        //         printf("int_fd %d poll err\n", int_fd);
        //         return -1;
        //     }
            ret = lseek(rdy_fd, 0, SEEK_SET);
            ret = read(rdy_fd, &rd_buf[1], 1);
            if (ret != 1)
            {
                printf("read rdy_fd failed ret %d\n", ret);
                return 0;
            }
            ret = lseek(rdy_fd_2, 0, SEEK_SET);
            ret = read(rdy_fd_2, &rd_buf[2], 1);
            if (ret != 1)
            {
                printf("read rdy_fd_2 failed ret %d\n", ret);
                return 0;
            }
            usleep(5000);
            printf("gpio interrupt %d times int level %c tx ready level: %c tx ready2 level: %c\n", times, rd_buf[0], rd_buf[1], rd_buf[2]);
        }
    }

    close(int_fd);
    close(rdy_fd);
    close(rdy_fd_2);

    /* when you don't need to use the gpio, you can release it */
    ret = (int)gpio_unexport(SBME1_TX_READY_GPIO);
    if (ret == 0)
    {
        printf("gpio_unexport tx ready failed %d\n", ret);
    }
    ret = (int)gpio_unexport(SBME2_TX_READY_GPIO);
    if (ret == 0)
    {
        printf("gpio_unexport tx ready failed %d\n", ret);
    }
    ret = (int)gpio_unexport(PCA9539_INT_GPIO);
    if (ret == 0)
    {
        printf("gpio_unexport pca9539 failed %d\n", ret);
    }

    return 0;
}