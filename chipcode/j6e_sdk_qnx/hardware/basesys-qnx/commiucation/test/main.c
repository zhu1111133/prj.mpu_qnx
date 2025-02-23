#include<stdio.h>
#include<stdlib.h>
#include<pthread.h>
#include<fcntl.h>
#include<stdint.h>
#include <sys/iofunc.h>

#define SHARE_MEM_LEN (0x20)

#define DEV_NAME "/dev/comm_with_rcore"


#define COMM_LOGE(fmt, ...)  printf("<%s : %d> "fmt, __FUNCTION__, __LINE__, ##__VA_ARGS__)
#define COMM_LOGD(fmt, ...)  printf("<%s : %d> "fmt, __FUNCTION__, __LINE__, ##__VA_ARGS__)
#define COMM_LOGI(fmt, ...)  printf("<%s : %d> "fmt, __FUNCTION__, __LINE__, ##__VA_ARGS__)


static pthread_mutex_t g_fd_lock = PTHREAD_MUTEX_INITIALIZER;

int main(int argc, char *argv[])
{
    int ret = 0;
    char buf[SHARE_MEM_LEN] = {'\0'};

    static int32_t g_fd = -1;

	(void)pthread_mutex_lock(&g_fd_lock);
	if (g_fd < 0) {
		g_fd = open(DEV_NAME, O_RDWR);
		if (g_fd < 0) {
			(void)pthread_mutex_unlock(&g_fd_lock);
			COMM_LOGE("comm driver open fail, %s\n", DEV_NAME);
			return -1;
		}
	}
    if(argc == 2){
        ret = write(g_fd, argv[1], SHARE_MEM_LEN);
        if(ret < 0){
            COMM_LOGE("comm driver write fail, %s\n", DEV_NAME);
            close(g_fd);
            (void)pthread_mutex_unlock(&g_fd_lock);
            return ret;
        }
    }

    ret = read(g_fd, buf, SHARE_MEM_LEN);
    if(ret > 0){
        COMM_LOGI("get buf: \"%s\"\n", buf);
    }else{
        COMM_LOGI("No buf\n");
    }

    close(g_fd);
    (void)pthread_mutex_unlock(&g_fd_lock);
    return ret;
}