/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2020-2023, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/
#include <xtensa/xtutil.h>
#include <stdlib.h>
#include <stdio.h>
#include <xtensa/config/core-isa.h>
#include <xtensa/xos.h>
#include "hb_vdsp_log.h"
#include "hb_auto_test.h"


int32_t mpu_test_0x00000000(void)
{
    int32_t ret = XOS_OK;
	char *ptr;
	printf("%s-%d: entry\n", __func__, __LINE__);

	ptr = 0x00000000;
	*(ptr) = 0x01;

	printf("%s-%d: end\n", __func__, __LINE__);
	return 0;
}

int32_t mpu_test_0x07ffffff(void)
{
    int32_t ret = XOS_OK;
	char *ptr;
	printf("%s-%d: entry\n", __func__, __LINE__);

	ptr = (char *)0x07ffffff;
	*(ptr) = 0x01;
	/*
	int32_t addr_src[100]={0};
	int32_t addr_dts = 0x55400000;
    memcpy((int32_t *)addr_dts,addr_src,10);
	*/

	printf("%s-%d: end\n", __func__, __LINE__);
	return 0;
}

int32_t smmu_test_0x08090000(void)
{
    int32_t ret = XOS_OK;
	char *ptr;
	printf("%s-%d: entry\n", __func__, __LINE__);

	ptr = (char *)0x08090000;
	*(ptr) = 0x01;

	printf("%s-%d: end\n", __func__, __LINE__);
	return 0;
}

int32_t smmu_test_0xb55fffff(void)
{
    int32_t ret = XOS_OK;
	char *ptr;
	printf("%s-%d: entry\n", __func__, __LINE__);

	ptr = (char *)0xb55fffff;
	*(ptr) = 0x01;

	printf("%s-%d: end\n", __func__, __LINE__);
	return 0;
}

int32_t smmu_test_0xb6000000(void)
{
    int32_t ret = XOS_OK;
	char *ptr;
	printf("%s-%d: entry\n", __func__, __LINE__);

	ptr = (char *)0xb6000000;
	*(ptr) = 0x01;

	printf("%s-%d: end\n", __func__, __LINE__);
	return 0;
}

int32_t smmu_test_0xefffffff(void)
{
    int32_t ret = XOS_OK;
	char *ptr;
	printf("%s-%d: entry\n", __func__, __LINE__);

	ptr = (char *)0xefffffff;
	*(ptr) = 0x01;

	printf("%s-%d: end\n", __func__, __LINE__);
	return 0;
}

int32_t smmu_test_0xf4000000(void)
{
    int32_t ret = XOS_OK;
	char *ptr;
	printf("%s-%d: entry\n", __func__, __LINE__);

	ptr = (char *)0xf4000000;
	*(ptr) = 0x01;

	printf("%s-%d: end\n", __func__, __LINE__);
	return 0;
}



// int32_t onlyROW_test_0x08000000(void)  only read or only write
// {
// 	int32_t ret = XOS_OK;
// 	char *ptr;
// 	printf("%s-%d: entry\n", __func__, __LINE__);

// 	ptr = 0x08000000;
// 	*(ptr) = 0x01;

// 	printf("%s-%d: end\n", __func__, __LINE__);
// 	printf("Pointer value: %p\n", (void *)ptr);
// 	return 0;
// }

int32_t firewall_test_0x20000d5c(void)
{
    int32_t ret = XOS_OK;
	char *ptr;
	printf("%s-%d: entry\n", __func__, __LINE__);

	ptr = (char *)0x20000d5c;
	*(ptr) = 0x01;

	printf("%s-%d: end\n", __func__, __LINE__);
	return 0;
}

int32_t firewall_test_0x20000d04(void)
{
    int32_t ret = XOS_OK;
	char *ptr;
	printf("%s-%d: entry\n", __func__, __LINE__);

	ptr = (char *)0x20000d04;
	*(ptr) = 0x01;

	printf("%s-%d: end\n", __func__, __LINE__);
	return 0;
}
