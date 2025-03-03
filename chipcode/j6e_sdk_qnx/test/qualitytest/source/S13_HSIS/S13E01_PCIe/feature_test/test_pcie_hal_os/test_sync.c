#include "test_pcie.h"
#include "test_parse.h"
#include <sys/time.h>

//微妙级延时
void msleep(unsigned int ms)
{
	struct timeval tval;
	tval.tv_sec = ms / 1000;
	tval.tv_usec = (ms * 1000) % 1000000;
	select(0, NULL, NULL, NULL, &tval);
}

void syncData(pcieHandler ph, uint32_t size, void *sync_flag)
{
	if (sync_flag)
		g_sync_flag = 1;
}

void test_sync(pcieHandler ph, int flag, int enable_flag)
{
	int	 result;
	int8_t	 ret;
	int8_t	 size;
	int8_t	 weight;
	void	*virtualAddr;
	uint64_t physAddr;

	if (flag == SEND) {
		weight = 1;
		//用于同步，使用topic 2
		ret = pciePublish(ph, weight);

		size = 4;
		ret = pcieAllocInnerBuf(ph, size, &virtualAddr, &physAddr);
		// TEST_ASSERT_EQUIE(SUCCESS, ret);
		printf("~SYNC: AllocInnerBuf virtualAddr: %p; AllocInnerBuf physAddr: %lx;\n",
		       virtualAddr, physAddr);

		memcpy(virtualAddr, &enable_flag, sizeof(enable_flag));

		for (int i; i < 100; i++) {
			result = pcieSendData(ph, sizeof(enable_flag));
			if (result == SUCCESS) {
				break;
			} else {
				msleep(1000);
			}
		}
	} else {
		ret = pcieSubscribe(ph);

		size = 4;
		ret = pcieAllocInnerBuf(ph, size, &virtualAddr, &physAddr);
		// TEST_ASSERT_EQUIE(SUCCESS, ret);
		printf("~SYNC: AllocInnerBuf virtualAddr: %p; AllocInnerBuf physAddr: %lx;\n",
		       virtualAddr, physAddr);

		ret = pcieStartRecv(ph, syncData, &g_sync_flag);

		printf("~SYNC: wait data...\n");
	}
}

void send_wait_ack()
{
	int	    ret;
	int	    enable_flag = 1;
	pcieHandler send_ph, receive_ph;

	ret = pcieInit(&send_ph, g_chip, 2);
	ret = pcieInit(&receive_ph, g_chip, 3);

	test_sync(send_ph, SEND, enable_flag);

	test_sync(receive_ph, RECEIVE, enable_flag);
	while (1) {
		if (g_sync_flag != enable_flag)
			ret = pcieSendData(send_ph, sizeof(enable_flag));
		else
			break;
	}

	pcieDeInit(send_ph);
	pcieDeInit(receive_ph);
	printf("~SYNC: end send_wait_ack.\n");
}

void receive_wait_send()
{
	int	    ret;
	int	    enable_flag = 1;
	pcieHandler send_ph, receive_ph;

	ret = pcieInit(&receive_ph, g_chip, 2);
	ret = pcieInit(&send_ph, g_chip, 3);

	test_sync(receive_ph, RECEIVE, enable_flag);
	while (1) {
		if (g_sync_flag != enable_flag) {
			msleep(100);
			printf("~SYNC: circle g_sync_flag is %d\n",
			       g_sync_flag);
			continue;
		} else {
			break;
		}
	}
	test_sync(send_ph, SEND, enable_flag);

	pcieDeInit(send_ph);
	pcieDeInit(receive_ph);
	printf("~SYNC: end receive_wait_send.\n");
}