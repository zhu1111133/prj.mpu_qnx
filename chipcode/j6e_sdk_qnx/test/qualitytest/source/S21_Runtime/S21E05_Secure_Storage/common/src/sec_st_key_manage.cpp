#include <gtest/gtest.h>
#include "sec_st_function.h"

#ifdef TAG
#undef TAG
#endif

#define TAG "sec_st_key_test"

/*
 * @brief Test key data
 * @param [in] key_data
 */
void test_key_management(void* arg) {
  key_data* data = (key_data*)arg;
  hb_mem_common_buf_t tmp_buf, data_buf;
  tmp_buf.virt_addr = NULL;data_buf.virt_addr = NULL;
  int64_t ret;
  key_serial_t key_ser;
  size_t buflen = key_info_map[data->index].keysize;
  char ser_pubkey_pub_data[buflen] = {0};
  char ser_pubkey_pub_sig[buflen] = {0};
  unsigned char* buffer = NULL;
  int i, use_sign = 0;
  size_t serpublen = 0, serpubsiglen = 0;
  hb_key_meta_data *key_meta_data;
  //判断是否使用sign文件
  if(strlen(key_info_map[data->index].rawsig) == 0){
    use_sign = 0;
  }else{
    use_sign = 1;
  }
  serpublen = read_file_data(key_info_map[data->index].rawkey, ser_pubkey_pub_data, buflen);
  test_info(TAG,"file path:%s, publen:%ld, sign:%d", key_info_map[data->index].rawkey, serpublen, use_sign);
  if(use_sign == 1){
    serpubsiglen = read_file_data(key_info_map[data->index].rawsig, ser_pubkey_pub_sig, buflen);
    EXPECT_GT(serpubsiglen, (size_t)0);
  }
  
  tmp_buf = malloc_hbmem(sizeof(hb_key_meta_data) + serpublen + serpubsiglen);
  key_meta_data = (hb_key_meta_data*)tmp_buf.virt_addr;
  EXPECT_NE(nullptr, key_meta_data);
  memset(key_meta_data, 0, sizeof(hb_key_meta_data) + serpublen + serpubsiglen);

  data_buf = malloc_hbmem(sizeof(hb_key_meta_data) + serpublen + serpubsiglen);
  buffer = (unsigned char*)data_buf.virt_addr;
  EXPECT_NE(nullptr, buffer);
  //是否主备存储
  if(data->back){
	  EXPECT_EQ(hb_st_key_init(mainpath,backpath), 0);
  }
  else{
    EXPECT_EQ(hb_st_key_init(mainpath,NULL), 0);
  }
  key_meta_data->store_mode  = data->store_mode;
  key_meta_data->version	   = 0xbadbeef;
  key_meta_data->key_src	   = 0;
  key_meta_data->export_type = 0;
  if(data->errdata){
	  key_meta_data->key_st_type = 0b11111;
  }
  else{
    key_meta_data->key_st_type = key_st_type;
  }
  test_info(TAG, "key_st_type:%d", key_meta_data->key_st_type);
  key_meta_data->key_type = key_info_map[data->index].keytype;
  test_info(TAG,"keytype:%u,keysize:%u",key_info_map[data->index].keytype,key_info_map[data->index].keysize);
  key_meta_data->keysize  = key_info_map[data->index].keysize;
	key_meta_data->keydata_len = serpublen;
  memcpy(key_meta_data->payload, ser_pubkey_pub_data, serpublen);
  if(use_sign == 1){
	  key_meta_data->digest_len  = serpubsiglen;
	  memcpy(key_meta_data->payload + serpublen, ser_pubkey_pub_sig, serpubsiglen);
  }
  test_info(TAG,"test mode:%d",key_meta_data->store_mode);
  /* 存储 hb_st_key_store*/
  for(i = 0 ; i < data->loop ; i++){
    test_info(TAG,"key store loop:%d",i);
    ret = hb_st_key_store(mainpath, key_meta_data);
    EXPECT_EQ(ret, 0);
    if(data->samestore){//同时将key存储在rpmb和ree
      if(data->store_mode == 1){
        key_meta_data->store_mode = 0;
        test_info(TAG,"store key to rpmb");
      }else{
        key_meta_data->store_mode = 1;
        test_info(TAG,"store key to ree");
      }
      test_info(TAG,"mode:%d",key_meta_data->store_mode);
      ret = hb_st_key_store(mainpath, key_meta_data);
      EXPECT_EQ(ret, 0);
    }
  }
  //指定删除前需要非主备存储
  if(data->demkey && !data->debkey){
    EXPECT_EQ(hb_st_key_deinit(), 0);
    test_info(TAG,"deinit ok");
    EXPECT_EQ(hb_st_key_init(mainpath,NULL), 0);
    test_info(TAG,"init main ok");
    EXPECT_EQ(hb_st_key_delete(mainpath,key_meta_data),0);
    test_info(TAG,"delete main key ok");
  }
  if(data->debkey && !data->demkey){
    EXPECT_EQ(hb_st_key_deinit(), 0);
    test_info(TAG,"deinit ok");
    EXPECT_EQ(hb_st_key_init(NULL,backpath), 0);
    test_info(TAG,"init back ok");
    EXPECT_EQ(hb_st_key_delete(backpath,key_meta_data),0);
    test_info(TAG,"delete back key ok");
  }
  if(data->debkey && data->demkey){
    EXPECT_EQ(hb_st_key_delete(mainpath,key_meta_data),0);
    test_info(TAG,"delete main back key ok");
  }
  if(data->demkey || data->debkey){
    EXPECT_EQ(hb_st_key_deinit(), 0);
    EXPECT_EQ(hb_st_key_init(mainpath,backpath), 0);
  }
  //使用desc import key
  if(data->desc){
    test_info(TAG,"keydes_import");
    key_ser = hb_st_keydesc_import(mainpath, key_meta_data, "test");
    if(data->demkey&&data->debkey){
      EXPECT_LT(key_ser, 0);
    }
    else{
      EXPECT_GT(key_ser, 0);
      test_info(TAG,"keydes:%ld",key_ser);
    }
    //反复import
    if(data->reimport){
      key_ser = hb_st_keydesc_import(mainpath, key_meta_data, "retry");
      EXPECT_GT(key_ser, 0);
      test_info(TAG,"keydes retry:%ld",key_ser);
    }
  }else{
    //直接使用key数据导入，不用存储key的位置
    if(!data->path_import){
      key_ser = hb_st_key_import(NULL, key_meta_data);
      test_info(TAG,"key_import without path");
      test_info(TAG,"key:%ld",key_ser);
    }else{
      if(data->store_mode) {//REE key_meta_data 不能为空
        key_ser = hb_st_key_import(mainpath, key_meta_data);
        test_info(TAG,"key_import with path and data");
        test_info(TAG,"key:%ld",key_ser);
      }else{
        key_ser = hb_st_key_import(mainpath, NULL);
        test_info(TAG,"key_import with path");
        test_info(TAG,"key:%ld",key_ser);
      }
    }
    if((data->demkey&&data->debkey)|| data->errdata){
      EXPECT_LT(key_ser, 0);
    }
    else{
      EXPECT_GE(key_ser, 0);
    }
    if(data->reimport){
      test_info(TAG,"key_import");
      key_ser = hb_st_key_import(mainpath, NULL);
      EXPECT_GE(key_ser, 0);
      test_info(TAG,"key:%ld",key_ser);
    }
  }
  /*hb_st_skey_read*/
  if(data->keyread){
    test_info(TAG,"keyread");
    for(i = 0 ; i<data->loop ; i++){
      memset(buffer, 0, buflen);
      ret = hb_st_skey_read(key_ser, (char *)buffer, buflen);
      EXPECT_GT(ret, 0);
      test_info(TAG,"key:%ld",key_ser);
      test_info(TAG,"ret:%ld",ret);
    }
  }
  /*hb_st_pubkey_read*/
  if(data->pubkeyread){
    test_info(TAG,"pubkeyread");
    for(i = 0 ; i<data->loop ; i++){
      memset(buffer, 0, buflen);
      ret = hb_st_pubkey_read(key_ser, (char *)buffer, buflen);
      EXPECT_GT(ret, 0);
      test_info(TAG,"key:%ld",key_ser);
      test_info(TAG,"ret:%ld",ret);
    }
  }
  /*hb_st_spec_read*/
  if(data->specread){
    test_info(TAG,"specread");
    for(i = 0 ; i<data->loop ; i++){
      buflen = 256;
      memset(buffer, 0, buflen);
      ret = hb_st_key_spec_read(key_ser, (char *)buffer, buflen, 0);
      EXPECT_GE(ret, 0);
      buflen = key_info_map[data->index].keysize;
    }
  }
  /*hb_st_key_info_read*/
  if(data->keyinfo){
    test_info(TAG,"key inforead");
    hb_key_meta_data meta_data = {0};
    for(i = 0 ; i<data->loop ; i++){
      if(data->store_mode){
        meta_data.store_mode = 1;
      }
      ret = hb_st_key_info_read(mainpath, &meta_data);
      EXPECT_EQ(ret, 0);
      EXPECT_EQ(memcmp(&meta_data, key_meta_data, sizeof(hb_key_meta_data)), 0);
    }
  }
  /*hb_st_key_invalidate*/
  test_info(TAG,"key invalidate");
  if((data->demkey && data->debkey) || data->errdata){
    EXPECT_EQ(hb_st_key_invalidate(key_ser),HBST_DELETE_ERR_GENERIC);
  }else{
    EXPECT_EQ(hb_st_key_invalidate(key_ser),0);
  }
  if(data->reinvalite){
    for(i = 0 ; i<data->loop ; i++){
      EXPECT_EQ(hb_st_key_invalidate(key_ser),HBST_DELETE_ERR_GENERIC);
    }
  }
  /*hb_st_key_delete*/
  if(data->keydel){
    test_info(TAG,"key delete");
    ret = hb_st_key_delete(mainpath, key_meta_data);
    EXPECT_EQ(ret,0);
    if(data->rekeydel){
      test_info(TAG,"key delete retry");
      for(i = 0 ; i<data->loop ; i++){
        EXPECT_EQ(hb_st_key_delete(mainpath, key_meta_data),HBST_DELETE_ERR_BASE + HBST_ERR_OPEN);
      }
    }
  }
  /*hb_st_data_delete*/
  if(data->datadel){
    test_info(TAG,"data delete");
    ret = hb_st_data_delete(mainpath, key_meta_data);
    EXPECT_EQ(ret,HBST_DELETE_ERR_BASE + HBST_ERR_OPEN);
    if(data->redatadel){
      for(i = 0 ; i<data->loop ; i++){
        EXPECT_EQ(hb_st_data_delete(mainpath, key_meta_data),HBST_DELETE_ERR_BASE + HBST_ERR_OPEN);
      }
    }
  }
  test_info(TAG,"clear_all");
  EXPECT_EQ(0,hb_st_key_clear_all());
  test_info(TAG,"key_deinit");
  EXPECT_EQ(0, hb_st_key_deinit());
  if (tmp_buf.virt_addr){
	  free_hbmem(tmp_buf);
    tmp_buf.virt_addr = NULL;
  }
  if (data_buf.virt_addr){
	  free_hbmem(data_buf);
    tmp_buf.virt_addr = NULL;
  }
}
/*
 * @brief Test file store load
 * @param [in] key_data
 */
void test_file_store_load(void* arg) {
  filedata *fdata = (filedata*)arg;
  int i;
  int64_t ret;
  int use_sign = 0;
  key_serial_t key_ser;
  hb_mem_common_buf_t tmp_buf,key_buf,data_buf;
  tmp_buf.virt_addr = NULL;key_buf.virt_addr = NULL;
  data_buf.virt_addr = NULL;
  hb_key_meta_data *meta_data;
  hb_key_meta_data *key_meta_data;
  size_t buflen = key_info_map[fdata->index].keysize;
  char ser_pubkey_pub_data[buflen] = {0};
  char ser_pubkey_pub_sig[buflen] = {0};
  size_t serpublen = 0;
  size_t serpubsiglen = 0;
  int pload_len = strlen(key_info_map[fdata->index].newkey);
  unsigned char *storebuf = NULL;
  unsigned char *loadbuf = NULL;
  unsigned char* src_data = NULL;

  if(!fdata->noinit){
    if(fdata->back){
      EXPECT_EQ(hb_st_key_init(mainpath,backpath),0);
    }else{
      EXPECT_EQ(hb_st_key_init(mainpath,NULL),0);
    }
  }
  //使用key_import创建key,或者使用add
  if(fdata->import){
    //判断是否使用sign文件
    if(strlen(key_info_map[fdata->index].rawsig) == 0){
      use_sign = 0;
    }else{
      use_sign = 1;
    }
    test_info(TAG,"file:%s", key_info_map[fdata->index].rawkey);
    test_info(TAG,"use_sign:%d",use_sign);
    serpublen = read_file_data(key_info_map[fdata->index].rawkey, ser_pubkey_pub_data, buflen);
    EXPECT_GT(serpublen, (size_t)0);
    test_info(TAG,"publen:%ld",serpublen);
    test_info(TAG,"keytype %u,keysize:%ld",key_info_map[fdata->index].keytype,buflen);
    if(use_sign == 1){
      serpubsiglen = read_file_data(key_info_map[fdata->index].rawsig, ser_pubkey_pub_sig, buflen);
      EXPECT_GT(serpubsiglen, (size_t)0);
    }
  
    tmp_buf = malloc_hbmem(sizeof(hb_key_meta_data) + serpublen + serpubsiglen);
    key_meta_data = (hb_key_meta_data*)tmp_buf.virt_addr;
    EXPECT_NE(nullptr, key_meta_data);
    memset(key_meta_data, 0, sizeof(hb_key_meta_data) + serpublen + serpubsiglen);

    key_meta_data->version	   = 0xbadbeef;
    key_meta_data->key_src	   = 0;
    key_meta_data->export_type = 0;
    key_meta_data->key_st_type = key_st_type;
    key_meta_data->key_type    = key_info_map[fdata->index].keytype;
    key_meta_data->keysize	   = key_info_map[fdata->index].keysize;
    key_meta_data->keydata_len = serpublen;
    test_info(TAG,"key_st_type:%d",key_meta_data->key_st_type);
    memcpy(key_meta_data->payload, ser_pubkey_pub_data, serpublen);
    if(use_sign == 1){
	    key_meta_data->digest_len  = serpubsiglen;
	    memcpy(key_meta_data->payload + serpublen, ser_pubkey_pub_sig, serpubsiglen);
    }
    //使用importdes
    if(fdata->desc){
      key_ser = hb_st_keydesc_import(NULL, key_meta_data, "testimport");
      test_info(TAG,"hb_st_keydes_import,key:%ld",key_ser);
    }else{
      key_ser = hb_st_key_import(NULL, key_meta_data);
      test_info(TAG,"hb_st_key_import,key:%ld",key_ser);
    }
  }else{
    key_ser = hb_st_key_add("secure-key", "testkey", key_info_map[fdata->index].newkey, 
                            pload_len, KEY_SPEC_USER_KEYRING);
    test_info(TAG,"hb_st_key_add,key:%ld",key_ser);
  }
  EXPECT_GT(key_ser, 0);
  //加密
  data_buf = malloc_hbmem(sizeof(hb_key_meta_data) + fdata->data_len);
  meta_data = (hb_key_meta_data*)data_buf.virt_addr;
  EXPECT_NE(nullptr, meta_data);
  memset(meta_data, 0, sizeof(hb_key_meta_data) + fdata->data_len);

  //设置加密失败
  if(fdata->encfail){
    meta_data->keyid = -1;
  }
  else{
    meta_data->keyid = key_ser;
  }
  if(!fdata->randomdata){
    fdata->data_len = sizeof(default_data);
  }
  //加密的数据为随机数
  key_buf = malloc_hbmem(fdata->data_len);
  src_data = (unsigned char*)key_buf.virt_addr;
  EXPECT_NE(nullptr, src_data);
  memset(src_data, 0, fdata->data_len);
  if(fdata->randomdata){
    test_info(TAG,"use random data");
    EXPECT_EQ(0, hb_get_hwrng((char *)src_data, fdata->data_len));
  }else{
    memcpy(src_data, default_data, fdata->data_len);
  }
  test_info(TAG,"keyid:%d",meta_data->keyid);
  meta_data->store_mode = fdata->store_type;
  meta_data->cipher = fdata->cipher_type;
  meta_data->hash = fdata->hash_type;
  meta_data->keydata_len = fdata->data_len;
  if(fdata->hash_type == 1){
    meta_data->digest_len =32;
  }else{
    meta_data->digest_len =64;
  }
  memcpy(meta_data->payload, src_data, fdata->data_len);
  //纯加解密，不传path，不存储加密信息
  if(fdata->nostore){
    ret = hb_st_file_store(NULL, meta_data, &storebuf);
    EXPECT_GT(ret, 0);
    meta_data->keydata_len 	= ret;
    memcpy(meta_data->payload, storebuf, ret);
    ret = hb_st_file_load(NULL, meta_data, &loadbuf);
    EXPECT_EQ(ret, 0);
    ret = memcmp(src_data,((hb_key_meta_data *)loadbuf)->payload,fdata->data_len);
    EXPECT_EQ(ret, 0);
    if(ret == 0){
      test_info(TAG,"data check pass");
    }else{
      test_err(TAG,"check fail");
    }
    goto exit;
  }
  //是否反复加密
  for(i = 0; i < fdata->storeloop; i++){
    if(fdata->load){
      test_info(TAG, "file store mode:%d", meta_data->store_mode);
      ret = hb_st_file_store(mainpath, meta_data, NULL);
      test_info(TAG,"store no outbuf ok");
    }else{
      test_info(TAG,"file store");
      ret = hb_st_file_store(mainpath, meta_data, &storebuf);
    }
    //如果没有init初始化、keyid错误或加密超过空间大小的数据 加密失败，退出
    if(fdata->noinit || fdata->encfail || fdata->bigdata){
      EXPECT_LT(ret, 0);
      test_info(TAG,"fail ret:%ld",ret);
      goto exit;
    }
    //如果加密不存储，需要传storebuf 返回值大于0，如果要解密，不传storebuf，返回值等于0(传加密出的参数)
    if(fdata->load){
      EXPECT_EQ(ret, 0);
    }
    else{
      EXPECT_GT(ret, 0);
      test_info(TAG,"store len:%ld",ret);
    }
  }
  //设置解密失败
  if(fdata->decfail){
    meta_data->keyid = -1;
  }
  else{
    meta_data->keyid = key_ser;
  }
  //指定删除前需要非主备存储 只删除主文件
  if(fdata->delmaindata && !fdata->delbackdata){
    EXPECT_EQ(hb_st_key_deinit(), 0);
    test_info(TAG,"deinit ok");
    EXPECT_EQ(hb_st_key_init(mainpath,NULL), 0);
    test_info(TAG,"init main ok");
    EXPECT_EQ(hb_st_data_delete(mainpath,meta_data),0);
    test_info(TAG,"delete main data ok");
  }
  //只删除备文件
  if(fdata->delbackdata && !fdata->delmaindata){
    EXPECT_EQ(hb_st_key_deinit(), 0);
    test_info(TAG,"deinit ok");
    EXPECT_EQ(hb_st_key_init(NULL,backpath), 0);
    test_info(TAG,"init back ok");
    EXPECT_EQ(hb_st_data_delete(backpath,meta_data),0);
    test_info(TAG,"delete back data ok");
  }
  //主备文件都删除
  if(fdata->delmaindata && fdata->delbackdata){
    EXPECT_EQ(hb_st_data_delete(mainpath,meta_data),0);
    test_info(TAG,"delete main back data ok");
  }
  //删除后需要重新init
  if(fdata->delmaindata || fdata->delbackdata){
    EXPECT_EQ(hb_st_key_deinit(), 0);
    EXPECT_EQ(hb_st_key_init(mainpath,backpath), 0);
  }
  //解密
  if(fdata->load){
    for(i = 0; i < fdata->loadloop ; i++){
      test_info(TAG,"file load time:%d", i);
      ret = hb_st_file_load(mainpath, meta_data, &loadbuf);
      //解密keyid修改 主备加密信息都删除 未init 非备份存储删除数据 都会解密失败
      if(fdata->decfail || (fdata->delmaindata&&fdata->delbackdata) || fdata->noinit
                                  ||(fdata->delmaindata&&!fdata->back) ){
        EXPECT_LT(ret, 0);
        test_info(TAG, "test file load failed pass");
        goto exit;
      }
      EXPECT_EQ(ret, 0);
    }
    //判断加密前的数据和解密后的数据一致
    ret = memcmp(src_data,((hb_key_meta_data *)loadbuf)->payload,fdata->data_len);
    EXPECT_EQ(ret, 0);
    if(ret == 0){
      test_info(TAG,"data check pass");
    }else{
      test_err(TAG,"check fail");
    }
  }
  //删除数据
  if(fdata->deldata){
    ret = hb_st_data_delete(mainpath, meta_data);
    EXPECT_EQ(ret,0);
    if(ret == 0){
      test_info(TAG,"data delete pass");
    }else{
      test_err(TAG,"data delete fail");
    }
  }

  exit:
    test_info(TAG,"test end");
    EXPECT_EQ(0,hb_st_key_clear_all());
    EXPECT_EQ(hb_st_key_deinit(), 0);
    if (tmp_buf.virt_addr){
      free_hbmem(tmp_buf);
      tmp_buf.virt_addr = NULL;
    }
    if (data_buf.virt_addr){
      free_hbmem(data_buf);
      data_buf.virt_addr = NULL;
    }
    if (key_buf.virt_addr){
      free_hbmem(key_buf);
      key_buf.virt_addr = NULL;
    }
    free(storebuf);
    free(loadbuf);
}

/*
 * @brief test power  between store and load
 * @param [in] fdata
 */
void Powerdown_test(void* arg){
  filedata *fdata = (filedata*)arg;
  key_serial_t key_ser,key_id;
  hb_mem_common_buf_t tmp_buf,data_buf;
  tmp_buf.virt_addr = NULL;
  data_buf.virt_addr = NULL;
  size_t serpublen;
  size_t bufflen = key_info_map[fdata->index].keysize;
  char ser_pubkey_pub_data[bufflen];
  unsigned char *loadbuf = NULL;
  int64_t ret;
  hb_key_meta_data *key_meta_data;
  hb_key_meta_data *meta_data;
  if(!fdata->noinit){
    if(fdata->back){
      EXPECT_EQ(hb_st_key_init(mainpath,backpath),0);
    }else{
      EXPECT_EQ(hb_st_key_init(mainpath,NULL),0);
    }
  }
  if(fdata->import){//只在store时import
    serpublen = read_file_data(key_info_map[fdata->index].rawkey, ser_pubkey_pub_data, bufflen);
    EXPECT_GT(serpublen, (size_t)0);
    test_info(TAG,"publen:%ld",serpublen);

    tmp_buf = malloc_hbmem(sizeof(hb_key_meta_data) + serpublen);
    key_meta_data = (hb_key_meta_data*)tmp_buf.virt_addr;
    EXPECT_NE(nullptr, key_meta_data);
    memset(key_meta_data, 0, sizeof(hb_key_meta_data) + serpublen);
    
    key_meta_data->store_mode = fdata->store_type;
    key_meta_data->version	   = 0xbadbeef;
    key_meta_data->key_src	   = 0;
    key_meta_data->export_type = 0;
    key_meta_data->key_st_type = key_st_type;/*明文，需要一级公钥验签bit4 = 1 0b10000 */
    key_meta_data->key_type    = key_info_map[fdata->index].keytype; //TEE_TYPE_RSA_PUBLIC_KEY
    key_meta_data->keysize	   = key_info_map[fdata->index].keysize; //2048
    key_meta_data->keydata_len = serpublen;
    memcpy(key_meta_data->payload, ser_pubkey_pub_data, serpublen);
  }
  if(fdata->storekey){
    ret = hb_st_key_store(mainpath, key_meta_data);
	  EXPECT_EQ(ret, 0);
  }else{
    if(fdata->powerkey){
      key_ser = hb_st_keydesc_import(mainpath, NULL, "test");//断电后，从保存的路径import key
      test_info(TAG,"hb_st_keydesc_import no data");
      EXPECT_GT(key_ser, 0);
    }else {
      if(fdata->store){
        key_ser = hb_st_keydesc_import(NULL, key_meta_data, "test");//直接使用数据import
        EXPECT_GT(key_ser, 0);
        test_info(TAG,"hb_st_keydesc_import no path");
        test_info(TAG,"keyid:%ld",key_ser);
      }
    }
  }
  //加解密
  data_buf = malloc_hbmem(sizeof(hb_key_meta_data) + sizeof(default_data));
  meta_data = (hb_key_meta_data*)data_buf.virt_addr;
  memset(meta_data, 0, sizeof(hb_key_meta_data) + sizeof(default_data));
  EXPECT_NE(nullptr, meta_data);

  meta_data->store_mode = fdata->store_type;
  meta_data->cipher = fdata->cipher_type;
  meta_data->hash = fdata->hash_type;
  meta_data->keydata_len = sizeof(default_data);
  test_info(TAG,"store mode:%d, cipher:%d,hash %d",meta_data->store_mode,meta_data->cipher,meta_data->hash);
  
  if(fdata->hash_type == 1){
    meta_data->digest_len =32;
  }else{
    meta_data->digest_len =64;
  }
  
  if(fdata->store&&!fdata->storekey){//存储key时断电 不做加解密
    meta_data->keyid = key_ser;
    test_info(TAG,"store key id:%d",meta_data->keyid);
    memcpy(meta_data->payload, default_data, sizeof(default_data));
    ret = hb_st_file_store(mainpath, meta_data, NULL);
    EXPECT_EQ(ret, 0);
    if(ret == 0){
        test_info(TAG,"file store pass");
    }else{
        test_err(TAG,"file store fail");
    }
  }
  if(fdata->power&&!fdata->storekey){
    //load时先读出store时的keyid，再赋值
    key_id = hb_st_key_search(KEY_SPEC_USER_KEYRING, "secure-key", "test",KEY_SPEC_USER_KEYRING);
    meta_data->keyid = key_id;
    test_info(TAG,"keyid:%d",meta_data->keyid);
    EXPECT_GT(key_id, 0);
    test_info(TAG,"file load");
    ret = hb_st_file_load(mainpath, meta_data, &loadbuf);
    if(fdata->noinit){
      EXPECT_NE(ret, 0);
      EXPECT_EQ(0,hb_st_key_clear_all());
      goto exit;
    }else{
      EXPECT_EQ(ret, 0);
    }
    if(ret == 0){
        test_info(TAG,"file load pass");
    }else{
        test_err(TAG,"file load fail");
    }
    ret = memcmp(default_data,((hb_key_meta_data *)loadbuf)->payload,sizeof(default_data));
    EXPECT_EQ(ret, 0);
    if(ret == 0){
        test_info(TAG,"check load data pass");
    }else{
        test_err(TAG,"check load data fail");
    }
    ret = hb_st_data_delete(mainpath, meta_data);
    EXPECT_EQ(ret,0);
    EXPECT_EQ(0,hb_st_key_clear_all());
  }

  exit:
    EXPECT_EQ(hb_st_key_deinit(), 0);
    if (tmp_buf.virt_addr){
      free_hbmem(tmp_buf);
      tmp_buf.virt_addr = NULL;
    }
    if (data_buf.virt_addr){
      free_hbmem(data_buf);
      data_buf.virt_addr = NULL;
    }
}

void Rollback_test(void* arg){
  filedata *fdata = (filedata*)arg;
  hb_mem_common_buf_t tmp_buf;
  key_serial_t key_ser, key_id;
  hb_key_meta_data *key_meta_data;
  unsigned char *loadbuf = NULL;
  char data1[10] = "123456789";
  char data2[7] = "abcdef";
  int64_t ret;
  int pload_len = strlen(key_info_map[fdata->index].newkey);

  key_ser = hb_st_key_add("secure-key", keydesc1, key_info_map[fdata->index].newkey, 
                            pload_len, KEY_SPEC_USER_KEYRING);
  key_id = hb_st_key_add("secure-key", keydesc2, key_info_map[fdata->index].newkey, 
                            pload_len, KEY_SPEC_USER_KEYRING);
  test_info(TAG,"key1:%ld,key2:%ld",key_ser,key_id);
  EXPECT_EQ(hb_st_key_init(mainpath,backpath),0);

  //加解密
  tmp_buf = malloc_hbmem(sizeof(hb_key_meta_data) + sizeof(data1));
  key_meta_data = (hb_key_meta_data*)tmp_buf.virt_addr;
  memset(key_meta_data, 0, sizeof(hb_key_meta_data) + sizeof(data1));
  EXPECT_NE(nullptr, key_meta_data);

  key_meta_data->store_mode = fdata->store_type;
  key_meta_data->cipher = fdata->cipher_type;
  key_meta_data->hash = fdata->hash_type;

  if(fdata->hash_type == 1){
    key_meta_data->digest_len =32;
  }else{
    key_meta_data->digest_len =64;
  }
  //第一个key 主备store
  key_meta_data->keydata_len = sizeof(data1);
  key_meta_data->keyid = key_ser;
  memcpy(key_meta_data->payload, data1, sizeof(data1));
  ret = hb_st_file_store(mainpath, key_meta_data, NULL);
  EXPECT_EQ(ret, 0);
  //第二个key 非备份store
  key_meta_data->keydata_len = sizeof(data2);
  key_meta_data->keyid = key_id;
  EXPECT_EQ(hb_st_key_deinit(), 0);
  EXPECT_EQ(hb_st_key_init(mainpath,NULL),0);
  memcpy(key_meta_data->payload, data2, sizeof(data2));
  ret = hb_st_file_store(mainpath, key_meta_data, NULL);
  EXPECT_EQ(hb_st_key_deinit(), 0);
  EXPECT_EQ(hb_st_key_init(mainpath,backpath),0);
  EXPECT_EQ(ret, 0);
  //如果用第二个key解密第二个主文件，那么是第二个文件的内容
  //如果用第一个key解密第二个主文件，解密失败，会去解密备份文件，解密成功会将主文件回滚成备份文件
  if(fdata->load){ //做检查，主数据是覆盖后的数据
    key_meta_data->keydata_len = sizeof(data2);
    key_meta_data->keyid = key_id;
    ret = hb_st_file_load(mainpath, key_meta_data, &loadbuf);
    EXPECT_EQ(ret, 0);
    EXPECT_EQ(memcmp(data2,((hb_key_meta_data *)loadbuf)->payload,sizeof(data2)),0);
  }else{
    key_meta_data->keydata_len = sizeof(data1);
    key_meta_data->keyid = key_ser;
    //解密主加密数据失败，去解密备份加密数据，成功后会把主加密数据用备份数据覆盖
    test_info(TAG,"file load");
    ret = hb_st_file_load(mainpath, key_meta_data, &loadbuf);
    EXPECT_EQ(ret, 0);
    EXPECT_EQ(memcmp(data1,((hb_key_meta_data *)loadbuf)->payload,sizeof(data1)),0);
    
    //删除备份数据,再次解密主数据，如果成功，表明主数据已经回滚了
    EXPECT_EQ(hb_st_key_deinit(), 0);
    test_info(TAG,"deinit ok");
    EXPECT_EQ(hb_st_key_init(NULL,backpath), 0);
    test_info(TAG,"init back ok");
    EXPECT_EQ(hb_st_data_delete(backpath,key_meta_data),0);
    test_info(TAG,"delete back data ok");

    EXPECT_EQ(hb_st_key_deinit(), 0);
    EXPECT_EQ(hb_st_key_init(mainpath,NULL), 0);
    ret = hb_st_file_load(mainpath, key_meta_data, &loadbuf);
    EXPECT_EQ(ret, 0);
    EXPECT_EQ(memcmp(data1,((hb_key_meta_data *)loadbuf)->payload,sizeof(data1)),0);
  }
  EXPECT_EQ(0,hb_st_key_clear_all());
  EXPECT_EQ(hb_st_key_deinit(), 0);
  if (key_meta_data){
    free_hbmem(tmp_buf);
  }
}
//测试 密钥的回滚,原理：先主备 key store密钥，再使用file store非备份数据到主路径，此时主key被加密信息覆盖
//检查：此时使用info read会读失败，因为不是key，然后用import接口导入key，主路径导入失败，会导入备路径key
//导入成功后，备key 回滚 主路径key，再次info read主备key 可以读取且信息一致，表示回滚
void KeyRollback_test(void* arg){
  filedata *fdata = (filedata*)arg;
  key_serial_t key_ser, key_id;
  hb_mem_common_buf_t tmp_buf, data_buf;
  size_t serpublen = 0;
  char ser_pubkey_pub_data[2048];
  int64_t ret;
  hb_key_meta_data *key_meta_data, *meta_data;
  EXPECT_EQ(hb_st_key_init(mainpath,backpath),0);
  EXPECT_EQ(0,hb_st_key_clear_all());
  serpublen = read_file_data(key_info_map[fdata->index].rawkey, ser_pubkey_pub_data, 4096);
  EXPECT_GT(serpublen, (size_t)0);
  test_info(TAG,"publen:%ld",serpublen);

  tmp_buf = malloc_hbmem(sizeof(hb_key_meta_data) + serpublen);
  key_meta_data = (hb_key_meta_data*)tmp_buf.virt_addr;
  EXPECT_NE(nullptr, key_meta_data);
  memset(key_meta_data, 0, sizeof(hb_key_meta_data) + serpublen);
    
  key_meta_data->version	   = 0xbadbeef;
  key_meta_data->key_src	   = 0;
  key_meta_data->export_type = 0;
  key_meta_data->key_st_type = 0b0;/*明文，需要一级公钥验签bit4 = 1 0b10000 */
  key_meta_data->key_type    = key_info_map[fdata->index].keytype; //TEE_TYPE_RSA_PUBLIC_KEY
  key_meta_data->keysize	   = key_info_map[fdata->index].keysize; //2048
  key_meta_data->keydata_len = serpublen;
  memcpy(key_meta_data->payload, ser_pubkey_pub_data, serpublen);
  //主备存储
  test_info(TAG,"key store");
  ret = hb_st_key_store(mainpath, key_meta_data);
	EXPECT_EQ(ret, 0);

  key_ser = hb_st_key_import(mainpath, NULL);
  test_info(TAG,"hb_st_key_import,key:%ld",key_ser);
  EXPECT_GT(key_ser, 0);
  //加解密
  data_buf = malloc_hbmem(sizeof(hb_key_meta_data) + sizeof(default_data));
  meta_data = (hb_key_meta_data*)data_buf.virt_addr;
  memset(meta_data, 0, sizeof(hb_key_meta_data) + sizeof(default_data));
  EXPECT_NE(nullptr, meta_data);

  meta_data->keyid = key_ser;
  meta_data->store_mode = fdata->store_type;
  meta_data->cipher = fdata->cipher_type;
  meta_data->hash = fdata->hash_type;
  meta_data->keydata_len = sizeof(default_data);
  
  if(fdata->hash_type == 1){
    meta_data->digest_len =32;
  }else{
    meta_data->digest_len =64;
  }
  memcpy(meta_data->payload, default_data, sizeof(default_data));
  //非备份存储加密信息，覆盖了主路径key
  EXPECT_EQ(hb_st_key_deinit(), 0);
  EXPECT_EQ(hb_st_key_init(mainpath,NULL),0);
  test_info(TAG,"file store");
  ret = hb_st_file_store(mainpath, meta_data, NULL);
  EXPECT_EQ(ret, 0);
  //这个时候info read主路径的key 会失败，因为不是key
  hb_key_meta_data Meta_data = {0};
  if(fdata->store_type){
      Meta_data.store_mode = 1;
  }
  test_info(TAG,"key info read main");
  //现在是非备份状态，如果主读失败，不会去读backpath，不会回滚，证明是数据覆盖了
  ret = hb_st_key_info_read(mainpath, &Meta_data);
  EXPECT_NE(ret, 0);

  //再次主备，导入，为了找备key
  EXPECT_EQ(hb_st_key_deinit(), 0);
  EXPECT_EQ(hb_st_key_init(mainpath,backpath),0);
  //导入主key，预期失败，然后去导入备key，预期成功且回滚
  test_info(TAG,"key import");
  key_id = hb_st_key_import(mainpath, NULL);
  EXPECT_GT(key_id, 0);

  hb_key_meta_data meta_data_main = {0};
  hb_key_meta_data meta_data_back = {0};
  if(fdata->store_type){
      meta_data_main.store_mode = 1;
      meta_data_back.store_mode = 1;
  }
  //如果可以读主，表明不是加密数据了，主已经被修改成key了
  EXPECT_EQ(hb_st_key_deinit(), 0);
  EXPECT_EQ(hb_st_key_init(mainpath,NULL),0);
  test_info(TAG,"key info read main");
  ret = hb_st_key_info_read(mainpath, &meta_data_main);
  EXPECT_EQ(ret, 0);
  //只读备份key，检查主备是否一致，一致表明，回滚一致
  EXPECT_EQ(hb_st_key_deinit(), 0);
  EXPECT_EQ(hb_st_key_init(NULL,backpath),0);
  test_info(TAG,"key info read back");
  ret = hb_st_key_info_read(backpath, &meta_data_back);
  EXPECT_EQ(ret, 0);
  EXPECT_EQ(memcmp(&meta_data_main, &meta_data_back, sizeof(hb_key_meta_data)), 0);
  EXPECT_EQ(0,hb_st_key_clear_all());
  EXPECT_EQ(hb_st_key_deinit(), 0);
  if (key_meta_data){
    free_hbmem(tmp_buf);
  }
  if (meta_data){
    free_hbmem(data_buf);
  }
}

void Exception_test(void* arg){
  filedata *fdata = (filedata*)arg;
  hb_mem_common_buf_t tmp_buf;
  key_serial_t key_ser, key_id;
  hb_key_meta_data *key_meta_data;
  unsigned char *loadbuf = NULL;
  char data1[10] = "123456789";
  char data2[7] = "abcdef";
  int64_t ret;
  int pload_len = strlen(key_info_map[fdata->index].newkey);

  key_ser = hb_st_key_add("secure-key", keydesc1, key_info_map[fdata->index].newkey, 
                            pload_len, KEY_SPEC_USER_KEYRING);
  key_id = hb_st_key_add("secure-key", keydesc2, key_info_map[fdata->index].newkey, 
                            pload_len, KEY_SPEC_USER_KEYRING);
  test_info(TAG,"key1:%ld,key2:%ld",key_ser,key_id);
  EXPECT_EQ(hb_st_key_init(mainpath,backpath),0);

  //加解密
  tmp_buf = malloc_hbmem(sizeof(hb_key_meta_data) + sizeof(data1));
  key_meta_data = (hb_key_meta_data*)tmp_buf.virt_addr;
  memset(key_meta_data, 0, sizeof(hb_key_meta_data) + sizeof(data1));
  EXPECT_NE(nullptr, key_meta_data);

  key_meta_data->store_mode = fdata->store_type;
  key_meta_data->cipher = fdata->cipher_type;
  key_meta_data->hash = fdata->hash_type;

  if(fdata->hash_type == 1){
    key_meta_data->digest_len =32;
  }else{
    key_meta_data->digest_len =64;
  }
  //第一个key 主备store 加密信息 123456789 123456789
  key_meta_data->keydata_len = sizeof(data1);
  key_meta_data->keyid = key_ser;
  memcpy(key_meta_data->payload, data1, sizeof(data1));
  ret = hb_st_file_store(mainpath, key_meta_data, NULL);
  EXPECT_EQ(ret, 0);
  if(fdata->delbackdata){
    //第二个key 非备份,store只覆盖主数据abcdef，让key1加密的主数据异常，主备数据最新为abcdef 123456789
    EXPECT_EQ(hb_st_key_deinit(), 0);
    EXPECT_EQ(hb_st_key_init(mainpath,NULL), 0);
    key_meta_data->keydata_len = sizeof(data2);
    key_meta_data->keyid = key_id;
    memcpy(key_meta_data->payload, data2, sizeof(data2));
    ret = hb_st_file_store(mainpath, key_meta_data, NULL);
    EXPECT_EQ(ret, 0);
    //删除备份数据，再用第一个key解密，因为第一个key只加密了123456789 ，所以解密主数据失败
    //再去解密备份数据，备份数据被删除了，解密失败

    EXPECT_EQ(hb_st_key_deinit(), 0);
    test_info(TAG,"deinit ok");
    EXPECT_EQ(hb_st_key_init(NULL,backpath), 0);
    test_info(TAG,"init back ok");
    EXPECT_EQ(hb_st_data_delete(backpath,key_meta_data),0);
    test_info(TAG,"delete back data ok");
    //需要再次主备
    EXPECT_EQ(hb_st_key_deinit(), 0);
    EXPECT_EQ(hb_st_key_init(mainpath,backpath), 0);
  }else{
    //第二个key 主备store 覆盖第一个key的加密信息，主备都异常
    key_meta_data->keydata_len = sizeof(data2);
    key_meta_data->keyid = key_id;
    memcpy(key_meta_data->payload, data2, sizeof(data2));
    ret = hb_st_file_store(mainpath, key_meta_data, NULL);
    EXPECT_EQ(ret, 0);
  }
  //如果用第一个key解密第覆盖后的文件，解密失败
  key_meta_data->keydata_len = sizeof(data1);
  key_meta_data->keyid = key_ser;
  ret = hb_st_file_load(mainpath, key_meta_data, &loadbuf);
  EXPECT_NE(ret, 0);  
  //用第二个key解密覆盖后的文件，解密成功
  key_meta_data->keydata_len = sizeof(data2);
  key_meta_data->keyid = key_id;
  ret = hb_st_file_load(mainpath, key_meta_data, &loadbuf);
  EXPECT_EQ(ret, 0);  
  EXPECT_EQ(memcmp(data2,((hb_key_meta_data *)loadbuf)->payload,sizeof(data2)),0);

  EXPECT_EQ(0,hb_st_key_clear_all());
  EXPECT_EQ(hb_st_key_deinit(), 0);
  if (key_meta_data){
    free_hbmem(tmp_buf);
  }
}


void Rollback_write_test(void* arg){
  filedata *fdata = (filedata*)arg;
  hb_mem_common_buf_t tmp_buf, data_buf, data_buf2;
  tmp_buf.virt_addr = NULL; data_buf.virt_addr = NULL;
  data_buf2.virt_addr = NULL; 
  key_serial_t key_ser;
  hb_key_meta_data *key_meta_data;
  unsigned char* src_data = NULL;
  unsigned char* src_data2 = NULL;
  unsigned char *loadbuf = NULL;
  int64_t ret;
  int pload_len = strlen(key_info_map[fdata->index].newkey);
  key_ser = hb_st_key_add("secure-key", keydesc1, key_info_map[fdata->index].newkey, 
                            pload_len, KEY_SPEC_USER_KEYRING);
  EXPECT_GT(key_ser,0);
  test_info(TAG,"keyid:%ld",key_ser);
  EXPECT_EQ(hb_st_key_init(mainpath,backpath),0);
  //加解密
  tmp_buf = malloc_hbmem(sizeof(hb_key_meta_data) + fdata->data_len*2);
  key_meta_data = (hb_key_meta_data*)tmp_buf.virt_addr;
  EXPECT_NE(nullptr, key_meta_data);
  memset(key_meta_data, 0, sizeof(hb_key_meta_data) + fdata->data_len*2);

  data_buf = malloc_hbmem(fdata->data_len);
  src_data = (unsigned char*)data_buf.virt_addr;
  EXPECT_NE(nullptr, src_data);
  memset(src_data, 0, fdata->data_len);
  EXPECT_EQ(0, hb_get_hwrng((char *)src_data, fdata->data_len));
  
  data_buf2 = malloc_hbmem(fdata->data_len*2);
  src_data2 = (unsigned char*)data_buf2.virt_addr;
  EXPECT_NE(nullptr, src_data2);
  memset(src_data2, 0, fdata->data_len*2);
  EXPECT_EQ(0, hb_get_hwrng((char *)src_data2, fdata->data_len*2));

  key_meta_data->store_mode = fdata->store_type;
  key_meta_data->cipher = fdata->cipher_type;
  key_meta_data->hash = fdata->hash_type;

  if(fdata->hash_type == 1){
    key_meta_data->digest_len =32;
  }else{
    key_meta_data->digest_len =64;
  }
  //先主备store第一份数据
  key_meta_data->keydata_len = fdata->data_len;
  key_meta_data->keyid = key_ser;
  memcpy(key_meta_data->payload, src_data, fdata->data_len);
  test_info(TAG,"store first data");
  ret = hb_st_file_store(mainpath, key_meta_data, NULL);
  EXPECT_EQ(ret,0);

  //再主备store 大数据失败,会回滚成原数据
  memset(key_meta_data->payload, 0, fdata->data_len);
  key_meta_data->keydata_len = fdata->data_len*2;
  memcpy(key_meta_data->payload, src_data2, fdata->data_len*2);
  test_info(TAG,"store big data");
  ret = hb_st_file_store(mainpath, key_meta_data, NULL);
  if (ret!=0){
    test_info(TAG,"store big data fail, rollback data");
  }
  EXPECT_NE(ret,0);
  //解密主路径,实际解密的是原数据
  ret = hb_st_file_load(mainpath, key_meta_data, &loadbuf);
  EXPECT_EQ(ret, 0);
  EXPECT_EQ(memcmp(src_data,((hb_key_meta_data *)loadbuf)->payload,fdata->data_len),0);
  test_info(TAG,"delete data");
  EXPECT_EQ(hb_st_data_delete(mainpath,key_meta_data),0);
  EXPECT_EQ(0,hb_st_key_clear_all());
  EXPECT_EQ(hb_st_key_deinit(), 0);
  if (tmp_buf.virt_addr){
    free_hbmem(tmp_buf);
    tmp_buf.virt_addr = NULL;
  }
  if (data_buf.virt_addr){
    free_hbmem(data_buf);
    data_buf.virt_addr = NULL;
  }
  if (data_buf2.virt_addr){
    free_hbmem(data_buf2);
    data_buf2.virt_addr = NULL;
  }
}