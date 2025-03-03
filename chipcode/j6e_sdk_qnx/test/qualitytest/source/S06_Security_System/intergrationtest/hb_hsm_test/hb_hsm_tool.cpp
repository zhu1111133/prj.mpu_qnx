#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

extern "C" {
	#include <tee_client_api.h>
	#include <hb_autosense.h>
	#include <hb_efuse.h>
	#include <hb_lifecycle.h>
}

#define EFUSE_START_BANK 	(0x00) /**< efuse has no permission */
#define EFUSE_END_BANK 	(127u) /**< efuse has no permission */
#define ARRAY_SIZE(arr) (sizeof(arr) / sizeof(arr[0]))
static struct {
	uint32_t BankStart;  /**< efuse bank num */
	uint32_t BankEnd;  /**< efuse bank num */
	uint8_t Perm;  /**< efuse permission, bit0:lock perm, bit1:write perm, bit2:read perm */
} Efuse_PermTable [] = {
    {0, 29, EFUSE_READ_PERM_BIT},
    {30, 47, EFUSE_NO_PERMISSIONS},
    {48, 49, EFUSE_READ_PERM_BIT},
    {50, 62, EFUSE_NO_PERMISSIONS},
    {63, 64, EFUSE_READ_PERM_BIT},
    //{65, 72, EFUSE_NO_PERMISSIONS},
    {65, 109, EFUSE_READ_PERM_BIT | EFUSE_WRITE_PERM_BIT | EFUSE_LOCK_PERM_BIT},
    {110, 113, EFUSE_READ_PERM_BIT},
    {114, 115, EFUSE_NO_PERMISSIONS},
    {116, 127, EFUSE_NO_PERMISSIONS}, /*antiroll back rw use spec api*/
};
uint8_t hsm_debug_ktk_key[] = {0x94,0xeb,0x83,0x47,0xb8,0x9f,0x4c,0x15,0xed,0x0a,0x92,0x19,0xb7,0x4e,0x97,0xca};
uint8_t hsm_debug_ktk_iv[] = {0xd6,0x9b,0xca,0xee,0xc3,0x92,0xaf,0x9a,0x54,0x86,0xde,0xee};
uint8_t hsm_debug_nouce[] =  {0xe2,0xc0,0xc2,0x75,0x67,0x86,0x38,0xdc,0x47,0x42,0x4f,0x9c,0xb4,0xa3,0xe0,0x44,
				0xe2,0xc0,0xc2,0x75,0x67,0x86,0x38,0xdc,0x47,0x42,0x4f,0x9c,0xb4,0xa3,0xe0,0x44};
//AES
//uint8_t hsm_debug_gmac[] = { 0x93, 0x27, 0x4e, 0xd0, 0x47, 0x75, 0xa8, 0x27, 0x20, 0xa0, 0x7b, 0xcb, 0xc3, 0xe8, 0xe9, 0xb2 };
//SM4
uint8_t hsm_debug_gmac[] = { 0xd4, 0x93, 0x65, 0xa8, 0x8e, 0x33, 0x3b, 0x99, 0x07, 0xaf, 0x2f, 0x05, 0x26, 0xcf, 0x9a, 0x28 };

uint32_t HSM_Autosense_GetPerm(const uint32_t Bank, uint32_t *Perm)
{
	uint32_t Cnt;
	uint32_t BankNum = ARRAY_SIZE(Efuse_PermTable);
	if(Perm == NULL)
	{
        printf("input value is NULL");
		return TEEC_ERROR_BAD_PARAMETERS;
	}
	if(Bank > Efuse_PermTable[BankNum - 1].BankEnd)
	{
          	printf("invalid Bank, Bank is %d",Bank);
		return TEEC_ERROR_BAD_PARAMETERS;
	}
	/*When getting here, Bank Must <= Max Bank Num, so it will be found*/
	for(Cnt = 0; Cnt < BankNum; Cnt++)
	{
		if(Bank >= Efuse_PermTable[Cnt].BankStart && Bank <= Efuse_PermTable[Cnt].BankEnd )
		{
			*Perm = Efuse_PermTable[Cnt].Perm;
			break;
		}
	}
	return TEEC_SUCCESS;
}

void hb_hsm_tool_usage(void)
{
	printf("hb_hsm_tool auto rd bankNum\n");
	printf("hb_hsm_tool auto wr bankNum value\n");
	printf("hb_hsm_tool auto multi bankNum --multi thread\n");
	printf("hb_hsm_tool auto rdktk  --bank73-76\n");
	printf("hb_hsm_tool auto wrktk  --NA\n");
	printf("hb_hsm_tool auto chipid  --bank73-76\n");
	printf("hb_hsm_tool auto uniqueid  --uniqueid\n");
	printf("hb_hsm_tool auto reset  --NA :fake efuse reset\n");
	printf("hb_hsm_tool lc rd\n");
	printf("hb_hsm_tool lc wr value\n");
	printf("hb_hsm_tool lc rd\n");
	printf("hb_hsm_tool lc authwr value\n");
	printf("hb_hsm_tool efuse rd bankNum\n");
	printf("hb_hsm_tool efuse wr bankNum value\n");
	printf("hb_hsm_tool efuse lock bankNum\n");
	printf("hb_hsm_tool efuse getlock bankNum\n");
	printf("hb_hsm_tool efuse getperm bankNum\n");
	printf("hb_hsm_tool efuse antihost rd\n");
	printf("hb_hsm_tool efuse antihost wr value\n");
	printf("hb_hsm_tool efuse debugmode (0/1) --auto/efuse\n");
	printf("hb_hsm_tool efuse destroykey\n");
}

uint32_t hb_hsm_efuse_main(int argc, char *argv[])
{
	uint32_t bank_num;
	uint32_t bank_value;
	uint32_t anti_num = 0;
	TEEC_Result res;

	if (strncmp(argv[2], "antihost", 8) == 0)
	{
		if(argc <= 3) {
			hb_hsm_tool_usage();
			return TEEC_ERROR_BAD_PARAMETERS;
		} 
		if(strncmp(argv[3], "rd", 2) == 0) {
			res = hb_efuse_host_anti_read(&anti_num);
			if(res != 0)
			{
				printf("antihost rd fail,res=0x%x\n",res);
				return res;
			}
			printf("antihost rd=0x%x success\n",anti_num);
		} else if(strncmp(argv[3], "wr", 2) == 0) {
			if(argc > 4) {
				anti_num = strtoul(argv[4],0,0);
			} else {
				hb_hsm_tool_usage();
				return TEEC_ERROR_BAD_PARAMETERS;
			}
			res = hb_efuse_host_anti_write(anti_num, hsm_debug_nouce,32,
								hsm_debug_ktk_iv,12,hsm_debug_gmac,16);
			if(res != 0)
			{
				printf("antihost write fail,res=0x%x\n",res);
				return res;
			}
			printf("antihost write(0x%x) success\n",anti_num);
		} else {
			hb_hsm_tool_usage();
			return TEEC_ERROR_BAD_PARAMETERS;
		}
		return 0;
	}
 	
	if (strncmp(argv[2], "debugmode", 9) == 0)
	{
		if(argc <= 3) {
			hb_hsm_tool_usage();
			return TEEC_ERROR_BAD_PARAMETERS;
		}
		anti_num = strtoul(argv[3],0,0);
		if(anti_num == 0)
		{
			res = hb_efuse_set_autodebug_mode();
			if(res != 0)
			{
				printf("set debugmode(%d) fail,res=0x%x\n",anti_num,res);
				return res;
			}
			printf("efuse set debugmode(%d) to autosense success\n",anti_num);	
		}
		else
		{
			res = hb_efuse_set_normal_mode();
			if(res != 0)
			{
				printf("set debugmode(%d) fail,res=0x%x\n",anti_num,res);
				return res;
			}
			printf("efuse set debugmode(%d) to efuse success\n",anti_num);
		}
		return 0;
	}

	if (strncmp(argv[2], "destroykey", 10) == 0)
	{
		res = hb_efuse_destroy_key(hsm_debug_nouce, 32,
						hsm_debug_ktk_iv, 12,
						hsm_debug_gmac, 16);
		if(res != 0)
		{
			printf("hb_efuse_destroy_key fail,res=0x%x\n",res);
			return res;
		}
		printf("hb_efuse_destroy_key success\n");

		return 0;
	}

	if(argc > 3) {
		bank_num = strtoul(argv[3],0,0);
	} else {
		hb_hsm_tool_usage();
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	if (strncmp(argv[2], "rd", 2) == 0)
	{
		res = hb_efuse_read(bank_num, &bank_value);
		if(res != 0)
		{
			printf("efuse rd bank(%d) fail,res=0x%x\n",bank_num,res);
			return res;
		}
		printf("efuse rd bank(%d)=0x%x success\n",bank_num,bank_value);
	}
	else if (strncmp(argv[2], "wr", 2) == 0)
	{
		if(argc > 4) {
			bank_value = strtoul(argv[4],0,0);
		} else {
			hb_hsm_tool_usage();
			return TEEC_ERROR_BAD_PARAMETERS;
		}
		res = hb_efuse_write(bank_num, bank_value);
		if(res != 0)
		{
			printf("efuse wr bank(%d) fail,res=0x%x\n",bank_num,res);
			return res;
		}
		printf("efuse wr bank(%d) val=0x%x success\n",bank_num,bank_value);
	}
	else if (strncmp(argv[2], "lock", 4) == 0)
	{
		res = hb_efuse_lock(bank_num);
		if(res != 0)
		{
			printf("efuse lock bank(%d) fail,res=0x%x\n",bank_num,res);
			return res;
		}
		printf("efuse lock bank(%d) success\n",bank_num);
	}
	else if (strncmp(argv[2], "getlock", 7) == 0)
	{
		res = hb_efuse_get_lock_status(bank_num,&bank_value);
		if(res != 0)
		{
			printf("efuse get lockstatus bank(%d) fail,res=0x%x\n",bank_num,res);
			return res;
		}
		printf("efuse get lockstatus bank(%d)=(0x%x) success\n",bank_num,bank_value);
	}
	else if (strncmp(argv[2], "getperm", 7) == 0)
	{
		res = hb_efuse_get_permissions(bank_num,&bank_value);
		if(res != 0)
		{
			printf("efuse get perm bank(%d) fail,res=0x%x\n",bank_num,res);
			return res;
		}
		printf("efuse get perm bank(%d)=(0x%x) success\n",bank_num,bank_value);
	} else {
		hb_hsm_tool_usage();
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	return 0;
}
#define MAX_TEST_PTHREAD 8
#define MAX_TEST_LOOP_CNT 10
struct pthread_args_attr {
	uint32_t bank_num;
	uint32_t index;
	pthread_t thr_id;
};
struct pthread_args_attr g_attr[MAX_TEST_PTHREAD*3];
uint32_t get_thread_index(pthread_t thr_id)
{
	for(int32_t i=0;i<MAX_TEST_PTHREAD*3;i++)
	{
		if(g_attr[i].thr_id==thr_id)
			return i;
	}
	return 255;
}

void* thread_test_ipc_sync_entry(void *arg)
{
    struct pthread_args_attr *attr = (struct pthread_args_attr*)arg;
    int loop_cnt = MAX_TEST_LOOP_CNT;
	uint32_t bank_value;
	uint32_t res = 0;
    //update
    while(loop_cnt--){
		res = hb_efuse_read(attr->bank_num, &bank_value);
		if(res != 0)
		{
			printf("thread(%d)efuse read bank(%d) fail,res=0x%x\n",get_thread_index(attr->thr_id),attr->bank_num,res);
			//return NULL;
		}
		else
		{
			printf("thread(%d)efuse read bank(%d) val=0x%x success\n",get_thread_index(attr->thr_id),attr->bank_num,bank_value);
		}
         if((loop_cnt + 1) % 1000 == 0)
            printf("loop_cnt %d\n", loop_cnt + 1);
    }
    return NULL;
}
void* thread_test_ipc_irq_entry(void *arg)
{
    struct pthread_args_attr *attr = (struct pthread_args_attr*) arg;
    int loop_cnt = MAX_TEST_LOOP_CNT;
	uint32_t bank_value;
	uint32_t res = 0;
    //update
    while(loop_cnt--){
 		res = hb_autosense_read(attr->bank_num, &bank_value);
		if(res != 0)
		{
			printf("autosense read bank(%d) fail,res=0x%x\n",attr->bank_num,res);
			return NULL;
		}
		printf("thread(%d):autosense read bank(%d) val=0x%x success\n",get_thread_index(attr->thr_id),attr->bank_num,bank_value);

         if((loop_cnt + 1) % 1000 == 0)
            printf("loop_cnt %d\n", loop_cnt + 1);
    }
    return NULL;
}
void* thread_test_ipc_poll_entry(void *arg)
{
    struct pthread_args_attr *attr = (struct pthread_args_attr*) arg;
    int loop_cnt = MAX_TEST_LOOP_CNT;
	uint32_t bank_value = 0x3;
	uint32_t res = 0;
    //update
    while(loop_cnt--){
		res = hb_autosense_debug_write(attr->bank_num, bank_value);
		if(res != 0)
		{
			printf("autosense write bank(%d) fail,res=0x%x\n",attr->bank_num,res);
			return NULL;
		}
		printf("thread(%d):autosense write bank(%d) val=0x%x success\n",get_thread_index(attr->thr_id),attr->bank_num,bank_value);

         if((loop_cnt + 1) % 1000 == 0)
            printf("loop_cnt %d\n", loop_cnt + 1);
    }
    return NULL;
}
uint32_t hb_autosense_debug_ex_test(uint32_t bank)
{
	pthread_t thread_id[MAX_TEST_PTHREAD*3];
	int ret,i = 0;
	void* thread_return_value;

	for (i = 0; i < MAX_TEST_PTHREAD*3; ++i) {
		g_attr[i].bank_num = bank;
		g_attr[i].index = i;
		if(i<MAX_TEST_PTHREAD) {
			ret = pthread_create(&thread_id[i], NULL, thread_test_ipc_irq_entry, (void *)&g_attr[i]);
			if (ret != 0) {
				printf("Error creating thread %d\n", i);
			}
		}
		else if(i<(MAX_TEST_PTHREAD*2)) {
			ret = pthread_create(&thread_id[i], NULL, thread_test_ipc_sync_entry, (void *)&g_attr[i]);
			if (ret != 0) {
				printf("Error creating thread %d\n", i);
			}
		}
		else if(i<(MAX_TEST_PTHREAD*3)) {
			ret = pthread_create(&thread_id[i], NULL, thread_test_ipc_poll_entry, (void *)&g_attr[i]);
			if (ret != 0) {
				printf("Error creating thread %d\n", i);
			}
		}
		g_attr[i].thr_id = thread_id[i];
    }

    for (i = 0; i < MAX_TEST_PTHREAD*3; ++i) {
        ret = pthread_join(thread_id[i], &thread_return_value);
        if (ret != 0) {
            printf("Error joining thread %d\n", i);
        }
        if (thread_return_value != NULL) {
            printf("Thread %d returned an error\n", i);
        }
    }
	printf("All threads have finished.\n");

    return 0;
}

uint32_t hb_hsm_autosense_main(int argc, char *argv[])
{
	uint32_t bank_num;
	uint32_t bank_value;
	uint8_t  rd_buf[16];
	TEEC_Result res = 0;

	if (strncmp(argv[2], "wrktk", 5) == 0)
	{
		for(bank_num=0;bank_num < 4; bank_num++)
		{
			bank_value = ((uint32_t *)hsm_debug_ktk_key)[bank_num];
			#if 0
			res = hb_autosense_debug_write(bank_num+73, bank_value);
			if(res != 0)
			{
				printf("autosense wr bank(%d) fail,res=0x%x\n",bank_num+73,res);
				return res;
			}
			#endif
			printf("autosense wr bank(%d) val=0x%x success\n",bank_num+73,bank_value);
		}
		printf("hsm_debug_ktk_key:\n");
		for(int32_t i = 0;i<16;i++)
		{
			printf("0x%x ",hsm_debug_ktk_key[i]);
		}
		printf("\n");
		return 0;
	}
	else if (strncmp(argv[2], "rdktk", 5) == 0)
	{
		for(bank_num=0;bank_num < 4; bank_num++)
		{
			res = hb_autosense_read(bank_num+73, &((uint32_t *)rd_buf)[bank_num]);
			if(res != 0)
			{
				printf("autosense wr bank(%d) fail,res=0x%x\n",bank_num+73,res);
				return res;
			}
			printf("autosense rd bank(%d) val=0x%x success\n",bank_num+73,((uint32_t *)rd_buf)[bank_num]);
		}
		
		printf("rd_htk_data:\n");
		for(int32_t i = 0;i<16;i++)
		{
			printf("0x%x ",rd_buf[i]);
		}
		printf("\n");
		return 0;
	}
	else if (strncmp(argv[2], "chipid", 6) == 0)
	{
		bank_num = 4;
		res = hb_autosense_read(bank_num, &bank_value);
		if(res != 0)
		{
			printf("autosense wr chipd(bank%d) fail,res=0x%x\n",bank_num,res);
			return res;
		}
		printf("autosense rd chipid(bank%d) val=0x%x success\n",bank_num,bank_value);
		
		return 0;
	}
	else if (strncmp(argv[2], "uniqueid", 8) == 0)
	{
		for(bank_num=0;bank_num < 4; bank_num++)
		{
			res = hb_autosense_read(bank_num, &((uint32_t *)rd_buf)[bank_num]);
			if(res != 0)
			{
				printf("autosense wr bank(%d) fail,res=0x%x\n",bank_num,res);
				return res;
			}
			printf("autosense rd bank(%d) val=0x%x success\n",bank_num,((uint32_t *)rd_buf)[bank_num]);
		}
		
		printf("uniqueid:\n");
		for(int32_t i = 0;i<16;i++)
		{
			printf("0x%x ",rd_buf[i]);
		}
		printf("\n");
		return 0;
	}
	else if (strncmp(argv[2], "reset", 5) == 0)
	{
		#if 0
		res = hb_autosense_keep_reset();
		if(res != 0)
		{
			printf("hb_autosense_keep_reset fail,res=0x%x\n",res);
			return res;
		}
		#endif
		printf("hb_autosense_keep_reset success\n");

		return 0;
	}

	
	if(argc > 3) {
		bank_num = strtoul(argv[3],0,0);
	} else {
		hb_hsm_tool_usage();
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	if (strncmp(argv[2], "rd", 2) == 0)
	{
		res = hb_autosense_read(bank_num, &bank_value);
		if(res != 0)
		{
			printf("autosense rd bank(%d) fail,res=0x%x\n",bank_num,res);
			return res;
		}
		printf("autosense rd bank(%d) val=0x%x success\n",bank_num,bank_value);
	}
	else if (strncmp(argv[2], "wr", 2) == 0)
	{
		if(argc > 4) {
			bank_value = strtoul(argv[4],0,0);
		} else {
			hb_hsm_tool_usage();
			return TEEC_ERROR_BAD_PARAMETERS;
		}
		res = hb_autosense_debug_write(bank_num, bank_value);
		if(res != 0)
		{
			printf("autosense wr bank(%d) fail,res=0x%x\n",bank_num,res);
			return res;
		}
		printf("autosense wr bank(%d) val=0x%x success\n",bank_num,bank_value);
	}
	else if (strncmp(argv[2], "multi", 5) == 0)
	{
		res = hb_autosense_debug_ex_test(bank_num);
		if(res != 0)
		{
			printf("autosense debug bank(%d) fail,res=0x%x\n",bank_num,res);
			return res;
		}
		printf("autosense debug bank(%d) success\n",bank_num);
	} 
	else 
	{
		hb_hsm_tool_usage();
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	return 0;
}

uint32_t hb_hsm_lifecycle_main(int argc, char *argv[])
{
	uint32_t lc_value;
	TEEC_Result res;
	
	if(argc < 3) {
		hb_hsm_tool_usage();
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	if (strncmp(argv[2], "rd", 2) == 0)
	{
		res = hb_lifecycle_read(&lc_value);
		if(res != 0)
		{
			printf("lifecycle rd  fail,res=0x%x\n",res);
			return res;
		}
		printf("lifecycle rd=0x%x success\n",lc_value);
	}
	else if (strncmp(argv[2], "wr", 2) == 0)
	{
		if(argc > 3) {
			lc_value = strtoul(argv[3],0,0);
		} else {
			hb_hsm_tool_usage();
			return TEEC_ERROR_BAD_PARAMETERS;
		}
		res = hb_lifecycle_write(lc_value);
		if(res != 0)
		{
			printf("lifecycle wr fail,res=0x%x\n",res);
			return res;
		}
		printf("lifecycle wr val=0x%x success\n",lc_value);
	}
	else if (strncmp(argv[2], "authwr", 6) == 0)
	{
		if(argc > 3) {
			lc_value = strtoul(argv[3],0,0);
		} else {
			hb_hsm_tool_usage();
			return 1;
		}
		res = hb_lifecycle_auth_write(lc_value,hsm_debug_nouce,32,hsm_debug_ktk_iv,12,hsm_debug_gmac,16);
		if(res != 0)
		{
			printf("lifecycle authwr fail,res=0x%x\n",res);
			return res;
		}
		printf("lifecycle authwr val=0x%x success\n",lc_value);
	} else {
		hb_hsm_tool_usage();
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	return 0;
}

int main(int argc, char *argv[])
{
	int32_t i = 0;
	TEEC_Result res = 0;

	if(argc==1) {
		hb_hsm_tool_usage();
		return 0;
	}

	for(i =0; i<argc; i++)
	{
		//printf("argv[%d]=%s\n",i,argv[i]);
	}

	if (strncmp(argv[1], "efuse", 5) == 0)
	{
		res = hb_hsm_efuse_main(argc, argv);
		if(res != 0)
		{
			hb_hsm_tool_usage();
			return 0;
		}
	}
	else if (strncmp(argv[1], "auto", 4) == 0)
	{
		res = hb_hsm_autosense_main(argc, argv);
		if(res != 0)
		{
			hb_hsm_tool_usage();
			return 0;
		}
	}
	else if (strncmp(argv[1], "lc", 2) == 0)
	{
		res = hb_hsm_lifecycle_main(argc, argv);
		if(res != 0)
		{
			hb_hsm_tool_usage();
			return 0;
		}
	} else {
		hb_hsm_tool_usage();
		return 1;
	}

	return res;
}
