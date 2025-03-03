#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <gtest/gtest.h>
#include <unistd.h>
#include <sys/types.h>
extern "C" {
	#include <tee_client_api.h>
	#include <hb_autosense.h>
	#include <common_log.h>
}
#define TAG "[AutosenseTest]"
using namespace ::testing;
class HbAutosenseTest:public testing::Test {
protected:
	static void SetUpTestCase(){
        std::cout << "SetUp HbAutosenseTest API Test case" << std::endl;
	}
	static void TearDownTestCase(){
        std::cout << "TearDown HbAutosenseTest API Test case" << std::endl;
	}
	virtual void SetUp(){
		 perm = 0;
		 val = 0;
	}
	virtual void TearDown(){
	}
public:
	uint32_t perm;
	uint32_t val;
	void *nop;
};
/**
 * @def Efuse permission bit map
 */
#define EFUSE_READ_PERM_BIT		(0x01) /**< efuse read permission bit */
#define EFUSE_WRITE_PERM_BIT	(0x02) /**< efuse write permission bit */
#define EFUSE_LOCK_PERM_BIT		(0x04) /**< efuse lock permission bit */
#define EFUSE_NO_PERMISSIONS 	(0x00) /**< efuse has no permission */
#define EFUSE_ALL_PERMISSIONS 	(EFUSE_READ_PERM_BIT | EFUSE_WRITE_PERM_BIT | EFUSE_LOCK_PERM_BIT)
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
TEEC_Result HSM_Autosense_GetPerm(const uint32_t Bank, uint32_t *Perm)
{
	uint32_t Cnt;
	uint32_t BankNum = ARRAY_SIZE(Efuse_PermTable);
	if(Perm == NULL)
	{
        test_err(TAG, "input value is NULL");
		return TEEC_ERROR_BAD_PARAMETERS;
	}
	if(Bank < 0 || Bank > Efuse_PermTable[BankNum - 1].BankEnd)
	{
        test_err(TAG, "invalid Bank, Bank is %d", Bank);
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
//caseid QT-S06-API-30016
TEST_F (HbAutosenseTest, AutosenseReadTest)
{
	TEEC_Result Res;
	uint32_t i;
	for(i = EFUSE_START_BANK; i <= EFUSE_END_BANK; i++) {
		Res = HSM_Autosense_GetPerm(i, &perm);
		EXPECT_EQ(Res, (uint32_t)TEEC_SUCCESS);
		if((perm & EFUSE_READ_PERM_BIT) != 0) {
			Res = hb_autosense_read(i, &val);
			EXPECT_EQ(Res, (uint32_t)TEEC_SUCCESS);
			break;
		}
	}
	return;
}
//caseid QT-S06-API-30017
TEST_F (HbAutosenseTest, AutosenseRetryReadTest)
{
	TEEC_Result Res;
	uint32_t i;
	for(i = EFUSE_START_BANK; i <= EFUSE_END_BANK; i++) {
		Res = HSM_Autosense_GetPerm(i, &perm);
		EXPECT_EQ(Res, (uint32_t)TEEC_SUCCESS);
		if((perm & EFUSE_READ_PERM_BIT) != 0) {
			Res = hb_autosense_read(i, &val);
			EXPECT_EQ(Res, (uint32_t)TEEC_SUCCESS);
		} else {
			Res = hb_autosense_read(i, &val);
			EXPECT_EQ(Res, (uint32_t)TEEC_ERROR_ACCESS_DENIED);
		}
	}
	return;
}
//caseid QT-S06-API-30018
TEST_F (HbAutosenseTest, AutosenseNoAuthReadTest)
{
	TEEC_Result Res;
	uint32_t i;
	for(i = EFUSE_START_BANK; i <= EFUSE_END_BANK; i++) {
		Res = HSM_Autosense_GetPerm(i, &perm);
		EXPECT_EQ(Res, (uint32_t)TEEC_SUCCESS);
		if((perm & EFUSE_READ_PERM_BIT) == 0) {
			Res = hb_autosense_read(i, &val);
			EXPECT_EQ(Res, (uint32_t)TEEC_ERROR_ACCESS_DENIED);
			break;
		}
	}
	return;
}
//caseid QT-S06-API-30019
TEST_F (HbAutosenseTest, AutosenseErrorBankReadTest)
{
	TEEC_Result Res;
	uint32_t i = 128;
	Res = HSM_Autosense_GetPerm(i, &perm);
	EXPECT_EQ(Res, (uint32_t)TEEC_ERROR_BAD_PARAMETERS);//EXPECT_EQ(Res, (uint32_t)TEEC_ERROR_BAD_PARAMETERS);?
	Res = hb_autosense_read(i, &val);
	EXPECT_EQ(Res, (uint32_t)TEEC_ERROR_ACCESS_DENIED);
	return;
}
//caseid QT-S06-API-30020
TEST_F (HbAutosenseTest, AutosenseValueNullReadTest)
{
	TEEC_Result Res;
	uint32_t i = 1;
	Res = HSM_Autosense_GetPerm(i, &perm);
	EXPECT_EQ(Res, (uint32_t)TEEC_SUCCESS);//EXPECT_EQ(Res, (uint32_t)TEEC_ERROR_BAD_PARAMETERS);?
	Res = hb_autosense_read(i, NULL);
	EXPECT_EQ(Res, (uint32_t)TEEC_ERROR_BAD_PARAMETERS);
	return;
}
//caseid QT-S06-API-30021
TEST_F (HbAutosenseTest, AutosenseReadForkTest)
{
	TEEC_Result Res;
	uint32_t i = 1;	
	pid_t pid;
	pid = fork();
	if (pid > 0) {
		Res = HSM_Autosense_GetPerm(i, &perm);
		EXPECT_EQ(Res, (uint32_t)TEEC_SUCCESS);
		Res = hb_autosense_read(i, &val);
		EXPECT_EQ(Res, (uint32_t)TEEC_SUCCESS);
	}
	else if (pid == 0) {
		pid=fork();
		if(pid == 0){
			Res = HSM_Autosense_GetPerm(i, &perm);
			EXPECT_EQ(Res, (uint32_t)TEEC_SUCCESS);
			Res = hb_autosense_read(i, &val);
			EXPECT_EQ(Res, (uint32_t)TEEC_SUCCESS);
			exit(0);
		}
		else if (pid > 0){
			Res = HSM_Autosense_GetPerm(i, &perm);
			EXPECT_EQ(Res, (uint32_t)TEEC_SUCCESS);
			Res = hb_autosense_read(i, &val);
			EXPECT_EQ(Res, (uint32_t)TEEC_SUCCESS);
			exit(0);
		}
	}
	else {
        test_err(TAG, "fork error");
		exit(0);
	}
	return;
}
