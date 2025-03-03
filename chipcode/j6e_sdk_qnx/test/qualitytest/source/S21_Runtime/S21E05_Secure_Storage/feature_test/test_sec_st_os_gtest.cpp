#include "gtest/gtest.h"
#include "sec_st_function.h"
#include <stdlib.h>

#ifdef TAG
#undef TAG
#endif

#define TAG "TESTOS"


using namespace ::testing;
class Secure_StorageOSTest:public testing::Test {
protected:
    static void SetUpTestCase(){
        std::cout << "SetUp Secure_Storage OS Test case" << std::endl;
    }
    static void TearDownTestCase(){
        std::cout << "TearDown Secure_Storage OS Test case" << std::endl;
    }
    virtual void SetUp(){

    }
    virtual void TearDown(){

    }
public:
        void *nop;
};

//QT-S21-FT-05001 自动化
//QT-S21-FT-05002 自动化

//QT-S21-FT-05003
TEST_F(Secure_StorageOSTest, Encrypt_rebootService) {
    persist_params params;
    int ret;
    memset(&params, 0x00, sizeof(persist_params));
    params.path_flag = false;
    params.encrypt = true;
    params.decrypt = false;
    params.cipher_type = 1;
    params.hash_type = 1;
    params.store_type = 0;
    test_persist_write_read(&params);
    ret = system("pgrep  hb_st_server | xargs -I ""'{}' kill -9 '{}'");
    EXPECT_EQ(ret, 0);
    usleep(5 * 1000000);
}

TEST_F(Secure_StorageOSTest, Decrypt_AfterrebootService) {
    persist_params params;
    memset(&params, 0x00, sizeof(persist_params));
    params.path_flag = false;
    params.encrypt = false;
    params.decrypt = true;
    params.cipher_type = 1;
    params.hash_type = 1;
    params.store_type = 0;
    test_persist_write_read(&params);
}
//QT-S21-FT-05004
TEST_F(Secure_StorageOSTest, RegisterUserkey) {
    persist_params params;
    memset(&params, 0x00, sizeof(persist_params));
    params.path_flag = true;
    params.hash_type = 2;
    params.restart_server = true;
    params.register_key = true;
    test_persist_data(&params);
}

//QT-S21-FT-05006 /05007 Rpmb 数据大小待定
TEST_F(Secure_StorageOSTest, EncryptLargeData){
	persist_params params;
	memset(&params, 0x00, sizeof(persist_params));
    params.path_flag = false;
	params.path_index = pathindex;
	params.cipher_type = ciphertype;
	params.hash_type = hashtype;
	params.data_source = true;
	params.data_len = data_len;
	params.store_type = storetype;
	test_persist_data(&params);
}
//QT-S21-FT-05014
TEST_F(Secure_StorageOSTest, Encrypt_Decrypt_fork) {
    pid_t pid;  
    int i, status;
    persist_params params;
	memset(&params, 0x00, sizeof(persist_params));
	params.store_type = 0;
	params.path_flag = true;
	params.redec_flag = true;
	params.data_source = true;
	params.data_len = data_len;
	params.cipher_type = ciphertype;
	params.hash_type = hashtype;
    for (i = 0; i < loop_time; i++){
        pid = fork();
        if (pid < 0) {
            test_err(TAG, "pid error");
        }
        if (pid == 0){
            test_info(TAG, "child process:%d, pid:%d, parent's pid:%d", i+1, getpid(), getppid());
            test_persist_data(&params);
            exit(0);
        } else {
            waitpid(pid, &status, 0);
        }
    }
}


//QT-S21-FT-05015 主备存储
TEST_F (Secure_StorageOSTest, test_keydesc_import_rpmbmb){
    key_data data;
    memset(&data, 0x00, sizeof(key_data));
    data.index = 0;
    data.loop = 1;
    data.store_mode = 0;
    data.desc = true;
    data.back = true;
    data.keydel = true;
    test_key_management(&data);
}
//QT-S21-FT-05016
TEST_F (Secure_StorageOSTest, test_keydesc_import_rpmbdemkey){
    key_data data;
    memset(&data, 0x00, sizeof(key_data));
    data.index = 0;
    data.loop = 1;
    data.store_mode = 0;
    data.desc = true;
    data.back = true;
    data.demkey = true;
    data.keydel = true;
    test_key_management(&data);
}
//QT-S21-FT-05017
TEST_F (Secure_StorageOSTest, test_keydesc_import_rpmbdebkey){
    key_data data;
    memset(&data, 0x00, sizeof(key_data));
    data.index = 0;
    data.loop = 1;
    data.store_mode = 0;
    data.desc = true;
    data.back = true;
    data.debkey = true;
    test_key_management(&data);
}
//QT-S21-FT-05018
TEST_F (Secure_StorageOSTest, test_keydesc_import_rpmbdembkey){
    key_data data;
    memset(&data, 0x00, sizeof(key_data));
    data.index = 0;
    data.loop = 1;
    data.store_mode = 0;
    data.desc = true;
    data.back = true;
    data.demkey = true;
    data.debkey = true;
    test_key_management(&data);
}
//QT-S21-FT-05019
TEST_F (Secure_StorageOSTest, test_keydesc_import_reemb){
    key_data data;
    memset(&data, 0x00, sizeof(key_data));
    data.index = 0;
    data.loop = 1;
    data.store_mode = 1;
    data.desc = true;
    data.back = true;
    data.keydel = true;
    test_key_management(&data);
}
//QT-S21-FT-05020
TEST_F (Secure_StorageOSTest, test_keydesc_import_reedemkey){
    key_data data;
    memset(&data, 0x00, sizeof(key_data));
    data.index = 0;
    data.loop = 1;
    data.store_mode = 1;
    data.desc = true;
    data.back = true;
    data.demkey = true;
    data.keydel = true;
    test_key_management(&data);
}
//QT-S21-FT-05021
TEST_F (Secure_StorageOSTest, test_keydesc_import_reedebkey){
    key_data data;
    memset(&data, 0x00, sizeof(key_data));
    data.index = 0;
    data.loop = 1;
    data.store_mode = 1;
    data.desc = true;
    data.back = true;
    data.debkey = true;
    test_key_management(&data);
}
//QT-S21-FT-05022
TEST_F (Secure_StorageOSTest, test_keydesc_import_reedembkey){
    key_data data;
    memset(&data, 0x00, sizeof(key_data));
    data.index = 0;
    data.loop = 1;
    data.store_mode = 1;
    data.desc = true;
    data.back = true;
    data.demkey = true;
    data.debkey = true;
    test_key_management(&data);
}
//QT-S21-FT-05023
TEST_F (Secure_StorageOSTest, test_keydesc_import_samekeyinrpmbree){
    key_data data;
    memset(&data, 0x00, sizeof(key_data));
    data.index = 0;
    data.loop = 1;
    data.store_mode = 1;
    data.desc = true;
    data.samestore = true;
    data.keydel = true;
    test_key_management(&data);
}
//QT-S21-FT-05024
TEST_F (Secure_StorageOSTest, test_key_importnomb){
    key_data data;
    memset(&data, 0x00, sizeof(key_data));
    data.store_mode = 1;
    data.desc = false;
    data.path_import = false;
    test_key_management(&data);
}
//QT-S21-FT-05025
TEST_F (Secure_StorageOSTest, test_key_importnomberrdata){
    key_data data;
    memset(&data, 0x00, sizeof(key_data));
    data.store_mode = 1;
    data.desc = false;
    data.path_import = false;
    data.errdata = true;
    test_key_management(&data);
}
//QT-S21-FT-05026
TEST_F (Secure_StorageOSTest, test_key_importmbRPMB){
    key_data data;
    memset(&data, 0x00, sizeof(key_data));
    data.loop = 1;
    data.store_mode = 0;
    data.back = true;
    data.desc = false;
    data.path_import = true;
    data.keydel = true;
    test_key_management(&data);
}
//QT-S21-FT-05027
TEST_F (Secure_StorageOSTest, test_key_importmbdemkeyRPMB){
    key_data data;
    memset(&data, 0x00, sizeof(key_data));
    data.loop = 1;
    data.store_mode = 0;
    data.back = true;
    data.desc = false;
    data.path_import = true;
    data.demkey = true;
    data.keydel = true;
    test_key_management(&data);
}
//QT-S21-FT-05028
TEST_F (Secure_StorageOSTest, test_key_importmbdebkeyRPMB){
    key_data data;
    memset(&data, 0x00, sizeof(key_data));
    data.loop = 1;
    data.store_mode = 0;
    data.back = true;
    data.desc = false;
    data.path_import = true;
    data.debkey = true;
    test_key_management(&data);
}
//QT-S21-FT-05029
TEST_F (Secure_StorageOSTest, test_key_importmbdembkeyRPMB){
    key_data data;
    memset(&data, 0x00, sizeof(key_data));
    data.loop = 1;
    data.store_mode = 0;
    data.back = true;
    data.desc = false;
    data.path_import = true;
    data.demkey = true;
    data.debkey = true;
    test_key_management(&data);
}
//QT-S21-FT-05030
TEST_F (Secure_StorageOSTest, test_key_importmbREE){
    key_data data;
    memset(&data, 0x00, sizeof(key_data));
    data.loop = 1;
    data.store_mode = 1;
    data.back = true;
    data.desc = false;
    data.path_import = true;
    data.keydel = true;
    test_key_management(&data);
}
//QT-S21-FT-05031
TEST_F (Secure_StorageOSTest, test_key_importmbdemkeyREE){
    key_data data;
    memset(&data, 0x00, sizeof(key_data));
    data.loop = 1;
    data.store_mode = 1;
    data.back = true;
    data.desc = false;
    data.demkey = true;
    data.path_import = true;
    data.keydel = true;
    test_key_management(&data);
}
//QT-S21-FT-05032
TEST_F (Secure_StorageOSTest, test_key_importmbdebkeyREE){
    key_data data;
    memset(&data, 0x00, sizeof(key_data));
    data.loop = 1;
    data.store_mode = 1;
    data.back = true;
    data.desc = false;
    data.debkey = true;
    data.path_import = true;
    test_key_management(&data);
}
//QT-S21-FT-05033
TEST_F (Secure_StorageOSTest, test_key_importmbdembkeyREE){
    key_data data;
    memset(&data, 0x00, sizeof(key_data));
    data.loop = 1;
    data.store_mode = 1;
    data.back = true;
    data.desc = false;
    data.demkey = true;
    data.debkey = true;
    data.path_import = true;
    test_key_management(&data);
}
//QT-S21-FT-05034
TEST_F (Secure_StorageOSTest, test_key_import_samekeyinrpmbree){
    key_data data;
    memset(&data, 0x00, sizeof(key_data));
    data.loop = 1;
    data.store_mode = 1;
    data.desc = false;
    data.samestore = true;
    data.keydel = true;
    test_key_management(&data);
}
//QT-S21-FT-05035 随机数
TEST_F (Secure_StorageOSTest, test_file_store_nobretry){
    filedata fdata;
    memset(&fdata, 0x00, sizeof(filedata));
    fdata.back = false;
    fdata.import = false;
    fdata.randomdata = true;
    fdata.hash_type = 1;
    fdata.storeloop = 2;
    fdata.data_len = data_len;
    test_file_store_load(&fdata);
}
//QT-S21-FT-05036
TEST_F (Secure_StorageOSTest, test_file_store_nobencfail){
    filedata fdata;
    memset(&fdata, 0x00, sizeof(filedata));
    fdata.back = false;
    fdata.import = true;
    fdata.hash_type = 2;
    fdata.storeloop = 1;
    fdata.encfail = true;
    test_file_store_load(&fdata);
}
//QT-S21-FT-05037(ok)
TEST_F (Secure_StorageOSTest, test_file_store_nobnoinit){
    filedata fdata;
    memset(&fdata, 0x00, sizeof(filedata));
    fdata.noinit = true;
    fdata.back = false;
    fdata.hash_type = 1;
    fdata.storeloop = 1;
    fdata.import = true;
    test_file_store_load(&fdata);
}
//QT-S21-FT-05038
TEST_F (Secure_StorageOSTest, test_file_store_bretry){
    filedata fdata;
    memset(&fdata, 0x00, sizeof(filedata));
    fdata.back = true;
    fdata.hash_type = 2;
    fdata.import = true;
    fdata.storeloop = loop_time;
    test_file_store_load(&fdata);
}
//QT-S21-FT-05039
TEST_F (Secure_StorageOSTest, test_file_store_backencfail){
    filedata fdata;
    memset(&fdata, 0x00, sizeof(filedata));
    fdata.back = true;
    fdata.import = true;
    fdata.hash_type = 1;
    fdata.storeloop = 1;
    fdata.encfail = true;
    test_file_store_load(&fdata);
}
//QT-S21-FT-05040
TEST_F (Secure_StorageOSTest, test_file_store_backnoinit){
    filedata fdata;
    memset(&fdata, 0x00, sizeof(filedata));
    fdata.noinit = true;
    fdata.hash_type = 2;
    fdata.storeloop = 1;
    fdata.import = true;
    fdata.back = true;
    test_file_store_load(&fdata);
}
//QT-S21-FT-05041
TEST_F (Secure_StorageOSTest, test_file_store_maxdatainree){
    filedata fdata;
    memset(&fdata, 0x00, sizeof(filedata));
    fdata.randomdata = true;
    fdata.import = false;
    fdata.load = true;
    fdata.bigdata = true;
    fdata.store_type = 1;
    fdata.hash_type = 2;
    fdata.storeloop = 1;
    fdata.data_len = data_len;
    test_file_store_load(&fdata);
}
//QT-S21-FT-05042
TEST_F (Secure_StorageOSTest, test_file_load_noback){
    filedata fdata;
    memset(&fdata, 0x00, sizeof(filedata));
    fdata.back = false;
    fdata.import = true;
    fdata.randomdata = true;
    fdata.load = true;
    fdata.hash_type = 1;
    fdata.storeloop = 1;
    fdata.data_len = data_len;
    fdata.loadloop = loop_time;
    fdata.deldata = true;
    test_file_store_load(&fdata);
}
//QT-S21-FT-05043
TEST_F (Secure_StorageOSTest, test_file_load_nobackdecfail){
    filedata fdata;
    memset(&fdata, 0x00, sizeof(filedata));
    fdata.back = false;
    fdata.import = true;
    fdata.load = true;
    fdata.storeloop = 1;
    fdata.loadloop = 1;
    fdata.hash_type = 2;
    fdata.decfail = true;
    test_file_store_load(&fdata);
}
//QT-S21-FT-05044
TEST_F (Secure_StorageOSTest, test_file_load_nobackdedata){
    filedata fdata;
    memset(&fdata, 0x00, sizeof(filedata));
    fdata.back = false;
    fdata.import = true;
    fdata.load = true;
    fdata.storeloop = 1;
    fdata.loadloop = 1;
    fdata.hash_type = 1;
    fdata.delmaindata =true;
    test_file_store_load(&fdata);
}
//QT-S21-FT-05045
TEST_F (Secure_StorageOSTest, test_file_load_nobacknoinit){
    filedata fdata;
    memset(&fdata, 0x00, sizeof(filedata));
    fdata.noinit = true;
    fdata.back = false;
    fdata.import = false;
    fdata.store_type = 1;
    fdata.cipher_type = 1;
    fdata.hash_type = 1;
    fdata.power = true;
    Powerdown_test(&fdata);
}
//QT-S21-FT-05046
TEST_F (Secure_StorageOSTest, test_file_load_back){
    filedata fdata;
    memset(&fdata, 0x00, sizeof(filedata));
    fdata.back = true;
    fdata.import = true;
    fdata.load = true;
    fdata.store_type = 1;
    fdata.storeloop = 1;
    fdata.hash_type = 1;
    fdata.loadloop = loop_time;
    test_file_store_load(&fdata);
}
//QT-S21-FT-05047
TEST_F (Secure_StorageOSTest, test_file_load_backdecfail){
    filedata fdata;
    memset(&fdata, 0x00, sizeof(filedata));
    fdata.back = true;
    fdata.import = true;
    fdata.load = true;
    fdata.store_type = 1;
    fdata.storeloop = 1;
    fdata.loadloop = 1;
    fdata.hash_type = 2;
    fdata.decfail = true;
    test_file_store_load(&fdata);
}

//QT-S21-FT-05048
TEST_F (Secure_StorageOSTest, test_file_load_check){
    filedata fdata;
    memset(&fdata, 0x00, sizeof(filedata));
    fdata.cipher_type = ciphertype;
    fdata.hash_type = hashtype;
    fdata.load = true;
    Rollback_test(&fdata);
}
TEST_F (Secure_StorageOSTest, test_file_load_demaindata){
    filedata fdata;
    memset(&fdata, 0x00, sizeof(filedata));
    fdata.cipher_type = ciphertype;
    fdata.hash_type = hashtype;
    fdata.load = false;
    Rollback_test(&fdata);
}
TEST_F (Secure_StorageOSTest, test_key_rollback){
    filedata fdata;
    memset(&fdata, 0x00, sizeof(filedata));
    fdata.store_type = storetype;
    fdata.cipher_type = ciphertype;
    fdata.hash_type = hashtype;
    KeyRollback_test(&fdata);
}

//QT-S21-FT-05049
TEST_F (Secure_StorageOSTest, test_file_load_debackdata){
    filedata fdata;
    memset(&fdata, 0x00, sizeof(filedata));
    fdata.back = true;
    fdata.import = true;
    fdata.load = true;
    fdata.store_type = 1;
    fdata.storeloop = 1;
    fdata.loadloop = 1;
    fdata.hash_type = 2;
    fdata.delbackdata = true;
    test_file_store_load(&fdata);
}
//QT-S21-FT-05050
TEST_F (Secure_StorageOSTest, test_file_load_dealldata){
    filedata fdata;
    memset(&fdata, 0x00, sizeof(filedata));
    fdata.back = true;
    fdata.import = true;
    fdata.load = true;
    fdata.storeloop = 1;
    fdata.loadloop = 1;
    fdata.hash_type = 1;
    fdata.delmaindata = true;
    fdata.delbackdata = true;
    test_file_store_load(&fdata);
}
//QT-S21-FT-05051
TEST_F (Secure_StorageOSTest, test_file_delete_ree){
    filedata fdata;
    memset(&fdata, 0x00, sizeof(filedata));
    fdata.back = true;
    fdata.import = true;
    fdata.store_type = 1;
    fdata.storeloop = 1;
    fdata.loadloop = 1;
    fdata.hash_type = 2;
    fdata.load = true;
    fdata.deldata = true;
    test_file_store_load(&fdata);
}
//QT-S21-FT-05052
TEST_F (Secure_StorageOSTest, test_file_delete_rpmb){
    filedata fdata;
    memset(&fdata, 0x00, sizeof(filedata));
    fdata.back = true;
    fdata.import = false;
    fdata.store_type = 0;
    fdata.storeloop = 1;
    fdata.loadloop = 1;
    fdata.hash_type = 1;
    fdata.load = true;
    fdata.deldata = true;
    test_file_store_load(&fdata);
}
//QT-S21-FT-05053 file_store(ok)
TEST_F (Secure_StorageOSTest, test_hb_st_store){
    stability_data sta_data;
    filedata fdata;
    memset(&sta_data, 0x00, sizeof(stability_data));
    memset(&fdata, 0x00, sizeof(filedata));
    //store 不同内容
    fdata.back = true;
    fdata.import = true;
    fdata.store_type = 1;
    fdata.storeloop = loop_time;
    fdata.loadloop = loop_time;
    fdata.hash_type = 2;
    fdata.randomdata = true;
    fdata.data_len = data_len;
    fdata.load = true;
    fdata.deldata = true;
    test_file_store_load(&fdata);
    fdata.import = false;
    fdata.hash_type = 1;
    test_file_store_load(&fdata);
    //store 不同key
    sta_data.loop = loop_time;
    sta_data.importkey = true;
    sta_data.store = true;
    sta_data.skeyread = true;
    Stability_test(&sta_data);
    sta_data.importkey = false;
    Stability_test(&sta_data);
}
//QT-S21-FT-05055
TEST_F (Secure_StorageOSTest, store_data_rollback){
    filedata fdata;
    memset(&fdata, 0x00, sizeof(filedata));
    fdata.cipher_type = ciphertype;
    fdata.hash_type = hashtype;
    fdata.store_type = storetype;
    fdata.data_len = data_len;
    Rollback_write_test(&fdata);
}
//QT-S21-FT-05059 file
TEST_F (Secure_StorageOSTest, test_hb_st_load){
    filedata fdata;
    memset(&fdata, 0x00, sizeof(filedata));
    fdata.back = true;
    fdata.import = false;
    fdata.load = true;
    fdata.hash_type = 1;
    fdata.storeloop = 1;
    fdata.loadloop = 1;
    test_file_store_load(&fdata);
}

//QT-S21-FT-05060 file
TEST_F (Secure_StorageOSTest, test_hb_st_load_errback){
    filedata fdata;
    memset(&fdata, 0x00, sizeof(filedata));
    fdata.back = true;
    fdata.delbackdata = true;
    fdata.hash_type = 1;
    fdata.storeloop = 1;
    fdata.loadloop = 1;
    fdata.import = false;
    fdata.load = true;
    test_file_store_load(&fdata);
}
//QT-S21-FT-05062
TEST_F (Secure_StorageOSTest, test_load_errmainback){
    filedata fdata;
    memset(&fdata, 0x00, sizeof(filedata));
    fdata.hash_type = hashtype;
    fdata.cipher_type = ciphertype;
    Exception_test(&fdata);
}
//QT-S21-FT-05063
TEST_F (Secure_StorageOSTest, test_load_errmaindelback){
    filedata fdata;
    memset(&fdata, 0x00, sizeof(filedata));
    fdata.hash_type = hashtype;
    fdata.cipher_type = ciphertype;
    fdata.delbackdata = true;
    Exception_test(&fdata);
}
//QT-S21-FT-05101(ok)
TEST_F (Secure_StorageOSTest, test_storekey_ree){
    filedata fdata;
    memset(&fdata, 0x00, sizeof(filedata));
    fdata.import = true;
    fdata.storekey = true;
    fdata.store_type = storetype;
    Powerdown_test(&fdata);
}
//断电
TEST_F (Secure_StorageOSTest, test_endecdata_ree){
    filedata fdata;
    memset(&fdata, 0x00, sizeof(filedata));
    fdata.import = false;
    fdata.store_type = storetype;
    fdata.cipher_type = 1;
    fdata.hash_type = 2;
    fdata.storekey = false;
    fdata.powerkey = true;
    fdata.store = true;
    fdata.power = true;
    Powerdown_test(&fdata);
}
//QT-S21-FT-05102(ok)
TEST_F (Secure_StorageOSTest, test_storekey_rpmb){
    filedata fdata;
    memset(&fdata, 0x00, sizeof(filedata));
    fdata.import = true;
    fdata.storekey = true;
    Powerdown_test(&fdata);
}
//断电
TEST_F (Secure_StorageOSTest, test_endecdata_rpmb){
    filedata fdata;
    memset(&fdata, 0x00, sizeof(filedata));
    fdata.import = false;
    fdata.store_type = 0;
    fdata.cipher_type = 1;
    fdata.hash_type = 2;
    fdata.storekey = false;
    fdata.powerkey = true;
    fdata.store = true;
    fdata.power = true;
    Powerdown_test(&fdata);
}
//QT-S21-FT-05120
TEST_F (Secure_StorageOSTest, test_file_store_load_nostore_addRpmb){
    filedata fdata;
    memset(&fdata, 0x00, sizeof(filedata));
    fdata.import = false;
    fdata.hash_type = 1;
    fdata.cipher_type = 2;
    fdata.randomdata = true;
    fdata.data_len = data_len;
    fdata.nostore = true;
    test_file_store_load(&fdata);
}

//QT-S21-FT-05121
TEST_F (Secure_StorageOSTest, test_file_store_load_nostore_importRee){
    filedata fdata;
    memset(&fdata, 0x00, sizeof(filedata));
    fdata.import = true;
    fdata.store_type = 1;
    fdata.hash_type = 2;
    fdata.cipher_type = 1;
    fdata.randomdata = true;
    fdata.data_len = data_len;
    fdata.nostore = true;
    test_file_store_load(&fdata);
}

//QT-S21-FT-05103 手动测试(ok)
TEST_F (Secure_StorageOSTest, test_file_store_ree){
    filedata fdata;
    memset(&fdata, 0x00, sizeof(filedata));
    fdata.import = true;
    fdata.store = true;
    fdata.store_type = 1;
    fdata.cipher_type = 1;
    fdata.hash_type = 1;
    fdata.power = false;
    Powerdown_test(&fdata);
}
//断电(ok)
TEST_F (Secure_StorageOSTest, test_file_load_ree){
    filedata fdata;
    memset(&fdata, 0x00, sizeof(filedata));
    fdata.import = false;
    fdata.store = false;
    fdata.store_type = 1;
    fdata.cipher_type = 1;
    fdata.hash_type = 1;
    fdata.power = true;
    Powerdown_test(&fdata);
}
//QT-S21-FT-05104(ok)
TEST_F (Secure_StorageOSTest, test_file_store_rpmb){
    filedata fdata;
    memset(&fdata, 0x00, sizeof(filedata));
    fdata.import = true;
    fdata.store = true;
    fdata.store_type = 0;
    fdata.cipher_type = 1;
    fdata.hash_type = 2;
    fdata.power = false;
    Powerdown_test(&fdata);
}
//断电(ok)
TEST_F (Secure_StorageOSTest, test_file_load_rpmb){
    filedata fdata;
    memset(&fdata, 0x00, sizeof(filedata));
    fdata.import = false;
    fdata.store = false;
    fdata.store_type = 0;
    fdata.cipher_type = 1;
    fdata.hash_type = 2;
    fdata.power = true;
    Powerdown_test(&fdata);
}
//QT-S21-FT-05105(ok)
TEST_F (Secure_StorageOSTest, test_storeback_ree){
    filedata fdata;
    memset(&fdata, 0x00, sizeof(filedata));
    fdata.back = true;
    fdata.import = true;
    fdata.storekey = true;
    Powerdown_test(&fdata);
}
//断电(ok)
TEST_F (Secure_StorageOSTest, test_endecdataback_ree){
    filedata fdata;
    memset(&fdata, 0x00, sizeof(filedata));
    fdata.back = true;
    fdata.import = false;
    fdata.store_type = 1;
    fdata.cipher_type = 1;
    fdata.hash_type = 2;
    fdata.storekey = false;
    fdata.powerkey = true;
    fdata.store = true;
    fdata.power = true;
    Powerdown_test(&fdata);
}
//QT-S21-FT-05106(ok)
TEST_F (Secure_StorageOSTest, test_storeback_rpmb){
    filedata fdata;
    memset(&fdata, 0x00, sizeof(filedata));
    fdata.back = true;
    fdata.import = true;
    fdata.storekey = true;
    Powerdown_test(&fdata);
}
//断电(ok)
TEST_F (Secure_StorageOSTest, test_endecdataback_rpmb){
    filedata fdata;
    memset(&fdata, 0x00, sizeof(filedata));
    fdata.back = true;
    fdata.import = false;
    fdata.store_type = 0;
    fdata.cipher_type = 1;
    fdata.hash_type = 2;
    fdata.storekey = false;
    fdata.powerkey = true;
    fdata.store = true;
    fdata.power = true;
    Powerdown_test(&fdata);
}
//QT-S21-FT-05107(ok)
TEST_F (Secure_StorageOSTest, test_file_storeback_ree){
    filedata fdata;
    memset(&fdata, 0x00, sizeof(filedata));
    fdata.import = true;
    fdata.back = true;
    fdata.store = true;
    fdata.store_type = 1;
    fdata.cipher_type = 1;
    fdata.hash_type = 1;
    fdata.power = false;
    Powerdown_test(&fdata);
}
//断电(ok)
TEST_F (Secure_StorageOSTest, test_file_loadback_ree){
    filedata fdata;
    memset(&fdata, 0x00, sizeof(filedata));
    fdata.import = false;
    fdata.back = true;
    fdata.store = false;
    fdata.store_type = 1;
    fdata.cipher_type = 1;
    fdata.hash_type = 1;
    fdata.power = true;
    Powerdown_test(&fdata);
}
//QT-S21-FT-05108(ok)
TEST_F (Secure_StorageOSTest, test_file_storeback_rpmb){
    filedata fdata;
    memset(&fdata, 0x00, sizeof(filedata));
    fdata.import = true;
    fdata.back = true;
    fdata.store = true;
    fdata.store_type = 0;
    fdata.cipher_type = 1;
    fdata.hash_type = 2;
    fdata.power = false;
    Powerdown_test(&fdata);
}
//断电(ok)
TEST_F (Secure_StorageOSTest, test_file_loadback_rpmb){
    filedata fdata;
    memset(&fdata, 0x00, sizeof(filedata));
    fdata.import = false;
    fdata.back = true;
    fdata.store = false;
    fdata.store_type = 0;
    fdata.cipher_type = 1;
    fdata.hash_type = 2;
    fdata.power = true;
    Powerdown_test(&fdata);
}
//QT-S21-FT-05109
TEST_F(Secure_StorageOSTest, DeletefullRpmbTest){
    persist_params params;
    memset(&params, 0x00, sizeof(persist_params));
    params.register_key = true;
    params.redec_flag = true;
    params.path_index = 0;
    params.cipher_type = 0;
    params.hash_type = 2;
    params.store_type = 0;
    params.del_full = true;
    test_persist_data(&params);
}

//QT-S21-FT-05110
TEST_F(Secure_StorageOSTest, DeletefullReeTest){
	persist_params params;
	memset(&params, 0x00, sizeof(persist_params));
	params.register_key = true;
	params.redec_flag = true;
	params.path_index = 0;
	params.cipher_type = 1;
	params.hash_type = 1;
	params.store_type = 1;
	params.del_full = true;
	test_persist_data(&params);
}

TEST_F(Secure_StorageOSTest, encrypt_decrypt)
{
    int32_t fd;
    int64_t ret;
    char filepath[128];
    hb_persist_meta_data *pdata;
    //注册
    fd = hb_persist_register();
    EXPECT_GT(fd, 0);
    //申请  加解密 内存
    pdata = (hb_persist_meta_data*)malloc(sizeof(hb_persist_meta_data) + sizeof(default_data));
    memset(pdata, 0, sizeof(hb_persist_meta_data) + sizeof(default_data));
    pdata->secstore = storetype;
    pdata->cipher = ciphertype;
    pdata->hash = hashtype;
    pdata->datalen = sizeof(default_data);
    //申请加解密数据内存
    memcpy(pdata->payload, default_data, pdata->datalen);
    memcpy(filepath, map_file_path[pathindex], 128);
    (void)snprintf(pdata->path, FILE_NAME_MAX_LEN, "%s", filepath);
    //加解密
    if (strcmp(desc_name, "encrypt") == 0){
        ret = hb_persist_encrypt_data(fd, pdata);
        if (ret == 0){
            test_info(TAG, "encrypt pass");
        }
        EXPECT_EQ(ret, 0);
    }
    if (strcmp(desc_name, "decrypt") == 0){
        ret = hb_persist_decrypt_data(fd, pdata);
        if (ret == 0){
            test_info(TAG, "decrypt pass");
        }
        EXPECT_EQ(ret, 0);
        ret = memcmp(default_data, pdata->outbuf, pdata->outlen);
        EXPECT_EQ(ret, 0);
        if (ret == 0){
            test_info(TAG, "data check pass");
        }
        if(pdata->secstore){
            test_info(TAG, "delete REE fs data");
            ret = hb_persist_delete_data_full(fd, filepath, pdata);
        }else{
            test_info(TAG, "delete rpmb data");
            ret = hb_persist_delete_data(fd,filepath);
        }
        EXPECT_EQ(ret, 0);
    }
    free(pdata->outbuf);
    free(pdata);
    ret = hb_persist_unregister(fd);
    EXPECT_EQ(ret, HB_PERSIST_OK);
}

TEST_F(Secure_StorageOSTest, test_filestore_keyinforead)
{
    hb_key_meta_data *key_meta_data;
    key_serial_t key_ser;
    hb_mem_common_buf_t tmp_buf, data_buf;
    unsigned char* src_data = NULL;
    unsigned char* loadbuf = NULL;
    int64_t ret;
    EXPECT_EQ(0,hb_st_key_clear_all());
    EXPECT_EQ(hb_st_key_init(mainpath,NULL), 0);
    if (strcmp(desc_name, "aes128") == 0) {
        test_info(TAG, "keytype aes128");
        key_ser = hb_st_key_add("secure-key", "aes128", "new 128 keytype=0xA0000010",
                    strlen("new 128 keytype=0xA0000010"), KEY_SPEC_USER_KEYRING);
    }else if (strcmp(desc_name, "aes192") == 0) {
        test_info(TAG, "keytype aes192");
        key_ser = hb_st_key_add("secure-key", "aes192", "new 192 keytype=0xA0000010",
                    strlen("new 192 keytype=0xA0000010"), KEY_SPEC_USER_KEYRING);
    } else {
        test_info(TAG, "keytype aes256");
        key_ser = hb_st_key_add("secure-key", "aes256", "new 256 keytype=0xA0000010",
                    strlen("new 256 keytype=0xA0000010"), KEY_SPEC_USER_KEYRING);
    }
    test_info(TAG, "key id :%ld", key_ser);
    EXPECT_GT(key_ser, 0);
    //malloc meta buffer
    tmp_buf = malloc_hbmem(sizeof(hb_key_meta_data) + data_len);
    key_meta_data = (hb_key_meta_data*)tmp_buf.virt_addr;
    EXPECT_NE(nullptr, key_meta_data);
    memset(key_meta_data, 0, sizeof(hb_key_meta_data) + data_len);
    //malloc data buffer
    data_buf = malloc_hbmem(data_len);
    src_data = (unsigned char*)data_buf.virt_addr;
    EXPECT_NE(nullptr, src_data);
    memset(src_data, 0, data_len);
    EXPECT_EQ(0, hb_get_hwrng((char *)src_data, data_len));
    key_meta_data->store_mode = storetype;
    key_meta_data->cipher = ciphertype;
    key_meta_data->hash = hashtype;
    if ( hashtype == 1 ) {
        key_meta_data->digest_len =32;
    } else {
        key_meta_data->digest_len =64;
    }
    key_meta_data->keydata_len = data_len;
    key_meta_data->keyid = key_ser;
    memcpy(key_meta_data->payload, src_data, data_len);
    hb_key_meta_data meta_data = {0};
    for (int i = 0; i < loop_time; i++) {
        test_info(TAG, "loop times:%d", i);
        test_info(TAG, "file store");
        //file store
        ret = hb_st_file_store(mainpath, key_meta_data, NULL);
        EXPECT_EQ(ret,0);
        //key info read
        if (storetype == 1) {
            meta_data.store_mode = 1;
        }
        test_info(TAG, "key info read");
        ret = hb_st_key_info_read(mainpath, &meta_data);
        EXPECT_NE(ret,0);
        //file load
        test_info(TAG, "file load");
        ret = hb_st_file_load(mainpath, key_meta_data, &loadbuf);
        EXPECT_EQ(ret,0);
        EXPECT_EQ(memcmp(src_data, ((hb_key_meta_data *)loadbuf)->payload, data_len),0);
        test_info(TAG, "delete data");
        EXPECT_EQ(hb_st_data_delete(mainpath,key_meta_data),0);
    }
    EXPECT_EQ(hb_st_key_invalidate(key_ser),0);
    if (tmp_buf.virt_addr) {
        free_hbmem(tmp_buf);
        tmp_buf.virt_addr = NULL;
    }
    if (data_buf.virt_addr) {
        free_hbmem(data_buf);
        data_buf.virt_addr = NULL;
    }
    if (loadbuf) {
        free(loadbuf);
        loadbuf = NULL;
    }
}
//test TEE_TYPE_CMAC_AES
TEST_F(Secure_StorageOSTest, test_TEE_TYPE_CMAC_AES){
    hb_key_meta_data *key_meta_data;
    key_serial_t key_ser;
    hb_mem_common_buf_t tmp_buf;
    char read_buf[PAY_LOAD_LEN];
    int keydata_len = 0;
    int64_t ret;
    size_t buflen = 0;
    EXPECT_EQ(0,hb_st_key_clear_all());
    if (strcmp(desc_name, "aes128") == 0) {
        buflen = 128;
        test_info(TAG, "keytype aes128");
        key_ser = hb_st_key_add("secure-key", "aes128", "new 128 keytype=0xA0000010",
                    strlen("new 128 keytype=0xA0000010"), KEY_SPEC_USER_KEYRING);
    }else if (strcmp(desc_name, "aes192") == 0) {
        buflen = 192;
        test_info(TAG, "keytype aes192");
        key_ser = hb_st_key_add("secure-key", "aes192", "new 192 keytype=0xA0000010",
                    strlen("new 192 keytype=0xA0000010"), KEY_SPEC_USER_KEYRING);
    } else {
        buflen = 256;
        test_info(TAG, "keytype aes256");
        key_ser = hb_st_key_add("secure-key", "aes256", "new 256 keytype=0xA0000010",
                    strlen("new 256 keytype=0xA0000010"), KEY_SPEC_USER_KEYRING);
    }
    test_info(TAG, "key id :%ld", key_ser);
    EXPECT_GT(key_ser, 0);
    /* 导出密钥 */
    ret = hb_st_skey_read(key_ser, read_buf, buflen);
    EXPECT_GT(ret, 0);
    /* 注销密钥 */
    test_info(TAG,"key invalidate");
    EXPECT_EQ(hb_st_key_invalidate(key_ser), 0);
    keydata_len = ret;
    test_info(TAG, "keydata_len:%d", keydata_len);
    EXPECT_EQ(hb_st_key_init(mainpath,NULL), 0);
    tmp_buf = malloc_hbmem(sizeof(hb_key_meta_data) + keydata_len);
    key_meta_data = (hb_key_meta_data*)tmp_buf.virt_addr;
    /*存储导出的密钥*/
    test_info(TAG, "key size :%ld", buflen);
    memset(key_meta_data, 0, sizeof(hb_key_meta_data) + keydata_len);
    key_meta_data->version = 0xbadbeef;
    key_meta_data->key_src = 0;
    key_meta_data->export_type = 0;
    key_meta_data->key_st_type = 0b00001; /*设备kek加密，bit0 = 1*/
    key_meta_data->key_type = TEE_TYPE_CMAC_AES;
    key_meta_data->keysize = buflen;
    key_meta_data->keydata_len = keydata_len;
    key_meta_data->digest_len = 0;
    key_meta_data->store_mode = storetype;
    memcpy(key_meta_data->payload, read_buf, keydata_len);
    /*key store*/
    ret = hb_st_key_store(mainpath, key_meta_data);
    EXPECT_EQ(ret, 0);
    /*key info read*/
    test_info(TAG,"key inforead");
    hb_key_meta_data meta_data = {0};
    if (storetype){
        meta_data.store_mode = 1;
    }
    ret = hb_st_key_info_read(mainpath, &meta_data);
    EXPECT_EQ(ret, 0);
    EXPECT_EQ(memcmp(&meta_data, key_meta_data, sizeof(hb_key_meta_data)), 0);
    /*key des import*/
    key_ser = hb_st_keydesc_import(mainpath, key_meta_data, "test_TEE_TYPE_CMAC_AES");
    EXPECT_GT(key_ser, 0);
    test_info(TAG, "key import id :%ld", key_ser);
    EXPECT_EQ(0,hb_st_key_clear_all());
    if (tmp_buf.virt_addr) {
        free_hbmem(tmp_buf);
        tmp_buf.virt_addr = NULL;
    }
}