#include "test_parse.h"

/* g_mode: used to determine case runs on root complex or end point device */
uint8_t	 g_mode;
/* g_number: how number of times need to run.Sometimes used to determine ep nums */
uint32_t g_number;
/* g_chip: used to connect board */
uint8_t	 g_chip;
/* g_topic: select which topic for connect*/
uint8_t	 g_topic;
/* g_case: used to select which case run */
uint8_t	 g_case;
/* g_sync_flag: used to sync flag */
int	 g_sync_flag;
/* g_site: 0 为subscribe端;1 为publish端*/
uint8_t	 g_site;
/* g_err: used to input err num */
uint8_t	 g_err;
/* g_fps:  used to set Send frame */
uint8_t	 g_fps;
/* g_allSize: used to set Send data size per second */
float	 g_allSize;

void print_usage(const char *prog)
{
	printf("Usage: %s \n", prog);
	puts("please use lspci get bus_id dev_id first\n"
	     "-N --g_number               how number of times need to run.Sometimes used to determine ep nums\n"
	     "-P --g_chip                 select board chip to run case.\n"
	     "-S --g_site                 0 represents subscribe and 1 represents publish.\n"
	     "-t --g_topic                select which topic for connect.\n"
	     "-E --g_err                  used to input err num.\n"
		 "-f --g_fps                  used to set Send frame.\n"
		 "-d --g_allSize              used to set Send data size per second.\n");
}

void parse_opts(int argc, char *argv[])
{
	while (1) {
		int			   cmd_ret;
		static const char	   short_options[] = "M:N:P:C:S:t:E:f:d:h";
		static const struct option long_options[] = {
			{ "g_number", 1, 0, 'N' }, { "g_chip", 1, 0, 'P' }, 
			{ "g_site", 1, 0, 'S' },   { "g_topic", 1, 0, 't' },
			{ "g_err", 1, 0, 'E' },    {"g_fps", 1, 0, 'f' },
			{ "g_allSize", 1, 0, 'd'},

			{ NULL, 0, 0, 0 },
		};

		cmd_ret = getopt_long(argc, argv, short_options, long_options,
				      NULL);
		if (cmd_ret == -1)
			break;

		switch (cmd_ret) {
		case 'N':
			g_number = atoi(optarg);
			printf("g_number is  %d\n", g_number);
			break;
		case 'P':
			g_chip = atoi(optarg);
			break;
		case 'S':
			g_site = atoi(optarg);
			break;
		case 't':
			g_topic = atoi(optarg);
			printf("g_topic is  %d\n", g_topic);
			break;
		case 'E':
			g_err = atoi(optarg);
			break;
		case 'f':
			g_fps = atoi(optarg);
			printf("g_fps is  %d\n", g_fps);
			break;
		case 'd':
			g_allSize = atoi(optarg);
			printf("g_allSize is  %f\n", g_allSize);
			break;
		case 'h':
			print_usage(argv[0]);
			printf("exit.\n");
			exit(-1);
		default:
			print_usage(argv[0]);
			break;
		}
	}
}

uint8_t random_topic()
{
	uint8_t temp;
	// 使用当前时间作为种子
    srandom(time(NULL));

	temp = random() % 4;
	return temp;
}

int random_size(int maxSize)
{
	int temp;
	int flag = 1;
    // 使用当前时间作为种子
    srandom(time(NULL));
    // 生成随机数
	while (flag)
	{
		long random_number = random();
		temp = random_number % maxSize;
		if (temp > 8)
			flag = 0;
	}
    return temp;
}

void free_buffer(hb_mem_common_buf_t buf)
{
	hb_mem_free_buf(buf.fd);
	hb_mem_module_close();
}

void memcpy_safety(void *destin, void *source, unsigned n)
{	
	uint32_t i;

	for (i = 0; i < n; i++) {
		*((char *)destin + i) = *((char *)source + i);
	}
}