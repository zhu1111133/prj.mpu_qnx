#include <gtest/gtest.h>
#include "sec_st_function.h"

#ifdef TAG
#undef TAG
#endif

#define TAG "sec_st_persist_test"

/*
 * @brief Test persistent storage data
 * @param [in] persist_params
 */
void test_persist_data(void* arg) {
  persist_params* per_params = (persist_params*)arg;
  int32_t fd;
  int64_t ret;
  char filepath[128];
  hb_persist_meta_data* pdata;
  hb_persist_meta_data* ukey_pdata;
  hb_key_meta_data* key_meta_data;
  hb_mem_common_buf_t tmp_buf,tmp_buf_data,tmp_data;
  hb_mem_common_buf_t tmp_buf_key,tmp_key_data;
  tmp_buf.virt_addr = NULL;tmp_buf_data.virt_addr = NULL;
  tmp_data.virt_addr = NULL;tmp_buf_key.virt_addr = NULL;
  tmp_key_data.virt_addr = NULL;
  int buflen, use_sign  = 0;
  unsigned char* buffer = NULL;
  unsigned char* src_data = NULL;
  char ser_pubkey_pub_data[key_info_map[per_params->index].keysize] = {0};
  char ser_pubkey_pub_sig[key_info_map[per_params->index].keysize] = {0};
  size_t serpublen = 0;
  size_t serpubsiglen = 0;

  // 用户key方式注册
  if (per_params->register_key) {
    if (strlen(key_info_map[per_params->index].rawsig) == 0){
      use_sign = 0;
    }else{
      use_sign = 1;
    }
    serpublen = read_file_data(key_info_map[per_params->index].rawkey, ser_pubkey_pub_data, 
                                                key_info_map[per_params->index].keysize);
    EXPECT_GT(serpublen, (size_t)0);
    if (use_sign == 1) {
      serpubsiglen = read_file_data(key_info_map[per_params->index].rawsig, ser_pubkey_pub_sig, 
                                                key_info_map[per_params->index].keysize);
      EXPECT_GT(serpubsiglen, (size_t)0);
    }
    test_info(TAG, "keypath:%s", key_info_map[per_params->index].rawkey);
    //申请内存获取密钥信息
    tmp_key_data =
        malloc_hbmem(sizeof(hb_key_meta_data) + serpublen + serpubsiglen);
    key_meta_data = (hb_key_meta_data*)tmp_key_data.virt_addr;
    EXPECT_NE(nullptr, key_meta_data);
    memset(key_meta_data, 0,
           sizeof(hb_key_meta_data) + serpublen + serpubsiglen);
    key_meta_data->version = 0xbadbeef;
    key_meta_data->key_src = 0;
    key_meta_data->export_type = 0;
    key_meta_data->key_st_type = key_st_type;/*明文，需要一级公钥验签bit4 = 1*/
    key_meta_data->key_type = key_info_map[per_params->index].keytype;
    key_meta_data->keysize = key_info_map[per_params->index].keysize;
    key_meta_data->keydata_len = serpublen;
    memcpy(key_meta_data->payload, ser_pubkey_pub_data, serpublen);
    if (use_sign == 1) {
      key_meta_data->digest_len  = serpubsiglen;
	    memcpy(key_meta_data->payload + serpublen, ser_pubkey_pub_sig, serpubsiglen);
    }
    //使用服务注册，将用户密钥信息赋值payload
    tmp_buf_key = malloc_hbmem(sizeof(hb_persist_meta_data) + serpublen +
                           serpubsiglen + sizeof(hb_key_meta_data));
    ukey_pdata = (hb_persist_meta_data*)tmp_buf_key.virt_addr;
    memset(ukey_pdata, 0, sizeof(hb_persist_meta_data));
    ukey_pdata->keyselect = 1;
    ukey_pdata->datalen = serpublen + serpubsiglen + sizeof(hb_key_meta_data);
    memcpy(ukey_pdata->payload, key_meta_data,
           serpublen + serpubsiglen + sizeof(hb_key_meta_data));
    //使用用户密钥注册
    fd = hb_persist_register_with_key(ukey_pdata);
    EXPECT_GT(fd, 0);
    if(fd >= 0){
      test_info(TAG, "persist with key register pass");
    }
    //反复 注册 注销
    if(per_params->registerloop){
      EXPECT_EQ(hb_persist_unregister(fd),0);
      for(int i = 0; i < per_params->loop; i++){
        test_info(TAG, "looptimes:%d", i);
        fd = hb_persist_register_with_key(ukey_pdata);
        EXPECT_GT(fd, 0);
        show_key(100,false);
        if (fd < 0) {
          test_err(TAG, "persist with key register fail");
          EXPECT_EQ(hb_persist_unregister(fd),0);
          show_key(100,false);
          break;
        }
        EXPECT_EQ(hb_persist_unregister(fd),0);
        show_key(100,false);
      }
      if (ukey_pdata) {
        free_hbmem(tmp_buf_key);
      }
      if (key_meta_data) {
        free_hbmem(tmp_key_data);
      }
      goto end;
    }
  }
  else{
    // 注册
    fd = hb_persist_register();
  }
  EXPECT_GE(fd, 0);
  if (fd < 0) {
    test_err(TAG, "persist register fail");
    if (tmp_buf_key.virt_addr) {
        free_hbmem(tmp_buf_key);
        tmp_buf_key.virt_addr = NULL;
    }
    if (tmp_key_data.virt_addr) {
        free_hbmem(tmp_key_data);
        tmp_key_data.virt_addr = NULL;
    }
    goto end;
  }
  // 测试数据是用默认数据，还是指定长度的随机数据
  if (!per_params->data_source) {
    per_params->data_len = sizeof(default_data);
  }
  tmp_data = malloc_hbmem(per_params->data_len);
  src_data = (unsigned char*)tmp_data.virt_addr;
  EXPECT_NE(nullptr, src_data);
  memset(src_data, 0, per_params->data_len);
  if (!per_params->data_source) {
    memcpy(src_data, default_data, per_params->data_len);
  } else {
    test_info(TAG, "use random data, data len:%d", per_params->data_len);
    EXPECT_EQ(0, hb_get_hwrng((char *)src_data, per_params->data_len));
  }

  //申请内存，传入加密信息  
  tmp_buf = malloc_hbmem(sizeof(hb_persist_meta_data) + per_params->data_len);
  pdata = (hb_persist_meta_data*)tmp_buf.virt_addr;
  EXPECT_NE(nullptr, pdata);
  memset(pdata, 0, sizeof(hb_persist_meta_data) + per_params->data_len);

  pdata->cipher = per_params->cipher_type;
  pdata->hash = per_params->hash_type;
  pdata->datalen = per_params->data_len;
  pdata->secstore = per_params->store_type;
  memcpy(pdata->payload, src_data, pdata->datalen);

  // 是否存储加密信息，如果存储，解密时直接从存储中获取，否则需要将加密信息赋值给解密payload
  if (!per_params->path_flag) {
    memcpy(filepath, map_file_path[per_params->path_index], 128);
    (void)snprintf(pdata->path, FILE_NAME_MAX_LEN, "%s", filepath);
  }
  test_info(TAG, "encrypt data");
  ret = hb_persist_encrypt_data(fd, pdata);
  if (ret == 0) {
    test_info(TAG,"encrypt pass");
  }else{
    test_err(TAG,"encrypt fail");
  }
  EXPECT_EQ(ret, 0);
  // 重启hb_st_server服务后，再测试解密
  if (per_params->restart_server) {
    show_key(100,true);
  }
  // 申请内存，记录加密后的信息
  if (per_params->path_flag) {
    buflen = pdata->outlen;
    tmp_buf_data = malloc_hbmem(pdata->outlen);
    buffer = (unsigned char*)tmp_buf_data.virt_addr;
    memcpy(buffer, pdata->outbuf, pdata->outlen);
    free(pdata->outbuf);
    // 为解密重新申请内存
    if (pdata) {
        free_hbmem(tmp_buf);
    }
    tmp_buf = malloc_hbmem(sizeof(hb_persist_meta_data) + buflen);
    pdata = (hb_persist_meta_data*)tmp_buf.virt_addr;
    EXPECT_NE(nullptr, pdata);
    memset(pdata, 0, sizeof(hb_persist_meta_data));
    pdata->cipher = per_params->cipher_type;
    pdata->hash = per_params->hash_type;
    pdata->datalen = buflen;
    pdata->secstore = per_params->store_type;
    memcpy(pdata->payload, buffer, pdata->datalen);
    if (buffer) {
      free_hbmem(tmp_buf_data);
    }
  }
  if (per_params->destorykey) {
    //破坏用户密钥,解密失败，注销，退出
    test_info(TAG,"decrypt after destory key");
    EXPECT_EQ(hb_st_key_clear_all(), 0);
    ret = hb_persist_decrypt_data(fd, pdata);
    EXPECT_NE(ret, 0);
    ret = hb_persist_decrypt_data(fd, pdata);
    EXPECT_NE(ret, 0);
    EXPECT_EQ(hb_persist_unregister(fd),0);
    goto exit;
  }
  if (per_params->restart_server) {
    test_info(TAG,"decrypt after restart server");
    ret = hb_persist_decrypt_data(fd, pdata);
    EXPECT_NE(ret, 0);  // 重启服务后解密失败，注销退出
    EXPECT_NE(hb_persist_unregister(fd),0);
    goto exit;
  } 
  //解密
  ret = hb_persist_decrypt_data(fd, pdata);
  if (ret == 0) {
    test_info(TAG,"decrypt pass");
  }
  EXPECT_EQ(ret, 0);
  // 重复解密读取
  if (per_params->redec_flag) {
    ret = hb_persist_decrypt_data(fd, pdata);
    if (ret == 0) {
      test_info(TAG,"redec pass");
    }
    EXPECT_EQ(ret, 0);
  }
  EXPECT_EQ(memcmp(src_data, pdata->outbuf, pdata->outlen), 0);
  test_info(TAG,"check ok");
  if (pdata != NULL && pdata->outbuf != NULL) {
    free(pdata->outbuf);
    pdata->outbuf = NULL;
  }
  // 删除加密文件
  if (!per_params->path_flag) {
    if (per_params->del_full || per_params->store_type) {
        // 采用delete data full的方式删除文件
        ret = hb_persist_delete_data_full(fd, filepath, pdata);
        test_info(TAG,"delete full pass");
    } else {
        ret = hb_persist_delete_data(fd, filepath);
        test_info(TAG,"delete pass");
    }
    EXPECT_EQ(ret, 0);
    // 加密文件删除后尝试解密读取
    if (per_params->redec_after_delete) {
        ret = hb_persist_decrypt_data(fd, pdata);
        EXPECT_NE(ret, 0);
        EXPECT_EQ(hb_persist_unregister(fd),0);
        goto exit; 
    }
    //重复删除 会失败
    if(per_params->redel_flag){
      test_info(TAG,"redel data");
      if(per_params->del_full || per_params->store_type){
        ret = hb_persist_delete_data_full(fd, filepath, pdata);
      }else{
        ret = hb_persist_delete_data(fd, filepath);
      }
      EXPECT_NE(ret, 0);
    }
  }
  ret = hb_persist_unregister(fd);
  EXPECT_EQ(ret, 0);
  test_info(TAG,"unregister pass");
exit:
  if (tmp_buf.virt_addr) {
    free_hbmem(tmp_buf);
    tmp_buf.virt_addr = NULL;
  }
  if (tmp_data.virt_addr) {
    free_hbmem(tmp_data);
    tmp_data.virt_addr = NULL;
  }
  if (tmp_buf_key.virt_addr) {
    free_hbmem(tmp_buf_key);
    tmp_buf_key.virt_addr = NULL;
  }
  if (tmp_key_data.virt_addr) {
    free_hbmem(tmp_key_data);
    tmp_key_data.virt_addr = NULL;
  }
end:
  test_info(TAG,"test end");
}



void test_persist_write_read(void* arg){
  persist_params* per_params = (persist_params*)arg;
  hb_persist_meta_data* pdata;
  hb_mem_common_buf_t tmp_buf;
  int32_t fd;
  int64_t ret;
  char filepath[128];
  fd = hb_persist_register();
  EXPECT_GE(fd, 0);
  memcpy(filepath, map_file_path[per_params->path_index], 128);
  per_params->data_len = sizeof(default_data);
  tmp_buf = malloc_hbmem(sizeof(hb_persist_meta_data) + per_params->data_len);
  pdata = (hb_persist_meta_data*)tmp_buf.virt_addr;
  EXPECT_NE(nullptr, pdata);
  memset(pdata, 0, sizeof(hb_persist_meta_data) + per_params->data_len);
  pdata->secstore = per_params->store_type;
  pdata->cipher = per_params->cipher_type;
  pdata->hash = per_params->hash_type;
  pdata->datalen = per_params->data_len;
  if(per_params->userkey){
    pdata->keyselect = 1;
  }
  (void)snprintf(pdata->path, FILE_NAME_MAX_LEN, "%s", filepath);
  if(per_params->encrypt){
    memcpy(pdata->payload, default_data, pdata->datalen);
    ret = hb_persist_encrypt_data(fd, pdata);
    if(per_params->userkey){
      EXPECT_NE(ret, 0);
    }else{
      EXPECT_EQ(ret, 0);
    }
  }
  if(per_params->decrypt){
    ret = hb_persist_decrypt_data(fd, pdata);
    EXPECT_EQ(ret, 0);
    EXPECT_EQ(memcmp(default_data, pdata->outbuf, pdata->outlen),0);
    if (pdata != NULL && pdata->outbuf != NULL) {
      free(pdata->outbuf);
      pdata->outbuf = NULL;
    }
    if(per_params->store_type){
      ret = hb_persist_delete_data_full(fd, filepath, pdata);
    }else{
      ret = hb_persist_delete_data(fd,filepath);
    }
    EXPECT_EQ(ret, 0);
  }
  ret = hb_persist_unregister(fd);
  EXPECT_EQ(ret, HB_PERSIST_OK);
  if(pdata){
    free_hbmem(tmp_buf);
  }
}

