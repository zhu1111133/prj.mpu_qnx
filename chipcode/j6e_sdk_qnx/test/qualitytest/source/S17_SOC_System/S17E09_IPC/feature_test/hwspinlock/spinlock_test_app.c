#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <fcntl.h>
#include <getopt.h>
#include <string.h>
#include <stdlib.h>

typedef struct hwspinlock_test_t{
    int32_t casename;
	int32_t core_id;
	int32_t interface_type;
}g_info;

g_info info;

void get_parse_opts(int argc, char* argv[]) {
    int cmd_ret;
    while (1) {
        static const char short_opts[] = "a:b:c:";
        static const struct option long_opts[] = {
            {"casename", 				 1, 0, 'a'},
            {"core_id", 				 1, 0, 'b'},
            {"interface_type", 			 1, 0, 'c'},
            { NULL, 0, 0, 0 },
        };
        cmd_ret = getopt_long(argc, argv, short_opts, long_opts, NULL);
        if (cmd_ret == -1) {
            break;
        }
        switch (cmd_ret) {
        case 'a':
            info.casename = atoi(optarg);
            break;
        case 'b':
            info.core_id = atoi(optarg);
            break;
        case 'c':
            info.interface_type = atoi(optarg);
            break;
        default:
            printf("%d \n", argc);
            break;
        }
    }
}
void print_info() {
    printf("Usage:  \n");
	printf("-a: casename \n");
	printf("-b: core_id, 0: cpu with mcu; 1: cpu with vdsp \n");
	printf("-c: interface_type, 0: lock; 1:lock_raw, 2:lock_irq, 3:lock_irqsave, 4:lock_in_atomic \n");
    
}

int main(int argc, char *argv[]){//如果打开设备节点成功，这会调用驱动里边的misc_open()函数

	int fd;
	//char read_buf[64] = {0};
	//char write_buf[64] = "write date";//
	
	if (argc < 2) {
        print_info();
        return -1;
    }
    
    memset(&info,0x00,sizeof(info));
    get_parse_opts(argc, argv);
    
    fd = open("/dev/hwspinlock_test",O_RDWR);//open the device node
	if(fd < 0){		//determine whether the opening is successful
		perror("open error\n");//和printf用法相似		
		return fd;
	}
	write(fd,&info,sizeof(info));//将数据写入设备节点,将应用层数据传入的内核层
	close(fd);//关闭节点
	sleep(2);
	return 0;
}
