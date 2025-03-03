#include <gtest/gtest.h>
#include "sec_st_function.h"

#ifdef TAG
#undef TAG
#endif

#define TAG "sec_st_common"

char *hex_byte_pack(char *buf, char byte){
	*buf++ = hex_asc_hi(byte);
	*buf++ = hex_asc_lo(byte);
	return buf;
}
char *bin2hex(char *dst, const void *src, size_t count){
	const unsigned char *_src = (unsigned char *)src;
    char *start_dst = dst;
	while (count--)
		start_dst = hex_byte_pack(start_dst, *_src++);
	return start_dst;
}
char binhex(unsigned char i) {
  if (i < 10){
    return '0' + i;
  }else{
    return 'a' + i - 10;
  }
}

/*
 * @brief read file data.
 * @param [in] const char *filepath,char *buffer, size_t buflen
 * @param [out] char buffer
 */
size_t read_file_data(const char* filepath,
                             char* buffer,
                             size_t buflen) {
  FILE* fp = NULL;
  size_t ret;

  fp = fopen(filepath, "r");
  if (fp == NULL){
    test_err(TAG, "open file failed!");
    return 0;
  }
  ret = fread(buffer, 1, buflen, fp);
  if (ferror(fp)) {  
    // 读取过程中发生错误  
    test_err(TAG, "read file failed!");  
    fclose(fp);  
    return 0;  
  } 
  fclose(fp);
  return ret;
}

int64_t GenkeyTest(hb_st_key_type_test key_type_test){
    int64_t key_ser;
    char *pload = key_info_map[key_type_test].newkey;
    int pload_len = strlen(pload);
    test_info(TAG, "keypath:%s", key_info_map[key_type_test].rawkey);
    /* 生成密钥 */
    key_ser = hb_st_key_add("secure-key", keydesc1, pload, pload_len, -4);
    EXPECT_GT(key_ser, 0);
    return key_ser;
}

int64_t sm9GenkeyTest(bool search){
  key_serial_t key_ser, masterkey_id;
  uint8_t id[] = {0x95, 0x95, 0x68, 0x09};
  size_t id_len = sizeof(id);
  char pload[100] = {0};
  char desmain[6];
  char des[5];
  EXPECT_EQ(0, hb_get_hwrng(desmain, sizeof(desmain)));
  if (desmain[0] == '\0'){
    test_info(TAG, "desmain:%s", desmain);
    strcpy(desmain,"master");
  }
  if (!search){
    EXPECT_EQ(0, hb_get_hwrng(des, sizeof(des)));
    if (des[0] == '\0'){
      test_info(TAG, "des:%s", des);
      strcpy(des,"test");
    }
  }
  masterkey_id = hb_st_key_add("secure-key", desmain, "new 256 keytype=0xA100004b", 
                                      strlen("new 256 keytype=0xA100004b"), -4);
  snprintf(pload, 100, "%s%s0x%lx%s0x%lx%s0x%x", "new 256 keytype=0xA100004d"," masterkeyid=", 
                        masterkey_id, " idaddr=", (int64_t)&id[0], " idsize=", (uint32_t)id_len);
  int pload_len = strlen(pload);
  if (search){
    key_ser = hb_st_key_add("secure-key", keydesc2, pload, pload_len, -4);
  }else {
    key_ser = hb_st_key_add("secure-key", des, pload, pload_len, -4);
  }
  test_info(TAG, "masterkey_id:%ld", masterkey_id);
  test_info(TAG, "key_ser:%ld", key_ser);
  EXPECT_GT(key_ser, 0);
  EXPECT_EQ(hb_st_key_invalidate(masterkey_id),0);
  return key_ser;
}

//封装接口
/*使用add 导入key，存储此key 需要申请的内存*/
void store_key_after_add(hb_key_meta_data* key_meta_data, unsigned char* buffer, 
                        size_t keylen, int index, int storetype, 
                        char* name, uint32_t keytype) {

  key_meta_data->version = 0xbadbeef;
  key_meta_data->key_src = 0;
  key_meta_data->export_type = 0;
  key_meta_data->key_st_type = keytype;
  key_meta_data->key_type = key_info_map[index].keytype;
  key_meta_data->keysize = key_info_map[index].keysize;
  key_meta_data->keydata_len = keylen;
  key_meta_data->digest_len = 0;
  key_meta_data->store_mode = storetype;
  memcpy(key_meta_data->payload, buffer, keylen);

  test_info(TAG,"key store");
  test_info(TAG,"keylen:%ld,key_st_type:%d",keylen,key_meta_data->key_st_type);
  EXPECT_EQ(hb_st_key_store(name, key_meta_data), 0);
}
/*show key*/
void show_key(int len,bool restart){
  struct hobot_km_base_info key_list[len];
  uint32_t key_list_size = sizeof(key_list);
  int max_index,i;
  int64_t ret;
  test_info(TAG,"key_list_size %d", key_list_size);
  ret = hb_st_key_show(key_list, &key_list_size);
  if (ret != 0) {
      test_err(TAG,"key_list_size %d", key_list_size);
  }
  ASSERT_EQ(ret, 0);
  max_index = key_list_size / sizeof(struct hobot_km_base_info);
  for (i = 0; i < max_index; i++) {
      test_info(TAG,"key_id %ld,desc_str %s,key_size %d,key_type %x,curve_type %x", key_list[i].key_id,key_list[i].desc_str,
                                                               key_list[i].key_size,key_list[i].key_type,key_list[i].curve_type);
  }
  if(restart){
    test_info(TAG,"restart server");
    ret = system(
        "pgrep  hb_st_server | xargs -I ""'{}' kill -9 '{}'");
    EXPECT_EQ(ret, 0);
    usleep(5 * 1000000);
    struct hobot_km_base_info key_list2[len];
    uint32_t key_list_size2 = sizeof(key_list2);
    ret = hb_st_key_show(key_list2, &key_list_size2);
    if (ret != 0) {
        test_err(TAG,"key_list_size2 %d", key_list_size2);
    }
    for (i = 0; i < max_index; i++) {
      test_info(TAG,"key_id2 %ld,desc_str2 %s,key_size2 %d,key_type2 %x,curve_type2 %x", key_list2[i].key_id,key_list2[i].desc_str,
                                                               key_list2[i].key_size,key_list2[i].key_type,key_list2[i].curve_type);
    }
    ASSERT_EQ(ret, 0);
    max_index = key_list_size2 / sizeof(struct hobot_km_base_info);
    for (int j = 0; j < max_index; j++){
      EXPECT_EQ(key_list[j].key_id,key_list2[j].key_id);
    }
  }
}

void keyupdate_compare(key_serial_t key_id, unsigned char* buffer, int buflen, 
                          key_serial_t key_ser, unsigned char* buffernew, 
                          hb_mem_common_buf_t updata_buf, char* update_pload,bool check){
  int64_t ret;
  //读取需要被更新的key信息
  ret = hb_st_skey_read(key_id, (char *)buffer, buflen);
  test_info(TAG, "key id len:%ld", ret);
  EXPECT_GT(ret, 0);
  //读取新增的key的信息
  ret = hb_st_skey_read(key_ser, (char *)buffernew, buflen);
  test_info(TAG, "key ser len:%ld", ret);
  EXPECT_GT(ret, 0);
  //这两个key信息不同
  EXPECT_NE(memcmp(buffer, buffernew, ret), 0);
  //申请更新的buffer
  updata_buf = malloc_hbmem(ret*2+8);
  update_pload = (char*)updata_buf.virt_addr;
  EXPECT_NE(nullptr, update_pload);
  memset(update_pload, 0, ret*2+8);
  //用新增的key的信息更新 
  memcpy(update_pload, "update ", strlen("update "));
  for (int i = 0; i < ret; ++i) {
      *(update_pload + strlen("update ") + 2 * i) = binhex(buffernew[i] / 16);
      *(update_pload + strlen("update ") + 2 * i + 1) = binhex(buffernew[i] % 16);
  }
  test_info(TAG,"key update:%s",update_pload);
  ret = hb_st_key_update(key_id, update_pload, strlen(update_pload));
  EXPECT_EQ(ret, 0);
  //此时再次读keyid，信息应该和keynew的信息一致
  ret = hb_st_skey_read(key_id, (char *)buffer, buflen);
  test_info(TAG, "update key id len:%ld", ret);
  EXPECT_GT(ret, 0);
  //更新后的两个key信息应该相同
  if (check){
    EXPECT_EQ(memcmp(buffer, buffernew, ret), 0);
  }
  //new
  if(updata_buf.virt_addr){
    free_hbmem(updata_buf);
    updata_buf.virt_addr = NULL;
  }
}

