#include "gtest/gtest.h"
#include "sec_st_function.h"
#include <stdlib.h>

#ifdef TAG
#undef TAG
#endif

#define TAG "TESTAPI"

using namespace ::testing;
class Secure_StorageApiTest:public testing::Test {
protected:
    static void SetUpTestCase(){
    	std::cout << "SetUp Secure_Storage Api Test case" << std::endl;
	}
	static void TearDownTestCase(){
		std::cout << "TearDown Secure_Storage API Test case" << std::endl;
	}
	virtual void SetUp(){

	}
	virtual void TearDown(){

	}
public:
        void *nop;
};

//QT-S21-API-34012
TEST_F(Secure_StorageApiTest, DefaultkeyRegisterUserkeyEncrypt){
	persist_params params;
	memset(&params, 0x00, sizeof(persist_params));
	params.encrypt = true;
	params.userkey = true;
	params.store_type = 0;
	params.cipher_type = 1;
	params.hash_type = 1;
	for(int i = 0; i < loop_time; i++){
		test_persist_write_read(&params);
	}
}
//QT-S21-API-34013
TEST_F(Secure_StorageApiTest, EncryptDectpryRetryNofileTest){
	persist_params params;
	memset(&params, 0x00, sizeof(persist_params));
	params.store_type = 0;
	params.path_flag = true;
	params.redec_flag = true;
	params.data_source = true;
	params.data_len = data_len;
	for (int i = 0; i < 9; i++){
		for (int j = 1; j < 3; j++){
			params.cipher_type = i;
			params.hash_type = j;
			test_persist_data(&params);
		}
	}
}
//QT-S21-API-34014
TEST_F(Secure_StorageApiTest, EncryptDectpryRetryWithfileTest){
	persist_params params;
	memset(&params, 0x00, sizeof(persist_params));
	params.redec_flag = true;
	params.path_index = pathindex;
	params.cipher_type = 1;
	params.hash_type = 1;
	params.store_type = 0;
	test_persist_data(&params);
}
//QT-S21-API-34020
TEST_F(Secure_StorageApiTest, NewUserkeyDectpryWithoutfile){
	persist_params params;
	memset(&params, 0x00, sizeof(persist_params));
	params.path_flag = true;
	params.redec_flag = true;
	params.store_type = 0;
	params.register_key = true;
	params.index = pathindex;
	params.data_source = true;
	params.data_len = data_len;
	for (int i = 0;i < 9; i++){
		for (int j = 1;j < 3; j++){
			params.cipher_type = i;
			params.hash_type = j;
			test_persist_data(&params);
		}
	}
}
//QT-S21-API-34021
TEST_F(Secure_StorageApiTest, NewUserkeyDectpryWithfile){
	persist_params params;
	memset(&params, 0x00, sizeof(persist_params));
	params.redec_flag = true;
	params.del_full = true;
	params.path_index = 1;
	params.index = pathindex;
	params.cipher_type = 0;
	params.hash_type = 2;
	params.store_type = 1;
	params.register_key = true;
	test_persist_data(&params);
}
//QT-S21-API-34022
TEST_F(Secure_StorageApiTest, RestartServiceBeforeDecrypt){
	persist_params params;
	memset(&params, 0x00, sizeof(persist_params));
	params.redec_flag = true;
	params.path_index = 0;
	params.cipher_type = 1;
	params.hash_type = 1;
	params.store_type = 0;
	params.restart_server = true;
	test_persist_data(&params);
}
//QT-S21-API-34023
TEST_F(Secure_StorageApiTest, DestoryKeyBeforeDecrypt){
	persist_params params;
	memset(&params, 0x00, sizeof(persist_params));
	params.path_flag = true;
	params.cipher_type = 0;
	params.hash_type = 2;
	params.store_type = 0;
	params.index = pathindex;
	params.register_key = true;
	params.destorykey = true;
	test_persist_data(&params);
}
//QT-S21-API-34031
TEST_F(Secure_StorageApiTest, DeleteDataRetryTest){
	persist_params params;
	memset(&params, 0x00, sizeof(persist_params));
	params.redec_flag = true;
	params.path_index = 0;
	params.cipher_type = 1;
	params.hash_type = 1;
	params.store_type = 0;
	params.redel_flag = true;
	test_persist_data(&params);
}

//QT-S21-API-34032
TEST_F(Secure_StorageApiTest, RegisterUnregisterkeyRetryTest){
	int32_t fd;
	int64_t ret;
	for(int i = 0; i < loop_time; i++){
		test_info(TAG,"register");
		fd = hb_persist_register();
		EXPECT_GT(fd, 0);
		sleep(pathindex);
		test_info(TAG,"unregister");
		ret = hb_persist_unregister(fd);
		EXPECT_EQ(ret, 0);
	}
}
//QT-S21-API-34033
TEST_F(Secure_StorageApiTest, RegisterUnregisterUsrkeyRetryTest){
	persist_params params;
	memset(&params, 0x00, sizeof(persist_params));
	params.register_key = true;
	params.registerloop = true;
	params.loop = loop_time;
	test_persist_data(&params);
}
//QT-S21-API-34036 38 41 42 43 44 46 47
TEST_F(Secure_StorageApiTest, KeyimportRetryTest){
	key_data data;
	memset(&data, 0x00, sizeof(key_data));
	data.index = pathindex;
	data.back = true;
	data.store_mode = 0;
	data.keyread = true;
	data.specread = true;
	data.keyinfo = true;
	data.keydel = true;
	data.datadel = true;
	data.reimport = true;
	data.reinvalite = true;
	data.redatadel = true;
	data.rekeydel = true;
	data.loop = loop_time;
	test_key_management(&data);
}
//QT-S21-API-34037
TEST_F(Secure_StorageApiTest, PubkeyRetryTest){
	key_data data;
	memset(&data, 0x00, sizeof(key_data));
	data.index = pathindex;
	data.back = true;
	data.store_mode = 0;
	data.pubkeyread = true;
	data.keydel = true;
	data.loop = loop_time;
	test_key_management(&data);
}
//QT-S21-API-34045
TEST_F(Secure_StorageApiTest, KeydesimportReadRetryTest){
	key_data data;
	memset(&data, 0x00, sizeof(key_data));
	data.index = pathindex;
	data.back = true;
	data.store_mode = 1;
	data.desc = true;
	data.keyread = true;
	data.specread = true;
	data.keyinfo = true;
	data.keydel = true;
	data.datadel = true;
	data.reimport = true;
	data.reinvalite = true;
	data.redatadel = true;
	data.rekeydel = true;
	data.loop = loop_time;
	test_key_management(&data);
}

//QT-S21-API-34048
TEST_F(Secure_StorageApiTest, NoBackInitDinitRetryTest){
    for(int i = 0; i < loop_time; i++){
		test_info(TAG,"looptimes:%d",i);
        EXPECT_EQ(0, hb_st_key_init("SecStorMain", NULL));
        EXPECT_EQ(0, hb_st_key_deinit());
    }
}
//QT-S21-API-34049
TEST_F(Secure_StorageApiTest, BackInitDinitRetryTest){
    for(int i = 0; i < loop_time; i++){
		test_info(TAG,"looptimes:%d",i);
        EXPECT_EQ(0, hb_st_key_init("SecStorMain", "SecStorBackup"));
        EXPECT_EQ(0, hb_st_key_deinit());
    }
}
//QT-S21-API-34051
TEST_F(Secure_StorageApiTest, DeletefullRetryReeTest){
	persist_params params;
	memset(&params, 0x00, sizeof(persist_params));
	params.redec_flag = true;
	params.path_index = 1;
	params.cipher_type = 0;
	params.hash_type = 2;
	params.store_type = 1;
	params.del_full = true;
	params.redel_flag = true;
	test_persist_data(&params);
}

//QT-S21-API-34039 QT-S21-API-34040
TEST_F (Secure_StorageApiTest, UpdateSearchTest){
	stability_data sta_data;
    memset(&sta_data, 0x00, sizeof(stability_data));
	sta_data.skeyread = true;
	sta_data.store = true;
	sta_data.importkey = true;
    sta_data.update = true;
	sta_data.search = true;
	sta_data.index = HB_ST_AES128_TEST;
	for (int i = 0; i < loop_time; i++) { 
		test_managekey(&sta_data);
	}
}

TEST_F(Secure_StorageApiTest, UpdateTest)
{
	hb_mem_common_buf_t tmp_buf, data_buf, updata_buf;
	key_serial_t key_ser1, key_ser2;
	tmp_buf.virt_addr = NULL; data_buf.virt_addr = NULL;
	updata_buf.virt_addr = NULL;
	unsigned char* skeybuf1 = NULL;
	unsigned char* skeybuf2 = NULL;
	char *update_pload = NULL;
	EXPECT_EQ(0, hb_st_key_init(NULL, NULL));
	for (int i = HB_ST_AES128_TEST; i <= HB_ST_X448_TEST; i++) {
		test_info(TAG,"i:%d",i);
		size_t buflen = key_info_map[i].keysize;
		char *pload = key_info_map[i].newkey;
		int pload_len = strlen(pload);
		/*key_ser1 read buffer*/
		tmp_buf = malloc_hbmem(buflen);
		skeybuf1 = (unsigned char*)tmp_buf.virt_addr;
		EXPECT_NE(nullptr, skeybuf1);
		memset(skeybuf1, 0, buflen);
		/*key_ser2 read buffer*/
		data_buf = malloc_hbmem(buflen);
		skeybuf2 = (unsigned char*)data_buf.virt_addr;
		EXPECT_NE(nullptr, skeybuf2);
		memset(skeybuf2, 0, buflen);
		/* 生成密钥 */
		if (i == HB_ST_SM9_TEM_TEST) {
			key_ser1 = sm9GenkeyTest(false);
			key_ser2 = sm9GenkeyTest(false);
		}else{
			key_ser1 = hb_st_key_add("secure-key", keydesc1, pload, pload_len, -4);
			key_ser2 = hb_st_key_add("secure-key", keydesc2, pload, pload_len, -4);
		}
		test_info(TAG,"key_ser1:%ld",key_ser1);
		EXPECT_GT(key_ser1, 0);
		test_info(TAG,"key_ser2:%ld",key_ser2);
		EXPECT_GT(key_ser2, 0);
		/* 注销密钥 */
		keyupdate_compare(key_ser1, skeybuf1, buflen, key_ser2, skeybuf2, 
										updata_buf, update_pload, true);
		EXPECT_EQ(hb_st_key_invalidate(key_ser1),0);
		EXPECT_EQ(hb_st_key_invalidate(key_ser2),0);
		if (data_buf.virt_addr){
			free_hbmem(data_buf);
			data_buf.virt_addr = NULL;
		}
		if (tmp_buf.virt_addr){
			free_hbmem(tmp_buf);
			tmp_buf.virt_addr = NULL;
		}
		if (updata_buf.virt_addr){
			free_hbmem(updata_buf);
			updata_buf.virt_addr = NULL;
		}
	}
	EXPECT_EQ(hb_st_key_deinit(), 0);
}