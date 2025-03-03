#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <gtest/gtest.h>
extern "C" {
	#include <tee_client_api.h>
	#include <hb_efuse.h>
	#include <common_log.h>
}
#define TAG "[EfuseTest]"
using namespace ::testing;
class HbEfuseTest:public testing::Test {
protected:
	static void SetUpTestCase(){
          	std::cout << "SetUp HbEfuseTest API Test case" << std::endl;
	}
	static void TearDownTestCase(){
          	std::cout << "TearDown HbEfuseTest API Test case" << std::endl;
	}
	virtual void SetUp(){
	}
	virtual void TearDown(){
	}
public:
	void *nop;
};
#define FPGA_ENV 1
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
    {65, 72, EFUSE_NO_PERMISSIONS},
    {73, 109, EFUSE_READ_PERM_BIT | EFUSE_WRITE_PERM_BIT | EFUSE_LOCK_PERM_BIT},
    {110, 113, EFUSE_READ_PERM_BIT},
    {114, 115, EFUSE_NO_PERMISSIONS},
    {116, 127, EFUSE_NO_PERMISSIONS}, /*antiroll back rw use spec api*/
};
int32_t HSM_Autosense_GetPerm(const uint32_t Bank, uint32_t *Perm)
{
	uint32_t Cnt;
	uint32_t BankNum = ARRAY_SIZE(Efuse_PermTable);
	if(Perm == NULL)
	{
          	test_err(TAG, "input value is NULL");
		return -1;
	}
	if(Bank < 0 || Bank > Efuse_PermTable[BankNum - 1].BankEnd)
	{
          	test_err(TAG, "invalid Bank, Bank is %d",Bank);
		return -1;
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
//caseid QT-S06-API-30022/QT-S06-API-30023
TEST_F (HbEfuseTest, EfuseReadTest)
{
	TEEC_Result Res;
	uint32_t i;
	uint32_t perm;
	uint32_t val;
	for(i = EFUSE_START_BANK; i <= EFUSE_END_BANK; i++) {
		Res = hb_efuse_get_permissions(i, &perm);
		EXPECT_EQ(Res, (uint32_t)TEEC_SUCCESS);
		if((perm & EFUSE_READ_PERM_BIT) != 0) {
			Res = hb_efuse_read(i, &val);
			EXPECT_EQ(Res, (uint32_t)TEEC_SUCCESS);
		}
	}
	return;
}
//caseid QT-S06-API-30024
TEST_F (HbEfuseTest, EfuseNonAuthReadTest)
{
	TEEC_Result Res;
	uint32_t i;
	uint32_t perm;
	uint32_t val;
	for(i = EFUSE_START_BANK; i <= EFUSE_END_BANK; i++) {
		Res = hb_efuse_get_permissions(i, &perm);
		EXPECT_EQ(Res, (uint32_t)TEEC_SUCCESS);
		if((perm & EFUSE_READ_PERM_BIT) == 0) {
			Res = hb_efuse_read(i, &val);
			EXPECT_EQ(Res, (uint32_t)TEEC_ERROR_ACCESS_DENIED);
		}
	}
	return;
}
//caseid QT-S06-API-30025
TEST_F (HbEfuseTest, EfuseReadBank128Test)
{
	TEEC_Result Res;
	uint32_t i = 128;
	uint32_t perm;
	uint32_t val;
	Res = hb_efuse_get_permissions(i, &perm);
	EXPECT_EQ(Res, (uint32_t)TEEC_ERROR_BAD_PARAMETERS);//TEEC_SUCCESS		
	Res = hb_efuse_read(i, &val);
	EXPECT_EQ(Res, (uint32_t)TEEC_ERROR_BAD_PARAMETERS);
	return;
}
//caseid QT-S06-API-30026
TEST_F (HbEfuseTest, EfuseReadValueNullTest)
{
	TEEC_Result Res;
	uint32_t i = 0;
	uint32_t perm;
	Res = hb_efuse_get_permissions(i, &perm);
	EXPECT_EQ(Res, (uint32_t)TEEC_ERROR_BAD_PARAMETERS);//TEEC_SUCCESS		
	Res = hb_efuse_read(i, NULL);
	EXPECT_EQ(Res, (uint32_t)TEEC_ERROR_BAD_PARAMETERS);
	return;
}
//caseid QT-S06-API-30027
TEST_F (HbEfuseTest, EfuseReadForkTest)
{
	TEEC_Result Res;
	uint32_t i ;
	uint32_t perm;
	uint32_t val;
	pid_t pid;
	pid = fork();
	if (pid > 0) {
		for(i = EFUSE_START_BANK; i <= EFUSE_END_BANK; i++) {
			Res = hb_efuse_get_permissions(i, &perm);
			EXPECT_EQ(Res, (uint32_t)TEEC_SUCCESS);
			if((perm & EFUSE_READ_PERM_BIT) != 0) {
				Res = hb_efuse_read(i, &val);
				EXPECT_EQ(Res, (uint32_t)TEEC_SUCCESS);
			} else {
				Res = hb_efuse_read(i, &val);
				EXPECT_EQ(Res, (uint32_t)TEEC_ERROR_ACCESS_DENIED);
			}
		}
	}
	else if (pid == 0) {
		pid=fork();
		if(pid == 0){
			for(i = EFUSE_START_BANK; i <= EFUSE_END_BANK; i++) {
				Res = hb_efuse_get_permissions(i, &perm);
				EXPECT_EQ(Res, (uint32_t)TEEC_SUCCESS);
				if((perm & EFUSE_READ_PERM_BIT) != 0) {
					Res = hb_efuse_read(i, &val);
					EXPECT_EQ(Res, (uint32_t)TEEC_SUCCESS);
				} else {
					Res = hb_efuse_read(i, &val);
					EXPECT_EQ(Res, (uint32_t)TEEC_ERROR_ACCESS_DENIED);
				}
			}
			exit(0);
		}
		else if (pid > 0){
			for(i = EFUSE_START_BANK; i <= EFUSE_END_BANK; i++) {
				Res = hb_efuse_get_permissions(i, &perm);
				EXPECT_EQ(Res, (uint32_t)TEEC_SUCCESS);
				if((perm & EFUSE_READ_PERM_BIT) != 0) {
					Res = hb_efuse_read(i, &val);
					EXPECT_EQ(Res, (uint32_t)TEEC_SUCCESS);
				} else {
					Res = hb_efuse_read(i, &val);
					EXPECT_EQ(Res, (uint32_t)TEEC_ERROR_ACCESS_DENIED);
				} 	
			}
			exit(0);
		}
	}
	else {
        test_err(TAG, "fork error");
		exit(0);
	}
	return;
}
//当前权限和预期权限是否一致
TEST_F (HbEfuseTest, EfusePermCheckTest)
{
	TEEC_Result Res;
	uint32_t i;
	uint32_t perm_efuse;
	uint32_t perm_arr;
	for(i = EFUSE_START_BANK; i <= EFUSE_END_BANK; i++) {
		Res = hb_efuse_get_permissions(i, &perm_efuse);
		EXPECT_EQ(Res, (uint32_t)TEEC_SUCCESS);
		Res = HSM_Autosense_GetPerm(i, &perm_arr);
		EXPECT_EQ(Res, (uint32_t)TEEC_SUCCESS);
		EXPECT_EQ(perm_efuse, perm_arr);
	}
	return;
}
#ifdef FPGA_ENV
//选择一两个bank
TEST_F (HbEfuseTest, EfuseWriteTest)//case id QT-S06-API-30028
{
	TEEC_Result Res;
	uint32_t i;
	uint32_t perm;
	uint32_t val_rd, val_wr, val_rdback;
	for(i = EFUSE_START_BANK; i <= EFUSE_END_BANK; i++) {
		Res = hb_efuse_get_permissions(i, &perm);
		EXPECT_EQ(Res, (uint32_t)TEEC_SUCCESS);
		if((perm & EFUSE_WRITE_PERM_BIT) != 0) {
			val_wr = rand();
			Res = hb_efuse_read(i, &val_rd);
			EXPECT_EQ(Res, (uint32_t)TEEC_SUCCESS);
			Res = hb_efuse_write(i, val_wr);
			EXPECT_EQ(Res, (uint32_t)TEEC_SUCCESS);
			Res = hb_efuse_read(i, &val_rdback);
			EXPECT_EQ(Res, (uint32_t)TEEC_SUCCESS);
			EXPECT_EQ(val_rdback, val_rd | val_wr);
		} else {
			Res = hb_efuse_write(i, val_wr);
			EXPECT_EQ(Res, (uint32_t)TEEC_ERROR_ACCESS_DENIED);
		}
	}
	return;
}
TEST_F (HbEfuseTest, EfuseWriteRandValueTest)//case id QT-S06-API-30028
{
	TEEC_Result Res;
	uint32_t i;
	uint32_t perm;
	uint32_t val_rd, val_wr, val_rdback;
	for(i = EFUSE_START_BANK; i <= EFUSE_END_BANK; i++) {
		Res = hb_efuse_get_permissions(i, &perm);
		EXPECT_EQ(Res, (uint32_t)TEEC_SUCCESS);
		if((perm & EFUSE_WRITE_PERM_BIT) != 0) {
			val_wr = rand();
			Res = hb_efuse_read(i, &val_rd);
			EXPECT_EQ(Res, (uint32_t)TEEC_SUCCESS);
			Res = hb_efuse_write(i, val_wr);
			EXPECT_EQ(Res, (uint32_t)TEEC_SUCCESS);
			Res = hb_efuse_read(i, &val_rdback);
			EXPECT_EQ(Res, (uint32_t)TEEC_SUCCESS);
			EXPECT_EQ(val_rdback, val_rd | val_wr);
		} 
	}
	return;
}
//case id QT-S06-API-30029
TEST_F (HbEfuseTest, EfuseWriteSameValueTest)
{
	TEEC_Result Res;
	uint32_t i ;
	uint32_t perm;
	uint32_t val_rd, val_wr, val_rdback;
	for(i = EFUSE_START_BANK; i <= EFUSE_END_BANK; i++) {
		Res = hb_efuse_get_permissions(i, &perm);
		EXPECT_EQ(Res, (uint32_t)TEEC_SUCCESS);
		if((perm & EFUSE_WRITE_PERM_BIT) != 0) {
			val_wr = 0X01;
			Res = hb_efuse_read(i, &val_rd);
			EXPECT_EQ(Res, (uint32_t)TEEC_SUCCESS);
			Res = hb_efuse_write(i, val_wr);
			EXPECT_EQ(Res, (uint32_t)TEEC_SUCCESS);
			Res = hb_efuse_read(i, &val_rdback);
			EXPECT_EQ(Res, (uint32_t)TEEC_SUCCESS);
			EXPECT_EQ(val_rdback, val_rd | val_wr);
		} 
	}
	return;
}
//case id QT-S06-API-30030
TEST_F (HbEfuseTest, EfuseWritePermTest)
{
	TEEC_Result Res;
	uint32_t i;
	uint32_t perm;
	uint32_t val_wr=0;
	for(i = EFUSE_START_BANK; i <= EFUSE_END_BANK; i++) {
		Res = hb_efuse_get_permissions(i, &perm);
		EXPECT_EQ(Res, (uint32_t)TEEC_SUCCESS);
		if((perm & EFUSE_WRITE_PERM_BIT) == 0) {
			Res = hb_efuse_write(i, val_wr);
			EXPECT_EQ(Res, (uint32_t)TEEC_ERROR_ACCESS_DENIED);
		} 
	}
	return;
}
//case id QT-S06-API-30031
TEST_F (HbEfuseTest, EfuseWriteErrBankTest)
{
	TEEC_Result Res;
	uint32_t i = 128;
	uint32_t perm;
	uint32_t val_wr;
	for(i = EFUSE_START_BANK; i <= EFUSE_END_BANK; i++) {
		Res = hb_efuse_get_permissions(i, &perm);
		EXPECT_EQ(Res, (uint32_t)TEEC_SUCCESS);//TEEC_ERROR_BAD_PARAMETERS
		if((perm & EFUSE_WRITE_PERM_BIT) != 0) {
			val_wr = rand();	
			Res = hb_efuse_write(128, val_wr);
			EXPECT_EQ(Res, (uint32_t)TEEC_ERROR_BAD_PARAMETERS);
		} 
	}
	return;
}
//QT-S06-API-30032??? //待定，选两个bank'
TEST_F (HbEfuseTest, EfuseLockTest)
{
	TEEC_Result res;
	uint32_t i;
	uint32_t perm;
	uint32_t sta;
	for(i = EFUSE_START_BANK; i <= EFUSE_END_BANK; i++) {
		res = hb_efuse_get_permissions(i, &perm);
		EXPECT_EQ(res, (uint32_t)TEEC_SUCCESS);
		if((perm & EFUSE_LOCK_PERM_BIT) != 0) {
			res = hb_efuse_get_lock_status(i, &sta);
			EXPECT_EQ(res, (uint32_t)TEEC_SUCCESS);
			res = hb_efuse_lock(i);
			if(sta == 0) {
				EXPECT_EQ(res, (uint32_t)TEEC_SUCCESS);
				res = hb_efuse_get_lock_status(i, &sta);
				EXPECT_EQ(res, (uint32_t)TEEC_SUCCESS);
				EXPECT_EQ(sta, 1u);
				res = hb_efuse_write(i, 0x5a5a5a5a);
				EXPECT_EQ(res, TEEC_ERROR_ACCESS_DENIED);
			} else {
				EXPECT_EQ(res, (uint32_t)TEEC_SUCCESS);
				res = hb_efuse_write(i, 0x5a5a5a5a);
				EXPECT_EQ(res, TEEC_ERROR_ACCESS_DENIED);
			}
		} 
		else {
			res = hb_efuse_lock(i);
			EXPECT_EQ(res, TEEC_ERROR_ACCESS_DENIED);
		}
	}
	return;
}
//QT-S06-API-30033//是否可以手动测
TEST_F (HbEfuseTest, EfuseLockWriteTest)
{
	TEEC_Result res;
	uint32_t i;
	uint32_t perm;
	uint32_t sta;
	for(i = EFUSE_START_BANK; i <= EFUSE_END_BANK; i++) {
		res = hb_efuse_get_permissions(i, &perm);
		EXPECT_EQ(res, (uint32_t)TEEC_SUCCESS);
		if((perm & EFUSE_LOCK_PERM_BIT) != 0) {
			res = hb_efuse_get_lock_status(i, &sta);
			EXPECT_EQ(res, (uint32_t)TEEC_SUCCESS);
			res = hb_efuse_lock(i); 
			if(sta == 0) {
				EXPECT_EQ(res, (uint32_t)TEEC_SUCCESS);
				res = hb_efuse_get_lock_status(i, &sta);
				EXPECT_EQ(res, (uint32_t)TEEC_SUCCESS);
				EXPECT_EQ(sta, 1u);
				res = hb_efuse_write(i, 0x5a5a5a5a);
				EXPECT_EQ(res, TEEC_ERROR_ACCESS_DENIED);
			}
		} 
	}
	return;
}
//QT-S06-API-30034 lock获取状态
TEST_F (HbEfuseTest, EfuseLockPermTest)
{
	TEEC_Result res;
	uint32_t i;
	uint32_t perm;
	uint32_t sta;
	for(i = EFUSE_START_BANK; i <= EFUSE_END_BANK; i++) {
		res = hb_efuse_get_permissions(i, &perm);
		EXPECT_EQ(res, (uint32_t)TEEC_SUCCESS);
		if((perm & EFUSE_LOCK_PERM_BIT) == 0) {
			res = hb_efuse_get_lock_status(i, &sta);
			if (sta != 0){
				res = hb_efuse_lock(i);
				EXPECT_EQ(res, TEEC_ERROR_ACCESS_DENIED);
			}
		} 
	}
	return;
}
//QT-S06-API-30035
TEST_F (HbEfuseTest, EfuseLockErrBankTest)
{
	TEEC_Result res;
	uint32_t i;
	uint32_t perm;
	uint32_t sta;
	for(i = EFUSE_START_BANK; i <= EFUSE_END_BANK; i++) {
		res = hb_efuse_get_permissions(i, &perm);
		EXPECT_EQ(res, (uint32_t)TEEC_SUCCESS);
		if((perm & EFUSE_LOCK_PERM_BIT) != 0) {
			res = hb_efuse_get_lock_status(i, &sta);
			EXPECT_EQ(res, (uint32_t)TEEC_SUCCESS);
			res = hb_efuse_lock(128);
			EXPECT_EQ(res, TEEC_ERROR_BAD_PARAMETERS);
		} 
	}
	return;
}
//QT-S06-API-30036
TEST_F (HbEfuseTest, EfuseLockGetErrBankTest)
{
	TEEC_Result res;
	uint32_t i;
	uint32_t perm;
	uint32_t sta;
	for(i = EFUSE_START_BANK; i <= EFUSE_END_BANK; i++) {
		res = hb_efuse_get_permissions(i, &perm);
		EXPECT_EQ(res, (uint32_t)TEEC_SUCCESS);
		if((perm & EFUSE_LOCK_PERM_BIT) != 0) {
			res = hb_efuse_get_lock_status(128, &sta);
			EXPECT_EQ(res, TEEC_ERROR_BAD_PARAMETERS);
		} 
	}
	return;
}
//QT-S06-API-30037
TEST_F (HbEfuseTest, EfuseLockStaNullTest)
{
	TEEC_Result res;
	uint32_t i;
	uint32_t perm;
	for(i = EFUSE_START_BANK; i <= EFUSE_END_BANK; i++) {
		res = hb_efuse_get_permissions(i, &perm);
		EXPECT_EQ(res, (uint32_t)TEEC_SUCCESS);
		if((perm & EFUSE_LOCK_PERM_BIT) != 0) {
			res = hb_efuse_get_lock_status(i, NULL);
			EXPECT_EQ(res, TEEC_ERROR_BAD_PARAMETERS);
		} 
	}
	return;
}
//caseid QT-S06-API-30038
TEST_F (HbEfuseTest, EfuseLockForkGetStaTest)
{
	TEEC_Result res;
	uint32_t i;
	uint32_t perm;
	uint32_t sta;
	pid_t pid;
	pid = fork();
	if (pid > 0) {
		for(i = EFUSE_START_BANK; i <= EFUSE_END_BANK; i++) {
			res = hb_efuse_get_permissions(i, &perm);
			EXPECT_EQ(res, (uint32_t)TEEC_SUCCESS);
			if((perm & EFUSE_LOCK_PERM_BIT) != 0) {
				res = hb_efuse_get_lock_status(i, &sta);
				EXPECT_EQ(res, (uint32_t)TEEC_SUCCESS);
			} 
		}
	}
	else if (pid == 0) {
		pid=fork();
		if(pid == 0){
			for(i = EFUSE_START_BANK; i <= EFUSE_END_BANK; i++) {
				res = hb_efuse_get_permissions(i, &perm);
				EXPECT_EQ(res, (uint32_t)TEEC_SUCCESS);
				if((perm & EFUSE_LOCK_PERM_BIT) != 0) {
					res = hb_efuse_get_lock_status(i, &sta);
					EXPECT_EQ(res, (uint32_t)TEEC_SUCCESS);
				} 
			}
			exit(0);
		}
		else if (pid > 0){
			for(i = EFUSE_START_BANK; i <= EFUSE_END_BANK; i++) {
				res = hb_efuse_get_permissions(i, &perm);
				EXPECT_EQ(res, (uint32_t)TEEC_SUCCESS);
				if((perm & EFUSE_LOCK_PERM_BIT) != 0) {
					res = hb_efuse_get_lock_status(i, &sta);
					EXPECT_EQ(res, (uint32_t)TEEC_SUCCESS);
				} 
			}
			exit(0);
		}
	}
	else {
		test_err(TAG, "fork error");
		exit(0);
	}
	return;
}
//QT-S06-API-30039
TEST_F (HbEfuseTest, EfuseLockGetPermTest)
{
	TEEC_Result res;
	uint32_t i;
	uint32_t perm;
	uint32_t sta;
	for(i = EFUSE_START_BANK; i <= EFUSE_END_BANK; i++) {
		res = hb_efuse_get_permissions(i, &perm);
		EXPECT_EQ(res, (uint32_t)TEEC_SUCCESS);
		if((perm & EFUSE_LOCK_PERM_BIT) != 0) {
			res = hb_efuse_get_lock_status(i, &sta);
			EXPECT_EQ(res, (uint32_t)TEEC_SUCCESS);
			//res = hb_efuse_lock(i);
			if(sta == 0) {
				EXPECT_EQ(res, (uint32_t)TEEC_SUCCESS);
				res = hb_efuse_get_lock_status(i, &sta);
				EXPECT_EQ(res, (uint32_t)TEEC_SUCCESS);
				EXPECT_EQ(sta, 1u);
				res = hb_efuse_write(i, 0x5a5a5a5a);
				EXPECT_EQ(res, TEEC_ERROR_ACCESS_DENIED);
			} else {
				EXPECT_EQ(res, (uint32_t)TEEC_SUCCESS);
				res = hb_efuse_write(i, 0x5a5a5a5a);
				EXPECT_EQ(res, TEEC_ERROR_ACCESS_DENIED);
			}
		}
	}
	return;
}
//QT-S06-API-30040
TEST_F (HbEfuseTest, EfuseLockGetPermErrBankTest)
{
	TEEC_Result res;
	uint32_t i = 128;
	uint32_t perm;
	res = hb_efuse_get_permissions(i, &perm);
	EXPECT_EQ(res, TEEC_ERROR_BAD_PARAMETERS);	
	return;
}
//QT-S06-API-30041
TEST_F (HbEfuseTest, EfuseLockGetPermNullTest)
{
	TEEC_Result res;
	uint32_t i;
	for(i = EFUSE_START_BANK; i <= EFUSE_END_BANK; i++) {
		res = hb_efuse_get_permissions(i, NULL);
		EXPECT_EQ(res, TEEC_ERROR_BAD_PARAMETERS);
	}
	return;
}
//QT-S06-API-30042//单进程
TEST_F (HbEfuseTest, EfuseLockForkGetPermTest)
{
	TEEC_Result res;
	uint32_t i;
	uint32_t perm;
	uint32_t sta;
	pid_t pid;
	pid = fork();
	if (pid > 0) {
		for(i = EFUSE_START_BANK; i <= EFUSE_END_BANK; i++) {
			res = hb_efuse_get_permissions(i, &perm);
			EXPECT_EQ(res, (uint32_t)TEEC_SUCCESS);
			if((perm & EFUSE_LOCK_PERM_BIT) != 0) {
				res = hb_efuse_get_lock_status(i, &sta);
				EXPECT_EQ(res, (uint32_t)TEEC_SUCCESS);
				//res = hb_efuse_lock(i);
				if(sta == 0) {
					EXPECT_EQ(res, (uint32_t)TEEC_SUCCESS);
					res = hb_efuse_get_lock_status(i, &sta);
					EXPECT_EQ(res, (uint32_t)TEEC_SUCCESS);
					EXPECT_EQ(sta, 1u);
					res = hb_efuse_write(i, 0x5a5a5a5a);
					EXPECT_EQ(res, TEEC_ERROR_ACCESS_DENIED);
				} else {
					EXPECT_EQ(res, (uint32_t)TEEC_SUCCESS);
					res = hb_efuse_write(i, 0x5a5a5a5a);
					EXPECT_EQ(res, TEEC_ERROR_ACCESS_DENIED);
				}
			}
		}
	}
	else if (pid == 0) {
		pid=fork();
		if(pid == 0){
			for(i = EFUSE_START_BANK; i <= EFUSE_END_BANK; i++) {
				res = hb_efuse_get_permissions(i, &perm);
				EXPECT_EQ(res, (uint32_t)TEEC_SUCCESS);
				if((perm & EFUSE_LOCK_PERM_BIT) != 0) {
					res = hb_efuse_get_lock_status(i, &sta);
					EXPECT_EQ(res, (uint32_t)TEEC_SUCCESS);
					//res = hb_efuse_lock(i);
					if(sta == 0) {
						EXPECT_EQ(res, (uint32_t)TEEC_SUCCESS);
						res = hb_efuse_get_lock_status(i, &sta);
						EXPECT_EQ(res, (uint32_t)TEEC_SUCCESS);
						EXPECT_EQ(sta, 1u);
						res = hb_efuse_write(i, 0x5a5a5a5a);
						EXPECT_EQ(res, TEEC_ERROR_ACCESS_DENIED);
					} else {
						EXPECT_EQ(res, (uint32_t)TEEC_SUCCESS);
						res = hb_efuse_write(i, 0x5a5a5a5a);
						EXPECT_EQ(res, TEEC_ERROR_ACCESS_DENIED);
					}
				}
			}
			exit(0);
		}
		else if (pid > 0){
			for(i = EFUSE_START_BANK; i <= EFUSE_END_BANK; i++) {
					res = hb_efuse_get_permissions(i, &perm);
					EXPECT_EQ(res, (uint32_t)TEEC_SUCCESS);
					if((perm & EFUSE_LOCK_PERM_BIT) != 0) {
						res = hb_efuse_get_lock_status(i, &sta);
						EXPECT_EQ(res, (uint32_t)TEEC_SUCCESS);
						//res = hb_efuse_lock(i);
						if(sta == 0) {
							EXPECT_EQ(res, (uint32_t)TEEC_SUCCESS);
							res = hb_efuse_get_lock_status(i, &sta);
							EXPECT_EQ(res, (uint32_t)TEEC_SUCCESS);
							EXPECT_EQ(sta, 1u);
							res = hb_efuse_write(i, 0x5a5a5a5a);
							EXPECT_EQ(res, TEEC_ERROR_ACCESS_DENIED);
						} else {
							EXPECT_EQ(res, (uint32_t)TEEC_SUCCESS);
							res = hb_efuse_write(i, 0x5a5a5a5a);
							EXPECT_EQ(res, TEEC_ERROR_ACCESS_DENIED);
						}
				 	}
			}
			exit(0);
		}
	}
	else {
		test_err(TAG, "fork error");
		exit(0);
	}
	return;
}
uint8_t Iv[] = { 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99, 0x00, 0xaa, 0xbb };
uint8_t Nouce[] = { 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99, 0x00, 0xaa, 0xbb, 0xcc, 0xdd, 0xee, 0xff,
			0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99, 0x00, 0xaa, 0xbb, 0xcc, 0xdd, 0xee, 0xff };
uint8_t Gmac[] = { 0x87, 0xc2, 0xe0, 0xd9, 0xe1, 0x22, 0x08, 0x19, 0x21, 0x02, 0x8f, 0x49, 0x0b, 0x11, 0xc5, 0x07 };
TEST_F (HbEfuseTest, EfuseAntiRWTest)
{
	TEEC_Result res;
	uint32_t i;
	uint32_t anti;
	Nouce[0]++;
	res = hb_efuse_host_anti_write(1, Nouce, sizeof(Nouce), Iv, sizeof(Iv), Gmac, sizeof(Gmac));
	EXPECT_EQ(res, TEEC_ERROR_ACCESS_DENIED);
	Nouce[0]--;
	for(i = 0; i <= 100; i++) {
		res = hb_efuse_host_anti_write(i, Nouce, sizeof(Nouce), Iv, sizeof(Iv), Gmac, sizeof(Gmac));
		EXPECT_EQ(res, (uint32_t)TEEC_SUCCESS);
		res = hb_efuse_host_anti_read(&anti);
		EXPECT_EQ(res, (uint32_t)TEEC_SUCCESS);
		EXPECT_EQ(anti, i);
	}
	return;
}
//case id QT-S06-API-30073
TEST_F (HbEfuseTest, EfuseAntiWTest)
{
	TEEC_Result res;
	res = hb_efuse_host_anti_write(1, Nouce, sizeof(Nouce), Iv, sizeof(Iv), Gmac, sizeof(Gmac));
	EXPECT_EQ(res, (uint32_t)TEEC_SUCCESS);
	return;
}
//case id QT-S06-API-30074 //策略 谨慎测试
TEST_F (HbEfuseTest, EfuseAntiWUpdateFailTest)
{
	uint32_t anti;
	TEEC_Result res;
	res = hb_efuse_host_anti_read(&anti);
	for(int i = anti; i > 0; i--){
		res = hb_efuse_host_anti_write(1, Nouce, sizeof(Nouce), Iv, sizeof(Iv), Gmac, sizeof(Gmac));
		EXPECT_EQ(res, TEEC_ERROR_ACCESS_DENIED);
	}
	return;
}
//case id QT-S06-API-30075
TEST_F (HbEfuseTest, EfuseAntiWNouceNull32Test)
{
	TEEC_Result res;
	res = hb_efuse_host_anti_write(1, NULL, sizeof(Nouce), Iv, sizeof(Iv), Gmac, sizeof(Gmac));
	EXPECT_EQ(res, TEEC_ERROR_BAD_PARAMETERS);
	return;
}
//case id QT-S06-API-30076
TEST_F (HbEfuseTest, EfuseAntiWNouceNo32Test)
{
	TEEC_Result res;
	res = hb_efuse_host_anti_write(1, Nouce, sizeof(Gmac), Iv, sizeof(Iv), Gmac, sizeof(Gmac));
	EXPECT_EQ(res, TEEC_ERROR_BAD_PARAMETERS);
	return;
}
//case id QT-S06-API-30077
TEST_F (HbEfuseTest, EfuseAntiWIvNullTest)
{
	TEEC_Result res;
	res = hb_efuse_host_anti_write(1, Nouce, sizeof(Nouce), NULL, sizeof(Iv), Gmac, sizeof(Gmac));
	EXPECT_EQ(res, TEEC_ERROR_BAD_PARAMETERS);
	return;
}
//case id QT-S06-API-30078
TEST_F (HbEfuseTest, EfuseAntiWIvNo12Test)
{
	TEEC_Result res;
	res = hb_efuse_host_anti_write(1, Nouce, sizeof(Nouce), Iv, sizeof(Nouce), Gmac, sizeof(Gmac));
	EXPECT_EQ(res, TEEC_ERROR_BAD_PARAMETERS);
	return;
}
//case id QT-S06-API-30079
TEST_F (HbEfuseTest, EfuseAntiWGmacNullTest)
{
	TEEC_Result res;
	res = hb_efuse_host_anti_write(1, Nouce, sizeof(Nouce), Iv, sizeof(Iv), NULL, sizeof(Gmac));
	EXPECT_EQ(res, TEEC_ERROR_BAD_PARAMETERS);
	return;
}
//case id QT-S06-API-30080
TEST_F (HbEfuseTest, EfuseAntiWErrorValueTest)
{
	uint8_t Gmac[] = { 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff };
	TEEC_Result res;
	res = hb_efuse_host_anti_write(1, Nouce, sizeof(Nouce), Iv, sizeof(Iv), Gmac, sizeof(Gmac));
	EXPECT_EQ(res, TEEC_ERROR_ACCESS_DENIED);
	return;
}
//case id QT-S06-API-30081
TEST_F (HbEfuseTest, EfuseAntiWGmacNo16Test)
{
	TEEC_Result res;
	res = hb_efuse_host_anti_write(1, Nouce, sizeof(Nouce), Iv, sizeof(Iv), Gmac, sizeof(Nouce));
	EXPECT_EQ(res, TEEC_ERROR_BAD_PARAMETERS);
	return;
}
//case id QT-S06-API-30082
TEST_F (HbEfuseTest, EfuseAntiReadTest)
{
	TEEC_Result res;
	uint32_t anti;
	res = hb_efuse_host_anti_read(&anti);
	EXPECT_EQ(res, (uint32_t)TEEC_SUCCESS);
	return;
}
//case id QT-S06-API-30083
TEST_F (HbEfuseTest, EfuseAntiReadRetryTest)
{
	TEEC_Result res;
	uint32_t i;
	uint32_t anti;
	uint32_t antinew;
	res = hb_efuse_host_anti_read(&anti);
	for(i = 0; i <= 100; i++) {
		res = hb_efuse_host_anti_read(&antinew);
		EXPECT_EQ(res, (uint32_t)TEEC_SUCCESS);
		EXPECT_EQ(anti, antinew);
	}
	return;
}
//case id QT-S06-API-30084
TEST_F (HbEfuseTest, EfuseAntiReadNullTest)
{
	TEEC_Result res;
	res = hb_efuse_host_anti_read(NULL);
	EXPECT_EQ(res, TEEC_ERROR_BAD_PARAMETERS);
	return;
}
//QT-S06-API-30085
TEST_F (HbEfuseTest, EfuseAntiForkReadTest)
{
	TEEC_Result res;
	uint32_t anti;
	pid_t pid;
	pid = fork();
	if (pid > 0) {
		res = hb_efuse_host_anti_read(&anti);
		EXPECT_EQ(res, (uint32_t)TEEC_SUCCESS);
	}
	else if (pid == 0) {
		pid=fork();
		if(pid == 0){
			res = hb_efuse_host_anti_read(&anti);
			EXPECT_EQ(res, (uint32_t)TEEC_SUCCESS);
			exit(0); 
		}
		else if (pid > 0){
			res = hb_efuse_host_anti_read(&anti);
			EXPECT_EQ(res, (uint32_t)TEEC_SUCCESS);
			exit(0); 	
		}
	}
	else {
		test_err(TAG, "fork error");
		exit(0);
	}
	return;
}
//caseid QT-S06-API-30086
TEST_F (HbEfuseTest, EfuseDestroyTest)
{
	TEEC_Result res;
	res = hb_efuse_destroy_key(Nouce, sizeof(Nouce), Iv, sizeof(Iv), Gmac, sizeof(Gmac));
	EXPECT_EQ(res, (uint32_t)TEEC_SUCCESS);
	return;
}
//case id QT-S06-API-30087不支持
TEST_F (HbEfuseTest, EfuseDestroyRetryTest)
{
	uint32_t i;
	TEEC_Result res;
	for(i = 0;i<10;i++){
		res = hb_efuse_destroy_key(Nouce, sizeof(Nouce), Iv, sizeof(Iv), Gmac, sizeof(Gmac));
		EXPECT_EQ(res, (uint32_t)TEEC_SUCCESS);
	}
	return;
}
//case id QT-S06-API-30088
TEST_F (HbEfuseTest, EfuseDestroyNouceNullTest)
{
	TEEC_Result res;
	res = hb_efuse_destroy_key(NULL, sizeof(Nouce), Iv, sizeof(Iv), Gmac, sizeof(Gmac));
	EXPECT_EQ(res, TEEC_ERROR_BAD_PARAMETERS);
	return;
}
//case id QT-S06-API-30089
TEST_F (HbEfuseTest, EfuseDestroyNouceNo12Test)
{
	TEEC_Result res;
	res = hb_efuse_destroy_key(Nouce, sizeof(Gmac), Iv, sizeof(Iv), Gmac, sizeof(Gmac));
	EXPECT_EQ(res, TEEC_ERROR_BAD_PARAMETERS);
	return;
}
//case id QT-S06-API-30090
TEST_F (HbEfuseTest, EfuseDestroyIvNullTest)
{
	TEEC_Result res;
	res = hb_efuse_destroy_key(Nouce, sizeof(Nouce), NULL, sizeof(Iv), Gmac, sizeof(Gmac));
	EXPECT_EQ(res, TEEC_ERROR_BAD_PARAMETERS);
	return;
}
//case id QT-S06-API-30091
TEST_F (HbEfuseTest, EfuseDestroyIvNo12Test)
{
	TEEC_Result res;
	res = hb_efuse_destroy_key(Nouce, sizeof(Nouce), Iv, sizeof(Gmac), Gmac, sizeof(Gmac));
	EXPECT_EQ(res, TEEC_ERROR_BAD_PARAMETERS);
	return;
}
//case id QT-S06-API-30092
TEST_F (HbEfuseTest, EfuseDestroyGmacNullTest)
{
	
	TEEC_Result res;
	res = hb_efuse_destroy_key(Nouce, sizeof(Nouce), Iv, sizeof(Iv), NULL, sizeof(Gmac));
	EXPECT_EQ(res, TEEC_ERROR_BAD_PARAMETERS);
	return;
}
//case id QT-S06-API-30093
TEST_F (HbEfuseTest, EfuseDestroyGmacErrorValueTest)
{
	uint8_t Gmac[] = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
	TEEC_Result res;
	res = hb_efuse_destroy_key(Nouce, sizeof(Nouce), Iv, sizeof(Iv), Gmac, sizeof(Gmac));
	EXPECT_EQ(res, TEEC_ERROR_ACCESS_DENIED);
	return;
}
//case id QT-S06-API-30094
TEST_F (HbEfuseTest, EfuseDestroyGmacNo16Test)
{
	TEEC_Result res;
	res = hb_efuse_destroy_key(Nouce, sizeof(Nouce), Iv, sizeof(Iv), Gmac, sizeof(Iv));
	EXPECT_EQ(res, TEEC_ERROR_BAD_PARAMETERS);
	return;
}
#endif
