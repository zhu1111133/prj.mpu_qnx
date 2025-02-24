#include "gtest/gtest.h"
#include "sec_st_function.h"
#include <stdlib.h>

#ifdef TAG
#undef TAG
#endif

#define TAG "TESTSTAbility"

using namespace ::testing;
class Secure_StorageStabilityTest:public testing::Test {
protected:
    static void SetUpTestCase(){
    	std::cout << "SetUp Secure_Storage Stability Test case" << std::endl;
	}
	static void TearDownTestCase(){
		std::cout << "TearDown Secure_Storage Stability Test case" << std::endl;
	}
	virtual void SetUp(){

	}
	virtual void TearDown(){

	}
public:
        void *nop;
};

//QT-S21-FT-05064
TEST_F (Secure_StorageStabilityTest, test_persist_encrypt_decrypt_retry){
    persist_params params;
    for(int k = 0; k < loop_time; k++){
        test_info(TAG,"loop time:%d",k);
        for(int i = 0 ;i <= 8; i++){
            for(int j = 1; j <= 2; j++){
                memset(&params, 0x00, sizeof(persist_params));
                params.path_flag = true;
                params.cipher_type = i;
                params.hash_type =j;
                params.data_source = true;
                params.data_len = data_len;
                params.store_type = storetype;
                test_persist_data(&params);
            }
        }
    }
}
//QT-S21-FT-05065
TEST_F (Secure_StorageStabilityTest, test_persist_encrypt_decrypt_delete_retry){
    persist_params params;
    for(int k = 0; k < loop_time; k++){
        test_info(TAG,"loop time:%d",k);
        for(int i = 0 ;i <= 8; i++){
            for(int j = 1; j <= 2; j++){
                memset(&params, 0x00, sizeof(persist_params));
                params.path_flag = false;
                params.path_index = i;
                params.cipher_type = i;
                params.hash_type =j;
                params.data_source = true;
                params.data_len = data_len;
                params.store_type = storetype;
                if(storetype == 1){
                    params.del_full = true;
                }else{
                    params.del_full = false;
                }
                test_persist_data(&params);
            }
        }
    }
}
//QT-S21-FT-05066
TEST_F (Secure_StorageStabilityTest, test_persist_encrypt_decrypt_delete_decrypt_retry){
    persist_params params;
    for(int k = 0; k < loop_time; k++){
        test_info(TAG,"loop time:%d",k);
        for(int i = 0 ;i <= 8; i++){
            for(int j = 1; j <= 2; j++){
                memset(&params, 0x00, sizeof(persist_params));
                params.path_flag = false;
                params.path_index = i;
                params.cipher_type = i;
                params.hash_type =j;
                params.data_source = true;
                params.data_len = data_len;
                params.store_type = storetype;
                if(storetype == 1){
                    params.del_full = true;
                }else{
                    params.del_full = false;
                }
                params.redec_after_delete =true;
                test_persist_data(&params);
            }
        }
    }
}
//QT-S21-FT-05069
TEST_F (Secure_StorageStabilityTest, test_persist_encrypt_decrypt_fork){
    persist_params params;
    for(int i = 0; i < loop_time; i++){
        test_info(TAG,"loop time:%d",i);
        memset(&params, 0x00, sizeof(persist_params));
        params.path_flag = true;
        params.cipher_type = ciphertype;
        params.hash_type =hashtype;
        params.data_source = true;
        params.data_len = data_len;
        params.store_type = storetype;
        test_persist_data(&params); 
    }
}

//QT-S21-FT-05071
TEST_F (Secure_StorageStabilityTest, test_persist_encrypt_decrypt_delete_fork){
    persist_params params;
    for(int i = 0; i < loop_time; i++){
        test_info(TAG,"loop time:%d",i);
        memset(&params, 0x00, sizeof(persist_params));
        params.path_flag = false;
        params.path_index = pathindex;
        params.cipher_type = ciphertype;
        params.hash_type =hashtype;
        params.store_type = storetype;
        params.data_source = true;
        params.data_len = data_len;
        if(storetype == 1){
            params.del_full = true;
        }else{
            params.del_full = false;
        }
        test_persist_data(&params);    
    }
}
//QT-S21-FT-05072(ok)
//QT-S21-FT-05073(ok)
TEST_F (Secure_StorageStabilityTest, add_skeyread_invalidate_retry){
    stability_data sta_data;
    memset(&sta_data, 0x00, sizeof(stability_data));
    sta_data.index = pathindex;
    sta_data.importkey = false;
    sta_data.skeyread = true;
    sta_data.filetest = true;
    sta_data.hashtype = 1;
    sta_data.loop = loop_time;
    Stability_test(&sta_data);
}
//QT-S21-FT-05074(ok)
TEST_F (Secure_StorageStabilityTest, add_skeyread_store_invalidate_deldata_retry){
    stability_data sta_data;
    memset(&sta_data, 0x00, sizeof(stability_data));
    sta_data.index = pathindex;
    sta_data.importkey = false;
    sta_data.skeyread = true;
    sta_data.store = true;
    sta_data.deldata = true;
    sta_data.loop = loop_time;
    Stability_test(&sta_data);
}
//QT-S21-FT-05075(ok)
TEST_F (Secure_StorageStabilityTest, add_pubkey_invalidate_retry){
    stability_data sta_data;
    memset(&sta_data, 0x00, sizeof(stability_data));
    sta_data.index = pathindex;
    sta_data.importkey = false;
    sta_data.pubkey = true;
    sta_data.loop = loop_time;
    Stability_test(&sta_data);
}
//QT-S21-FT-05076(ok)
TEST_F (Secure_StorageStabilityTest, add_pubkey_store_invalidate_del_retry){
    stability_data sta_data;
    memset(&sta_data, 0x00, sizeof(stability_data));
    sta_data.index = pathindex;
    sta_data.importkey = false;
    sta_data.skeyread = true;
    sta_data.pubkey = true;
    sta_data.restore = true;
    sta_data.deldata = true;
    sta_data.loop = loop_time;
    Stability_test(&sta_data);
}
//QT-S21-FT-05077
TEST_F (Secure_StorageStabilityTest, add_invalidate_retry){
    stability_data sta_data;
    memset(&sta_data, 0x00, sizeof(stability_data));
    sta_data.index = pathindex;
    sta_data.importkey = false;
    sta_data.loop = loop_time;
    Stability_test(&sta_data);
}
//QT-S21-FT-05078
TEST_F (Secure_StorageStabilityTest, store_delete_retry){
    stability_data sta_data;
    memset(&sta_data, 0x00, sizeof(stability_data));
    sta_data.index = pathindex;
    sta_data.importkey = true;
    sta_data.desc = true;
    sta_data.store = true;
    sta_data.deldata = true;
    sta_data.loop = loop_time;
    Stability_test(&sta_data);
}
//QT-S21-FT-05079
TEST_F (Secure_StorageStabilityTest, add_spec_store_invalidate_del_retry){
    stability_data sta_data;
    memset(&sta_data, 0x00, sizeof(stability_data));
    sta_data.index = pathindex;
    sta_data.importkey = false;
    sta_data.skeyread = true;
    sta_data.spec_read = true;
    sta_data.store = true;
    sta_data.deldata = true;
    sta_data.loop = loop_time;
    Stability_test(&sta_data);
}
//QT-S21-FT-05080
TEST_F (Secure_StorageStabilityTest, add_spec_invalidate_retry){
    stability_data sta_data;
    memset(&sta_data, 0x00, sizeof(stability_data));
    sta_data.index = pathindex;
    sta_data.importkey = false;
    sta_data.spec_read = true;
    sta_data.loop = loop_time;
    Stability_test(&sta_data);
}
//QT-S21-FT-05081
TEST_F (Secure_StorageStabilityTest, add_skeyread_update_skeyread_retry){
    stability_data sta_data;
    memset(&sta_data, 0x00, sizeof(stability_data));
    sta_data.index = pathindex;
    sta_data.hashtype = 2;
    sta_data.importkey = false;
    sta_data.skeyread = true;
    sta_data.update = true;
    sta_data.rekeyread = true;
    sta_data.filetest = true;
    sta_data.loop = loop_time;
    Stability_test(&sta_data);
}
//QT-S21-FT-05082
TEST_F (Secure_StorageStabilityTest, add_skeyread_update_skeyread_store_del_retry){
    stability_data sta_data;
    memset(&sta_data, 0x00, sizeof(stability_data));
    sta_data.index = pathindex;
    sta_data.hashtype = 1;
    sta_data.importkey = false;
    sta_data.skeyread = true;
    sta_data.update = true;
    sta_data.rekeyread = true;
    sta_data.store = true;
    sta_data.deldata = true;
    sta_data.loop = loop_time;
    Stability_test(&sta_data);
}

//QT-S21-FT-05083
TEST_F (Secure_StorageStabilityTest, add_skeyread_update_skeyread_store_search_ed_inforead_del_retry){
    stability_data sta_data;
    memset(&sta_data, 0x00, sizeof(stability_data));
    sta_data.index = pathindex;
    sta_data.hashtype = 1;
    sta_data.importkey = false;
    sta_data.skeyread = true;
    sta_data.update = true;
    sta_data.rekeyread = true;
    sta_data.store = true;
    sta_data.search = true;
    sta_data.filetest = true;
    sta_data.reinforead = true;
    sta_data.deldata = true;
    sta_data.loop = loop_time;
    Stability_test(&sta_data);
}
//QT-S21-FT-05084
TEST_F (Secure_StorageStabilityTest, add_skeyread_update_skeyread_store_search_inforead_del_retry){
    stability_data sta_data;
    memset(&sta_data, 0x00, sizeof(stability_data));
    sta_data.index = pathindex;
    sta_data.hashtype = 2;
    sta_data.importkey = false;
    sta_data.skeyread = true;
    sta_data.update = true;
    sta_data.rekeyread = true;
    sta_data.store = true;
    sta_data.search = true;
    sta_data.reinforead = true;
    sta_data.deldata = true;
    sta_data.loop = loop_time;
    Stability_test(&sta_data);
}

//QT-S21-FT-05086
TEST_F (Secure_StorageStabilityTest, import_skey_invalidate_retry){
    stability_data sta_data;
    memset(&sta_data, 0x00, sizeof(stability_data));
    sta_data.index = pathindex;
    sta_data.importkey = true;
    sta_data.skeyread = true;
    sta_data.filetest = true;
    sta_data.hashtype = 1;
    sta_data.ciphertype = 2;
    sta_data.loop = loop_time;
    Stability_test(&sta_data);
}
//QT-S21-FT-05087
TEST_F (Secure_StorageStabilityTest, importdes_skey_invalidate_retry){
    stability_data sta_data;
    memset(&sta_data, 0x00, sizeof(stability_data));
    sta_data.index = pathindex;
    sta_data.importkey = true;
    sta_data.desc = true;
    sta_data.skeyread = true;
    sta_data.filetest = true;
    sta_data.hashtype = 1;
    sta_data.loop = loop_time;
    Stability_test(&sta_data);
}
//QT-S21-FT-05088
TEST_F (Secure_StorageStabilityTest, import_invalidate_retry){
    stability_data sta_data;
    memset(&sta_data, 0x00, sizeof(stability_data));
    sta_data.index = pathindex;
    sta_data.importkey = true;
    sta_data.filetest = true;
    sta_data.hashtype = hashtype;
    sta_data.ciphertype = ciphertype;
    sta_data.loop = loop_time;
    Stability_test(&sta_data);
}
//QT-S21-FT-05089
TEST_F (Secure_StorageStabilityTest, add_skeyread_update_store_search_del_fork){
    stability_data sta_data;
    memset(&sta_data, 0x00, sizeof(stability_data));
    sta_data.index = pathindex;
    sta_data.hashtype = 2;
    sta_data.importkey = false;
    sta_data.skeyread = true;
    sta_data.update = true;
    sta_data.store = true;
    sta_data.search = true;
    sta_data.deldata = true;
    sta_data.loop = loop_time;
    Stability_test(&sta_data);
}
//QT-S21-FT-05094
TEST_F (Secure_StorageStabilityTest, importdes_invalidate_retry){
    stability_data sta_data;
    memset(&sta_data, 0x00, sizeof(stability_data));
    sta_data.index = pathindex;
    sta_data.importkey = true;
    sta_data.desc = true;
    sta_data.descname = true;
    sta_data.filetest = true;
    sta_data.hashtype = hashtype;
    sta_data.ciphertype = ciphertype;
    sta_data.loop = loop_time;
    Stability_test(&sta_data);
}
//QT-S21-FT-05095
TEST_F (Secure_StorageStabilityTest, test_store_load_delree_retry){
    stability_data sta_data;
    memset(&sta_data, 0x00, sizeof(stability_data));
    sta_data.index = pathindex;
    sta_data.importkey = false;
    sta_data.filetest = true;
    sta_data.ciphertype = ciphertype;
    sta_data.hashtype = hashtype;
    sta_data.storetype = 1;
    sta_data.loop = loop_time;
    Stability_test(&sta_data);
}
//QT-S21-FT-05096
TEST_F (Secure_StorageStabilityTest, test_store_load_delrpmb_retry){
    stability_data sta_data;
    memset(&sta_data, 0x00, sizeof(stability_data));
    sta_data.index = pathindex;
    sta_data.importkey = true;
    sta_data.filetest = true;
    sta_data.ciphertype = ciphertype;
    sta_data.hashtype = hashtype;
    sta_data.storetype = 0;
    sta_data.multi = true;
    sta_data.loop = loop_time;
    Stability_test(&sta_data);
}
//QT-S21-FT-05097(ok)
//QT-S21-FT-05098(ok)
//QT-S21-FT-05099(ok)
//QT-S21-FT-050100(ok)

//QT-S21-FT-05112
TEST_F (Secure_StorageStabilityTest, test_clear_all_retry){
    for(int i = 0; i < loop_time; i++){
        EXPECT_EQ(hb_st_key_clear_all(),0);
    } 
}
//QT-S21-FT-05114
TEST_F (Secure_StorageStabilityTest, test_key_show){
    for(int i = 0; i < loop_time; i++){
        show_key(100,false);
    } 
}

//QT-S21-FT-58995(ok)
TEST_F (Secure_StorageStabilityTest, test_persist_with_key_encrypt_decrypt_delete_fork){
    persist_params params;
    for(int i = 0; i < loop_time; i++){
        test_info(TAG,"loop time:%d",i);
        memset(&params, 0x00, sizeof(persist_params));
        params.path_flag = false;
        params.path_index = pathindex;
        params.cipher_type = ciphertype;
        params.hash_type = hashtype;
        params.store_type = storetype;
        params.register_key = true;
        if(storetype == 1){
            params.del_full = true;
        }else{
            params.del_full = false;
        }
        params.data_source = true;
        params.data_len = data_len;
        test_persist_data(&params); 
    }
}
//QT-S21-FT-58993
TEST_F (Secure_StorageStabilityTest, import_skeyread_store_inforead_delete){
    stability_data sta_data;
    memset(&sta_data, 0x00, sizeof(stability_data));
    sta_data.index = pathindex;
    sta_data.importkey = true;
    sta_data.skeyread = true;
    sta_data.store = true;
    sta_data.inforead = true;
    sta_data.deldata = true;
    sta_data.loop = loop_time;
    Stability_test(&sta_data);
}

//QT-S21-FT-58992
TEST_F (Secure_StorageStabilityTest, store_inforead_import_delete_file_store_load_delete){
    key_serial_t key_id;
    hb_mem_common_buf_t tmp_buf,data_buf;
    tmp_buf.virt_addr = NULL;
    data_buf.virt_addr = NULL;
    hb_key_meta_data *meta_data;
    hb_key_meta_data *key_meta_data;
    unsigned char *loadbuf = NULL;
    int64_t ret;
    size_t buflen = key_info_map[pathindex].keysize;
    int use_sign = 0;
    size_t serpublen = 0;
    size_t serpubsiglen = 0;
    char ser_pubkey_pub_data[buflen] = {0};
    char ser_pubkey_pub_sig[buflen] = {0};
    EXPECT_EQ(hb_st_key_init(desc_name,NULL),0);
    if(strlen(key_info_map[pathindex].rawsig) == 0){
        use_sign = 0;
    }else{
        use_sign = 1;
    }
    serpublen = read_file_data(key_info_map[pathindex].rawkey, ser_pubkey_pub_data, buflen);
    EXPECT_GT(serpublen, (size_t)0);
    if(use_sign == 1){
        serpubsiglen = read_file_data(key_info_map[pathindex].rawsig, ser_pubkey_pub_sig, buflen);
        EXPECT_GT(serpubsiglen, (size_t)0);
    }
    test_info(TAG,"publen:%ld,path:%s",serpublen,key_info_map[pathindex].rawkey);
    test_info(TAG,"keytype %u,keysize:%d",key_info_map[pathindex].keytype,key_info_map[pathindex].keysize);
    tmp_buf = malloc_hbmem(sizeof(hb_key_meta_data) + serpublen + serpubsiglen);
    key_meta_data = (hb_key_meta_data*)tmp_buf.virt_addr;
    EXPECT_NE(nullptr, key_meta_data);
    memset(key_meta_data, 0, sizeof(hb_key_meta_data) + serpublen + serpubsiglen);
    key_meta_data->store_mode = storetype;
    key_meta_data->version	   = 0xbadbeef;
    key_meta_data->key_src	   = 0;
    key_meta_data->export_type = 0;
    key_meta_data->key_st_type = key_st_type;
    key_meta_data->key_type = key_info_map[pathindex].keytype;
    key_meta_data->keysize  = key_info_map[pathindex].keysize;
	key_meta_data->keydata_len = serpublen;
    memcpy(key_meta_data->payload, ser_pubkey_pub_data, serpublen);
    if(use_sign == 1){
	    key_meta_data->digest_len  = serpubsiglen;
	    memcpy(key_meta_data->payload + serpublen, ser_pubkey_pub_sig, serpubsiglen);
    }
    for(int i = 0; i<loop_time ;i++){
        test_info(TAG,"loop time:%d", i);
        //store
        test_info(TAG,"key store");
        ret = hb_st_key_store(desc_name, key_meta_data);
        EXPECT_EQ(ret, 0);
        //info read
        test_info(TAG,"key info read");
        hb_key_meta_data kmeta_data = {0};
        if(storetype){
            kmeta_data.store_mode = 1;
        }
        ret = hb_st_key_info_read(desc_name, &kmeta_data);
        EXPECT_EQ(memcmp(&kmeta_data, key_meta_data, sizeof(hb_key_meta_data)), 0);
        EXPECT_EQ(ret, 0);
        //import
        test_info(TAG,"key import");
        //如果存储在ree，data不能为空
        if(storetype){
            key_id = hb_st_key_import(desc_name, key_meta_data);
        }else{
            key_id = hb_st_key_import(desc_name, NULL);
        }
        test_info(TAG,"keyid:%ld",key_id);
        EXPECT_GT(key_id, 0);
        //key delete
        test_info(TAG,"key delete");
        ret = hb_st_key_delete(desc_name, key_meta_data);
        EXPECT_EQ(ret, 0);
        //file store
        data_buf = malloc_hbmem(sizeof(hb_key_meta_data) + serpublen);
        meta_data = (hb_key_meta_data*)data_buf.virt_addr;
        memset(meta_data, 0, sizeof(hb_key_meta_data) + serpublen);
        EXPECT_NE(nullptr, meta_data);

        meta_data->keyid = key_id;
        meta_data->cipher = ciphertype;
        meta_data->hash = hashtype;
        meta_data->store_mode = storetype;
        meta_data->keydata_len = serpublen;
        if(hashtype == 1){
            meta_data->digest_len =32;
        }else{
            meta_data->digest_len =64;
        }
        memcpy(meta_data->payload, ser_pubkey_pub_data, serpublen);
        test_info(TAG,"file store");
        ret = hb_st_file_store(desc_name, meta_data, NULL);
        EXPECT_EQ(ret, 0);
        test_info(TAG,"file load");
        ret = hb_st_file_load(desc_name, meta_data, &loadbuf);
        EXPECT_EQ(ret, 0);
        EXPECT_EQ((memcmp(ser_pubkey_pub_data,((hb_key_meta_data *)loadbuf)->payload,serpublen)), 0);
        EXPECT_EQ(hb_st_data_delete(desc_name, meta_data),0);
        test_info(TAG,"invalidate key");
        EXPECT_EQ(hb_st_key_invalidate(key_id),0);
        if (data_buf.virt_addr){
            free_hbmem(data_buf);
            data_buf.virt_addr = NULL;
        }
    }
    EXPECT_EQ(hb_st_key_deinit(), 0);
    if (tmp_buf.virt_addr){
        free_hbmem(tmp_buf);
        tmp_buf.virt_addr = NULL;
    }
}

//./sec_st_stablity_test --gtest_filter=Secure_StorageStabilityTest.test_hb_st_key_import_0b00010 -d 1
TEST_F(Secure_StorageStabilityTest, test_hb_st_key_import_0b00010) {
    for (int i = 0; i <= loop_time; i++) {
        thread_store_read_import_00010(); 
    }
}
//./sec_st_stablity_test --gtest_filter=Secure_StorageStabilityTest.test_hb_st_key_import_0b10000 -d 1
TEST_F(Secure_StorageStabilityTest, test_hb_st_key_import_0b10000) {
    for (int i = 0; i <= loop_time; i++) {
        thread_store_read_import_10000();
        EXPECT_EQ(0,hb_st_key_clear_all());
    }
}
//./sec_st_stablity_test --gtest_filter=Secure_StorageStabilityTest.test_hb_st_key_import_0b01010  -j 10
TEST_F(Secure_StorageStabilityTest, test_hb_st_key_import_0b01010) {
    for (int i = 0; i <= loop_time; i++) {
        thread_store_read_import_10000();
        thread_store_read_import_01010();
        EXPECT_EQ(0,hb_st_key_clear_all());
    }
}
//./sec_st_stablity_test --gtest_filter=Secure_StorageStabilityTest.test_hb_st_key_import_0b00100 -a 24 -j 2
//35 36 37 38 0 11 12 13 14
TEST_F(Secure_StorageStabilityTest, test_hb_st_key_import_0b00100) {
    //导入客户kek加密前需要先导入客户kek
    thread_store_read_import_kek();
    thread_store_read_import_00100((hb_st_key_type_test)pathindex);
    EXPECT_EQ(0,hb_st_key_clear_all());
}
//./sec_st_stablity_test --gtest_filter=Secure_StorageStabilityTest.test_hb_st_key_import_0b0 -a 0
// 11 12 13 14 24 35 36 37 38 48 49 50 51
TEST_F(Secure_StorageStabilityTest, test_hb_st_key_import_0b0) {
    thread_store_read_import_00000((hb_st_key_type_test)pathindex);
}
//./sec_st_stablity_test --gtest_filter=Secure_StorageStabilityTest.test_hb_st_key_import_0b00001 -i "key1"
TEST_F(Secure_StorageStabilityTest, test_hb_st_key_import_0b00001) {
    for (int i = HB_ST_AES128_TEST; i <= HB_ST_X448_TEST; i++) {
        test_info(TAG,"i = %d", i);
        thread_store_read_import_00001((hb_st_key_type_test)i);
    }
}
//new
//./sec_st_stablity_test --gtest_filter=Secure_StorageStabilityTest.test_Symmetric_Key -b 0 -d 1 -e "/storage/secure/test" -h "key1" -j 1
TEST_F(Secure_StorageStabilityTest, test_Symmetric_Key) {
    stability_data sta_data;
    memset(&sta_data, 0x00, sizeof(stability_data));
    sta_data.skeyread = true;
    sta_data.store = true;
    sta_data.inforead = true;
    sta_data.spec_read = true;
    sta_data.importkey = true;
    sta_data.update = true;
    sta_data.search = true;
    sta_data.deldata = true;
    for (int i = 0; i < loop_time; i++){
        test_info(TAG, "looptimes:%d",i);
        for (sta_data.index = HB_ST_AES128_TEST; sta_data.index <= HB_ST_SHA3_512_TEST; sta_data.index++) {
            test_info(TAG, "index:%d",sta_data.index);
            test_managekey(&sta_data);
        }
    }
}
//./sec_st_stablity_test --gtest_filter=Secure_StorageStabilityTest.test_Key_Pair -b 1 -d 1 -e "/storage/secure/test" -h "key1" -i "key2" -j 1
TEST_F(Secure_StorageStabilityTest, test_Key_Pair) {
    stability_data sta_data;
    memset(&sta_data, 0x00, sizeof(stability_data));
    sta_data.skeyread = true;
    sta_data.store = true;
    sta_data.inforead = true;
    sta_data.pubkey = true;
    sta_data.importkey = true;
    sta_data.update = true;
    sta_data.search = true;
    sta_data.deldata = true;
    for (int i = 0; i < loop_time; i++){
        test_info(TAG, "looptimes:%d",i);
        for (sta_data.index = HB_ST_RSA2048_TEST; sta_data.index <= HB_ST_X448_TEST; sta_data.index++) {
            test_info(TAG, "index:%d",sta_data.index);
            test_managekey(&sta_data);
        }
    }
}

TEST_F(Secure_StorageStabilityTest, test_Public_Key) {
    stability_data sta_data;
    memset(&sta_data, 0x00, sizeof(stability_data));
    sta_data.skeyread = true;
    sta_data.store = true;
    sta_data.inforead = true;
    sta_data.pubkey = true;
    //sta_data.spec_read = true;
    sta_data.importkey = true;
    sta_data.update = true;
    sta_data.search = true;
    sta_data.deldata = true;
    for (int i = 0; i < loop_time; i++){
        for (sta_data.index = HB_ST_RAS4096PUB_TEST; sta_data.index <= HB_ST_X448PUB_TEST; sta_data.index++) {
            test_managekey(&sta_data);
        }
    }
}
