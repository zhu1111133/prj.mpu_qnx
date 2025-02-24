#include <gtest/gtest.h>
#include "sec_st_function.h"


#ifdef TAG
#undef TAG
#endif

#define TAG "sec_st_stability"
/*
 * @brief stability test
 * @param [in] stadata

 */
void Stability_test(void* arg){
  stability_data  *stadata = (stability_data*)arg;
  key_serial_t key_id, key_ser;
  int64_t ret = 0;
  int i,use_sign = 0;
  hb_mem_common_buf_t tmp_buf,data_buf,meta_buf,key_buf;
  hb_mem_common_buf_t spec_buf, pub_buf, updata_buf, buf;
  tmp_buf.virt_addr =NULL; data_buf.virt_addr=NULL;
  meta_buf.virt_addr=NULL; key_buf.virt_addr=NULL;
  spec_buf.virt_addr=NULL; pub_buf.virt_addr=NULL;
  updata_buf.virt_addr=NULL; buf.virt_addr=NULL;
  hb_key_meta_data *meta_data, *key_meta_data, *k_data;
  size_t buflen = key_info_map[stadata->index].keysize;
  char ser_pubkey_pub_data[buflen] = {0};
  char ser_pubkey_pub_sig[buflen] = {0};
  size_t serpublen = 0,serpubsiglen = 0,keylen = 0;
  int pload_len = strlen(key_info_map[stadata->index].newkey);
  unsigned char* buffer = NULL, *loadbuf = NULL;
  unsigned char* sbuf = NULL, *pbuf = NULL;
  char* update_pload = NULL;
  unsigned char* Buf = NULL;
  EXPECT_EQ(hb_st_key_init(desc_name,NULL),0);
  //是否使用import导入key
  if(stadata->importkey){
    //判断是否使用sign文件
    if(strlen(key_info_map[stadata->index].rawsig) == 0){
        use_sign = 0;
    }else{
        use_sign = 1;
    }
    serpublen = read_file_data(key_info_map[stadata->index].rawkey, ser_pubkey_pub_data, buflen);
    EXPECT_GT(serpublen, (size_t)0);
    if(use_sign == 1){
        serpubsiglen = read_file_data(key_info_map[stadata->index].rawsig, ser_pubkey_pub_sig, buflen);
        EXPECT_GT(serpubsiglen, (size_t)0);
    }
    //内存分配和初始化
    tmp_buf = malloc_hbmem(sizeof(hb_key_meta_data) + serpublen + serpubsiglen);
    key_meta_data = (hb_key_meta_data*)tmp_buf.virt_addr;
    EXPECT_NE(nullptr, key_meta_data);
    memset(key_meta_data, 0, sizeof(hb_key_meta_data) + serpublen + serpubsiglen);

    key_meta_data->version	   = 0xbadbeef;
    key_meta_data->key_src	   = 0;
    key_meta_data->export_type = 0;
    key_meta_data->key_st_type = 0b0;
    key_meta_data->key_type = key_info_map[stadata->index].keytype;
    key_meta_data->keysize  = key_info_map[stadata->index].keysize;
	  key_meta_data->keydata_len = serpublen;
    memcpy(key_meta_data->payload, ser_pubkey_pub_data, serpublen);
    if(use_sign == 1){
	    key_meta_data->digest_len  = serpubsiglen;
	    memcpy(key_meta_data->payload + serpublen, ser_pubkey_pub_sig, serpubsiglen);
    }
  }
  //申请 skey read的 内存
  data_buf = malloc_hbmem(sizeof(hb_key_meta_data) + buflen);
  buffer = (unsigned char*)data_buf.virt_addr;
  EXPECT_NE(nullptr, buffer);
  //申请 spec read的 内存
  spec_buf = malloc_hbmem(sizeof(hb_key_meta_data) + 256);
  sbuf = (unsigned char*)spec_buf.virt_addr;
  EXPECT_NE(nullptr, sbuf);
  //申请 pubkey read 的内存
  pub_buf = malloc_hbmem(sizeof(hb_key_meta_data) + buflen);
  pbuf = (unsigned char*)pub_buf.virt_addr;
  EXPECT_NE(nullptr, pbuf);

  test_info(TAG,"publen:%ld, path:%s, keysize:%d", serpublen, key_info_map[stadata->index].rawkey, 
                                  key_info_map[stadata->index].keysize);
  //流程循环
  for(i = 0; i < stadata->loop; i++){
    test_info(TAG, "loop times:%d",i);
    //是否使用import导入key
    if(stadata->importkey){
      //是否使用desimport
      if(stadata->desc){
        test_info(TAG,"keydesc import name:%s",keydesc1);
        key_id = hb_st_keydesc_import(NULL, key_meta_data, keydesc1);
      }else{
        test_info(TAG,"key import");
        key_id = hb_st_key_import(NULL, key_meta_data);
      }
    }else{
        test_info(TAG,"add key");
        key_id = hb_st_key_add("secure-key", keydesc1, key_info_map[stadata->index].newkey, 
                                    pload_len, KEY_SPEC_USER_KEYRING);
    }
    test_info(TAG,"keyid:%ld",key_id);
    EXPECT_GT(key_id, 0);
    if(stadata->skeyread){
      test_info(TAG,"skey read,bufflen:%ld",buflen);
      ret = hb_st_skey_read(key_id, (char *)buffer, buflen);
      test_info(TAG,"skey read len:%ld",ret);
      EXPECT_GT(ret, 0);
      keylen = ret;
    }
    //update
    if(stadata->update){
      updata_buf = malloc_hbmem(keylen*2+8);
      update_pload = (char*)updata_buf.virt_addr;
      EXPECT_NE(nullptr, update_pload);
      memset(update_pload, 0, keylen*2+8);
      memcpy(update_pload, "update ", strlen("update "));
      for (size_t j = 0; j < keylen; ++j) {
        *(update_pload + strlen("update ") + 2 * j) = binhex(buffer[j] / 16);
        *(update_pload + strlen("update ") + 2 * j + 1) = binhex(buffer[j] % 16);
      }
      test_info(TAG,"key update:%s",update_pload);
      ret = hb_st_key_update(key_id, update_pload, strlen(update_pload));
      EXPECT_EQ(ret, 0);
    }
    //skeyread
    if(stadata->rekeyread){
      test_info(TAG,"skey read");
      ret = hb_st_skey_read(key_id, (char *)buffer, buflen);
      test_info(TAG,"skey read len:%ld",ret);
      EXPECT_GT(ret, 0);
    }
    if(stadata->spec_read){
      //spec read 的buffer需要设置256
      test_info(TAG,"spec read");
      ret = hb_st_key_spec_read(key_id, (char *)sbuf, 256, 0);
      EXPECT_GT(ret, 0);
      test_info(TAG,"spec read len:%ld",ret);
    }
    //store key buffer
    key_buf = malloc_hbmem(sizeof(hb_key_meta_data) + keylen);
    k_data = (hb_key_meta_data*)key_buf.virt_addr;
    EXPECT_NE(nullptr, k_data);
    memset(k_data, 0, sizeof(hb_key_meta_data) + keylen);

    if(stadata->store){
      if(stadata->importkey){
        test_info(TAG,"key store");
        ret = hb_st_key_store(desc_name, key_meta_data);
        EXPECT_EQ(ret, 0);
      }else{
        //使用add 生成keyid 并存储此key
        store_key_after_add(k_data, buffer, keylen, stadata->index, stadata->storetype, desc_name, key_st_type);
        //store后使用import来检查 是否能导入，导入到ree时，需要传key_meta_data
        if(storetype){
          test_info(TAG,"store mode:%d", stadata->storetype);
          key_ser = hb_st_key_import(desc_name, k_data);
        }else{
          key_ser = hb_st_key_import(desc_name, NULL);
        }
        EXPECT_GT(key_ser, 0);
        test_info(TAG,"import key id:%ld",key_ser);
        EXPECT_EQ(hb_st_key_invalidate(key_ser),0);
      }
    }
    //key search
    if(stadata->search){
      test_info(TAG,"key search");
      ret = hb_st_key_search(KEY_SPEC_USER_KEYRING, "secure-key", keydesc1,KEYRING_ATTACHED);
      test_info(TAG,"search key:%ld",ret);
      EXPECT_GT(ret,0);
    }
    if(stadata->pubkey){
      test_info(TAG,"pubkey read");
      ret = hb_st_pubkey_read(key_id, (char *)pbuf, buflen);
      EXPECT_GT(ret, 0);
      test_info(TAG,"pubkey len:%ld",ret);
    }
    if(stadata->restore){
      if(stadata->importkey){
        ret = hb_st_key_store(desc_name, key_meta_data);
        EXPECT_EQ(ret, 0);
      }else{
        //使用add 生成keyid 并存储此key
        store_key_after_add(k_data, buffer, keylen, stadata->index, stadata->storetype, desc_name, key_st_type);
        if(storetype){
          test_info(TAG,"store mode:%d", key_meta_data->store_mode);
          key_ser = hb_st_key_import(desc_name, k_data);
        }else{
          key_ser = hb_st_key_import(desc_name, NULL);
        }
        EXPECT_GT(key_ser, 0);
        test_info(TAG,"import key id:%ld",key_ser);
        EXPECT_EQ(hb_st_key_invalidate(key_ser),0);
      }
    }
    if(stadata->inforead){
      test_info(TAG,"key info read");
      hb_key_meta_data meta_data = {0};
      if(storetype){
        meta_data.store_mode = 1;
      }
      ret = hb_st_key_info_read(desc_name, &meta_data);
      EXPECT_EQ(ret, 0);
      //如果使用的是import 导入的key,和 key_meta_data 比较, 如果使用的是add 导入的key，和 k_data 比较
      if(stadata->importkey){
        EXPECT_EQ(memcmp(&meta_data, key_meta_data, sizeof(hb_key_meta_data)), 0);
      }else{
        EXPECT_EQ(memcmp(&meta_data, k_data, sizeof(hb_key_meta_data)), 0);
      }
    }
    if(stadata->filetest){
      //使用此key进行加解密
      buf = malloc_hbmem(sizeof(hb_key_meta_data) + data_len);
      Buf = (unsigned char *)buf.virt_addr;
      EXPECT_NE(nullptr, Buf);
      memset(Buf, 0, sizeof(hb_key_meta_data) + data_len);
      EXPECT_EQ(0, hb_get_hwrng((char *)Buf, data_len));
      meta_buf = malloc_hbmem(sizeof(hb_key_meta_data) + data_len);
      meta_data = (hb_key_meta_data*)meta_buf.virt_addr;
      EXPECT_NE(nullptr, meta_data);
      memset(meta_data, 0, sizeof(hb_key_meta_data) + data_len);
      
      meta_data->keyid = key_id;
      meta_data->cipher = stadata->ciphertype;
      meta_data->hash = stadata->hashtype;
      meta_data->store_mode = stadata->storetype;
      if(stadata->hashtype == 1){
        meta_data->digest_len =32;
      }else{
        meta_data->digest_len =64;
      }
      test_info(TAG,"store key id:%d",meta_data->keyid);
      meta_data->keydata_len = data_len;
      test_info(TAG,"len:%d",meta_data->keydata_len);
      memcpy(meta_data->payload, Buf, data_len);

      test_info(TAG,"file store load");
      ret = hb_st_file_store(desc_name, meta_data, NULL);
      EXPECT_EQ(ret, 0);
      ret = hb_st_file_load(desc_name, meta_data, &loadbuf);
      
      EXPECT_EQ(ret, 0);
      EXPECT_EQ((memcmp(Buf,((hb_key_meta_data *)loadbuf)->payload,data_len)), 0);

      test_info(TAG,"delete data");
      EXPECT_EQ(hb_st_data_delete(desc_name, meta_data),0);
      if (meta_buf.virt_addr){
        free_hbmem(meta_buf);
      }
    }
    //key inforead
    if(stadata->reinforead){
      //测完加解密 路径需要重新改成存的密钥
      if(stadata->filetest){
        store_key_after_add(k_data, buffer, keylen, stadata->index, stadata->storetype, desc_name, key_st_type);
      }
      test_info(TAG,"key info read");
      hb_key_meta_data Meta_data = {0};
      if(storetype){
        Meta_data.store_mode = 1;
      }
      ret = hb_st_key_info_read(desc_name, &Meta_data);
      EXPECT_EQ(ret, 0);
      EXPECT_EQ(memcmp(&Meta_data, k_data, sizeof(hb_key_meta_data)), 0);
    }
    test_info(TAG,"invalidate key");
    EXPECT_EQ(hb_st_key_invalidate(key_id),0);
    if(stadata->deldata){
      test_info(TAG,"deldata key");
      //使用add 导入的key，delete前需要先store
      if(stadata->importkey){
        ret = hb_st_key_delete(desc_name, key_meta_data);
      }else{
        ret = hb_st_key_delete(desc_name, k_data);
      }
      EXPECT_EQ(ret, 0);
    }
    if(updata_buf.virt_addr){
      free_hbmem(updata_buf);
      updata_buf.virt_addr = NULL;
    }
    if(key_buf.virt_addr){
      free_hbmem(key_buf);
      key_buf.virt_addr = NULL;
    }
    if(buf.virt_addr){
      free_hbmem(buf);
      buf.virt_addr = NULL;
    }
    free(loadbuf);
  }
  //EXPECT_EQ(hb_st_key_clear_all(),0);
  EXPECT_EQ(hb_st_key_deinit(), 0);
  if (tmp_buf.virt_addr){
    free_hbmem(tmp_buf);
    tmp_buf.virt_addr = NULL;
  }
  if (data_buf.virt_addr){
    free_hbmem(data_buf);
    data_buf.virt_addr = NULL;
  }
  if (spec_buf.virt_addr){
    free_hbmem(spec_buf);
    spec_buf.virt_addr = NULL;
  }
  if (pub_buf.virt_addr){
    free_hbmem(pub_buf);
    pub_buf.virt_addr = NULL;
  }
}

void test_managekey(void* arg) {
  stability_data  *stadata = (stability_data*)arg;
  key_serial_t key_ser, key_id ,keynew;
  hb_mem_common_buf_t tmp_buf, data_buf, pub_buf, spec_buf, key_buf;
  hb_mem_common_buf_t updata_buf;
  tmp_buf.virt_addr = NULL;data_buf.virt_addr = NULL;
  pub_buf.virt_addr = NULL;spec_buf.virt_addr = NULL;
  key_buf.virt_addr = NULL;updata_buf.virt_addr = NULL;
  hb_key_meta_data* key_meta_data;
  unsigned char* skeybuf = NULL;
  unsigned char* pubbuf = NULL;
  unsigned char* specbuf = NULL;
  unsigned char* keybuf = NULL;
  char *update_pload = NULL;
  int64_t ret;
  int len;
  size_t buflen = key_info_map[stadata->index].keysize;
  /*skey read buffer*/
  data_buf = malloc_hbmem(buflen);
  skeybuf = (unsigned char*)data_buf.virt_addr;
  EXPECT_NE(nullptr, skeybuf);
  memset(skeybuf, 0, buflen);
  /*pubkey read buffer*/
  pub_buf = malloc_hbmem(buflen);
  pubbuf = (unsigned char*)pub_buf.virt_addr;
  EXPECT_NE(nullptr, pubbuf);
  memset(pubbuf, 0, buflen);
  /*spec read buffer*/
  spec_buf = malloc_hbmem(buflen);
  specbuf = (unsigned char*)spec_buf.virt_addr;
  EXPECT_NE(nullptr, specbuf);
  memset(specbuf, 0, buflen);
  /*keybuf*/
  key_buf = malloc_hbmem(buflen);
  keybuf = (unsigned char*)key_buf.virt_addr;
  EXPECT_NE(nullptr, keybuf);
  memset(keybuf, 0, buflen);

  EXPECT_EQ(hb_st_key_init(desc_name, NULL), 0);
  /*add*/
  if(stadata->index == 21){
    key_ser = sm9GenkeyTest(true);
  }else{
    key_ser = GenkeyTest((hb_st_key_type_test)stadata->index);
  }
  EXPECT_GT(key_ser,0);
  test_info(TAG,"add key id:%ld", key_ser);
  if (stadata->skeyread) {
    test_info(TAG,"skey read,key size:%ld", buflen);
    ret = hb_st_skey_read(key_ser, (char *)skeybuf, buflen);
    EXPECT_GT(ret, 0);
    test_info(TAG,"skey read len:%ld", ret);
    len = ret;
  }
  if (stadata->pubkey) {
    test_info(TAG,"pubkey read");
    ret = hb_st_pubkey_read(key_ser, (char *)pubbuf, buflen);
    EXPECT_GT(ret, 0);
    test_info(TAG,"pubkey read len:%ld", ret);
  }
  test_info(TAG,"invalidate key");
  EXPECT_EQ(hb_st_key_invalidate(key_ser),0);
  tmp_buf = malloc_hbmem(sizeof(hb_key_meta_data) + len);
  key_meta_data = (hb_key_meta_data*)tmp_buf.virt_addr;
  EXPECT_NE(nullptr, key_meta_data);
  memset(key_meta_data, 0, sizeof(hb_key_meta_data) + len);
  if (stadata->store) {
    test_info(TAG,"store key");
    store_key_after_add(key_meta_data, skeybuf, len, stadata->index, storetype, desc_name, key_st_type);
  }
  if (stadata->inforead) {
    test_info(TAG,"key info read");
    hb_key_meta_data meta_data = {0};
    if (storetype) {
      meta_data.store_mode = 1;
    }
    ret = hb_st_key_info_read(desc_name, &meta_data);
    EXPECT_EQ(ret, 0);
    EXPECT_EQ(memcmp(&meta_data, key_meta_data, sizeof(hb_key_meta_data)), 0);
  }
  if (stadata->importkey) {
    test_info(TAG,"key import");
    //ree存储时meta_data不能为NULL
    if (storetype) {
      test_info(TAG,"store mode:%d", key_meta_data->store_mode);
      key_id = hb_st_key_import(desc_name, key_meta_data);
    }else{
      key_id = hb_st_key_import(desc_name, NULL);
    }
    EXPECT_GT(key_id, 0);
    test_info(TAG,"import key id:%ld",key_id);
  }
  if (stadata->spec_read) {
    test_info(TAG,"key spec read");
    buflen = 256;
    ret = hb_st_key_spec_read(key_id, (char *)specbuf, buflen, 0);
    EXPECT_GT(ret, 0);
    test_info(TAG,"spec read keylen:%ld", ret);
  }
  if (stadata->update) {
    if (stadata->index == 21){
      keynew = sm9GenkeyTest(true);
    }else{
      keynew = GenkeyTest((hb_st_key_type_test)stadata->index);
    }
    EXPECT_GT(keynew, 0);
    test_info(TAG,"new key:%ld", keynew);
    keyupdate_compare(key_id, skeybuf, key_info_map[stadata->index].keysize, 
                      keynew, keybuf, updata_buf, update_pload, false);
  }
  if (stadata->search) {
    if (stadata->index == 21){
      ret = hb_st_key_search(KEY_SPEC_USER_KEYRING, "secure-key", keydesc2,KEYRING_ATTACHED);
    }else{
      ret = hb_st_key_search(KEY_SPEC_USER_KEYRING, "secure-key", keydesc1,KEYRING_ATTACHED);
    }
    test_info(TAG,"search key:%ld",ret);
    EXPECT_GT(ret,0);
  }
  EXPECT_EQ(hb_st_key_invalidate(key_id),0);
  EXPECT_EQ(hb_st_key_invalidate(keynew),0);
  if (stadata->deldata) {
    test_info(TAG,"key delete");
    ret = hb_st_key_delete(desc_name, key_meta_data);
    EXPECT_EQ(ret,0);
  }
  if (tmp_buf.virt_addr){
    free_hbmem(tmp_buf);
    tmp_buf.virt_addr = NULL;
  }
  if (data_buf.virt_addr){
    free_hbmem(data_buf);
    data_buf.virt_addr = NULL;
  }
  if (pub_buf.virt_addr){
    free_hbmem(pub_buf);
    pub_buf.virt_addr = NULL;
  }
  if (spec_buf.virt_addr){
    free_hbmem(spec_buf);
    spec_buf.virt_addr = NULL;
  }
  if (key_buf.virt_addr){
    free_hbmem(key_buf);
    key_buf.virt_addr = NULL;
  }
  /*
  if(updata_buf.virt_addr){
    free_hbmem(updata_buf);
    updata_buf.virt_addr = NULL;
  }*/
  EXPECT_EQ(hb_st_key_deinit(), 0);
}
