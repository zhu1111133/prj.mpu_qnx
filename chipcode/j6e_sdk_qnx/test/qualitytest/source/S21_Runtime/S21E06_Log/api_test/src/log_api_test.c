#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <logging.h>

#define TAG_1024 "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
#define TAG_1025 "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"

static int libalog_api_test(void)
{
	char api_buf[2048] = {0};

	printf("libalog api test start ...\n");
	pr_info("libalog api test start ...");

	// 直接调用pr_err，fmt为1字节
	pr_info("直接调用pr_err，fmt为1字节");
	memset(api_buf, 'A', sizeof(api_buf));
	api_buf[1] = 0;
	pr_err("%s", api_buf);

	// 直接调用pr_err，fmt最大字节1024
	pr_info("直接调用pr_err，fmt最大字节1024");
	memset(api_buf, 'A', sizeof(api_buf));
	api_buf[1024] = 0;
	pr_err("%s", api_buf);

	// 直接调用pr_err，fmt超最大字节1025
	pr_info("直接调用pr_err，fmt超最大字节1025");
	memset(api_buf, 'A', sizeof(api_buf));
	api_buf[1025] = 0;
	pr_err("%s", api_buf);

	// 直接调用pr_err，fmt为空
	pr_info("直接调用pr_err，fmt为空");
	memset(api_buf, 'A', sizeof(api_buf));
	api_buf[0] = 0;
	pr_err("%s", api_buf);

	// 直接调用pr_fatal_with_tag，tag和fmt均传入最小字节
	pr_info("直接调用pr_fatal_with_tag，tag和fmt均传入最小字节");
	pr_fatal_with_tag("A", "A");

	// 直接调用pr_fatal_with_tag，tag和fmt均传入最大字节1024
	pr_info("直接调用pr_fatal_with_tag，tag和fmt均传入最大字节1024");
	memset(api_buf, 'A', sizeof(api_buf));
	api_buf[1024] = 0;
	pr_fatal_with_tag(TAG_1024, "%s", api_buf);

	// 直接调用pr_fatal_with_tag，tag传入最小字节，fmt传入最大字节
	pr_info("直接调用pr_fatal_with_tag，tag传入最小字节，fmt传入最大字节");
	memset(api_buf, 'A', sizeof(api_buf));
	api_buf[1024] = 0;
	pr_fatal_with_tag("A", "%s", api_buf);

	// 直接调用pr_fatal_with_tag，tag传入超最大字节限制1025，fmt传入正常参数
	pr_info("直接调用pr_fatal_with_tag，tag传入超最大字节限制1025，fmt传入正常参数");
	pr_fatal_with_tag(TAG_1025, "A");

	// 直接调用pr_fatal_with_tag，tag传入参数为空，fmt传入正常参数
	pr_info("直接调用pr_fatal_with_tag，tag传入参数为空，fmt传入正常参数");
	pr_fatal_with_tag("", "A");

	// 直接调用pr_fatal_with_tag，fmt传入超最大字节限制1025，tag传入正常参数
	pr_info("直接调用pr_fatal_with_tag，fmt传入超最大字节限制1025，tag传入正常参数");
	memset(api_buf, 'A', sizeof(api_buf));
	api_buf[1025] = 0;
	pr_fatal_with_tag("A", "%s", api_buf);

	// 直接调用pr_fatal_with_tag，fmt传入参数为空，tag传入正常参数
	pr_info("直接调用pr_fatal_with_tag，fmt传入参数为空，tag传入正常参数");
	memset(api_buf, 'A', sizeof(api_buf));
	api_buf[0] = 0;
	pr_fatal_with_tag("A", "%s", api_buf);

	// 直接调用pr_fatal_with_tag，tag和fmt均传入超最大字节限制1025
	pr_info("直接调用pr_fatal_with_tag，tag和fmt均传入超最大字节限制1025");
	memset(api_buf, 'A', sizeof(api_buf));
	api_buf[1025] = 0;
	pr_fatal_with_tag(TAG_1025, "%s", api_buf);

	// 直接调用pr_fatal_with_tag，tag和fmt均传入为空
	pr_info("直接调用pr_fatal_with_tag，tag和fmt均传入为空");
	memset(api_buf, 'A', sizeof(api_buf));
	api_buf[0] = 0;
	pr_fatal_with_tag("", "%s", api_buf);

	pr_info("libalog api test success");
	printf("libalog api test success\n");
	return 0;
}

int main (int argc, char *argv[])
{
	return libalog_api_test();
}
