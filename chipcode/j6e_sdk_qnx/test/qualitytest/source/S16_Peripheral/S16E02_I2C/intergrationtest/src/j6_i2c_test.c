#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <pthread.h>
#include <fcntl.h>
#include <stdint.h>
#include <linux/i2c.h>
#include <linux/i2c-dev.h>
#include <sys/ioctl.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <stdarg.h>
#include <sys/types.h>
#include <sys/syscall.h>

#define I2C_TEST_SLEEP_TIME (8000000)
#define I2C_HBBUSLOCK 0x0800
#define I2C_LOCK (1)
#define I2C_UNLOCK (0)
#define gettid(void) (pid_t)syscall(SYS_gettid)

#define I2C_ADDR_TESTDEV_J6_DUO (0x28)
#define I2C_DEVFILE_TESTDEV_J6_DUO "/dev/i2c-3"

#define I2C_DEV_MAX_ADDR_LEN (2)
#define I2C_WRITE_MAX_STACK_SIZE (32)

#define max_dev_i2c_read(file, addr, offset, databuf, datalen) i2c_read(file, addr, 2, offset, databuf, datalen)
#define max_dev_i2c_write(file, addr, offset, databuf, datalen) i2c_write(file, addr, 2, offset, databuf, datalen)

uint8_t i2caddr = I2C_ADDR_TESTDEV_J6_DUO;
char *i2cdev = I2C_DEVFILE_TESTDEV_J6_DUO;
pthread_t thread1;
pthread_t thread2;
pthread_t thread3;
int main_tid = 0;
int killself = 0;

void time_head_us(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_REALTIME, &ts);
    uint64_t us = ts.tv_nsec/1000;
    printf("[ %04lu:%03lu.%03lu ] ", ts.tv_sec % 1000, (unsigned long)us/1000, (unsigned long)us%1000);
}

#define uslog(format, args...) \
do { \
        time_head_us(); \
        printf(format, ##args); \
        printf("\n"); \
} while(0);

int i2c_read(int file, uint8_t addr, uint8_t addrwidth, uint8_t offset, uint8_t *databuf, uint16_t datalen)
{
    int ret = 0;
    uint8_t addrbytes = addrwidth; // 2 bytes addr width
    struct i2c_rdwr_ioctl_data data;
    struct i2c_msg msgs[2] = {0};
    uint8_t headbuf[I2C_DEV_MAX_ADDR_LEN] = {0};

    data.msgs = msgs;
    data.nmsgs = 2;
    data.msgs[0].len = addrbytes;
    data.msgs[0].addr = addr;
    data.msgs[0].flags = 0;
    data.msgs[0].buf = headbuf;
    data.msgs[0].buf[0] = offset;
    addrbytes > 1 ? data.msgs[0].buf[1] = offset : addrbytes ;

    data.msgs[1].len = datalen;
    data.msgs[1].addr = addr;
    data.msgs[1].flags = I2C_M_RD;
    data.msgs[1].buf = databuf;

    ret = ioctl(file, I2C_RDWR, (uint64_t)&data);
    if (ret < 0)
        uslog("ioctl err:%d\n", ret);
    return ret;
}

int i2c_write(int file, uint8_t addr, uint8_t addrwidth, uint8_t offset, uint8_t *databuf, uint16_t datalen)
{
    int ret = 0;
    uint16_t size = 8;
    uint8_t buf[size];
    uint8_t addrbytes = addrwidth;
    struct i2c_rdwr_ioctl_data data;
    struct i2c_msg msgs[2] = { 0 };

    uint8_t stackbuf[I2C_WRITE_MAX_STACK_SIZE] = { 0 };
    uint8_t *headbuf = stackbuf;
    uint8_t *datastart;
    uint16_t buflen = datalen + addrbytes;

    data.msgs = msgs;
    data.nmsgs = 1;

    data.msgs[0].len = buflen;
    data.msgs[0].addr = addr;
    data.msgs[0].flags = 0;
    if (buflen > I2C_WRITE_MAX_STACK_SIZE) {
        if (!(headbuf = malloc(buflen))) {
            uslog("malloc %d bytes fail.\n", buflen);
            return -1;
        }
    }
    data.msgs[0].buf = headbuf;
    data.msgs[0].buf[0] = offset;
    addrbytes > 1 ? data.msgs[0].buf[1] = offset : addrbytes ;
    datastart = headbuf + addrbytes;
    memcpy(datastart, databuf, datalen);

    data.msgs[1].len = datalen;
    data.msgs[1].addr = addr;
    data.msgs[1].flags = I2C_M_NOSTART;
    data.msgs[1].buf = buf;
    ret = ioctl(file, I2C_RDWR, (uint64_t)&data);
    if (ret < 0)
        uslog("ioctl err:%d\n", ret);
    if (headbuf != stackbuf) {
        free(headbuf);
    }
    return ret;
}

long long timespec_elapse_ms(struct timespec *ts1, struct timespec *ts2)
{
    return (ts2->tv_sec - ts1->tv_sec)*1000 + (ts2->tv_nsec - ts1->tv_nsec)/(1000*1000);
}

void *i2c_thread(void *arg)
{
    uint8_t loop = 50;
    uint16_t size = 8;
    uint8_t buf[size];
    uint16_t TempTid = 0;
    uint8_t stopflag = 0;
    uint8_t retval = 0;
    struct timespec ts1, ts2;
    int file = open(i2cdev, O_RDWR);
    if (file < 0) {
        uslog("open i2c dev file!\n");
        exit(0);
    }
    int randomTime = 0;
    uslog("i2c_thread tid is %d, try to lock\n", gettid());
    while(loop--){
        clock_gettime(CLOCK_REALTIME, &ts1);
        retval = ioctl(file, I2C_HBBUSLOCK, I2C_LOCK);
        if (retval ==0)
            printf("tid %d locked\n", TempTid);
        else
            printf("tid %d locked fail！\n", TempTid);
        TempTid = gettid();
        if (TempTid == main_tid + 1 && killself){
            stopflag = 1;
            break;
        }
        srand(time(0));
        randomTime = (rand() % 500) + 1;
        usleep(1000*randomTime);
        max_dev_i2c_read(file, i2caddr, 0, buf, size);
        uslog("reg: %02x = %02x > reg: %02x = %02x > reg: %02x = %02x", 0, buf[0], 1, buf[1], 2, buf[2]);
        clock_gettime(CLOCK_REALTIME, &ts2);
        if (ts2.tv_nsec > ts1.tv_nsec)
            uslog("millisecond cost: %ld\n", (ts2.tv_nsec - ts1.tv_nsec)/(1000*1000));
        retval = ioctl(file, I2C_HBBUSLOCK, I2C_UNLOCK);
        if(retval == 0)
            printf("tid %d unlocked\n", TempTid);
        else
            printf("tid %d unlocked fail！\n", TempTid);
    }
    if(stopflag == 1)
    {
        pthread_exit(NULL);
    }
    uslog("tid %d thread end.\n", gettid());
    close(file);
    return NULL;
}

int main(int argc, char *argv[])
{
    if (argc > 2) {
        i2caddr =  strtoul(argv[1], NULL, 0);
        i2cdev = argv[2];
    }
    if (argc > 3) {
        killself = strtoul(argv[3], NULL, 0);
    }
    main_tid = gettid();
    uslog("main task tid is %d", main_tid);
    pthread_create(&thread1, NULL, i2c_thread, 0);
    pthread_create(&thread2, NULL, i2c_thread, 0);
    pthread_create(&thread3, NULL, i2c_thread, 0);
    usleep(I2C_TEST_SLEEP_TIME);
    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);
    pthread_join(thread3, NULL);
    return 0;
}
