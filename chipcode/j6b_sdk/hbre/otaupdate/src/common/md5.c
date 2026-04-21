// Copyright [20201128] <horizon.ai>
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdint.h>

#include "md5.h"
#include "ota_log.h"

/*BUF used to calculate md5 of file or devices*/
#define MD5_BUF_LEN (1048576U)
static unsigned char buffer_md5dev[MD5_BUF_LEN] = { 0 };
/* TODO multi-thread not useable*/

/* get dev's md5 hash */
int MD5Dev(const char *filename, unsigned char hash[16], int32_t garbage)
{
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	int	    file = 0;
	ssize_t	    len;
	off_t	    size_unread;
	MD5_CTX mdContext;
	int32_t		ret = 0;

	if ((file = open(filename, O_RDONLY)) == -1)
		return -1;
	off_t size = lseek(file, 0, SEEK_END);
	OTA_LOGINFO("%s size %ld, garbage %d\n", filename, size, garbage);
	if (size < 0) {
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto  err_close;
	}

	size_unread = size;
	size_unread -= garbage;
	if (lseek(file, 0, SEEK_SET)){
		OTA_LOGERR("lseek error\n");
		ret = -2;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_close;
	}
	MD5Init(&mdContext);
	while (size_unread > 0 &&
	       (len = read(file, buffer_md5dev,
			   (size_t)sizeof(buffer_md5dev))) > 0) {
		if (size_unread < len) {
			len = size_unread;
		}
		MD5Update(&mdContext, buffer_md5dev, (unsigned int)len);
		size_unread -= len;
	}
	MD5Final(hash, &mdContext);

err_close:
	close(file);
	return ret;
}

/* get part of dev's md5 hash */
int MD5DevPart(const char *filename, long int offset, long int checklen,
	       unsigned char hash[16])
{
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	int			file = 0;
	long int	len;
	long int	total_len = 0;
	MD5_CTX		mdContext;

	if ((file = open(filename, O_RDONLY)) == -1) {
		return -1;
	} else {
		MD5Init(&mdContext);
		(void)lseek(file, offset, SEEK_SET);
		while ((len = read(file, buffer_md5dev,
				   sizeof(buffer_md5dev))) > 0) {
			total_len += len;
			if (total_len <= checklen) {
				MD5Update(&mdContext, buffer_md5dev, (unsigned int)len);
			} else {
				MD5Update(&mdContext, buffer_md5dev,
					//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
					(unsigned int)(len - (total_len - checklen)));
				break;
			}
		}
		MD5Final(hash, &mdContext);
		close(file);
	}
	return 0;
}
