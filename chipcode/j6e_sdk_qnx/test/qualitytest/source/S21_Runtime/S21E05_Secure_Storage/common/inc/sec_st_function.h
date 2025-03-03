#ifndef __SEC_ST_FUNCTION_H__
#define __SEC_ST_FUNCTION_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "hb_crypto.h"
#include "common_log.h"
#include "common_mem.h"
#include "hb_st_persistency.h"
#include "hb_st_key_manager.h"
#include "sec_st_common.h"

#define hex_asc_lo(x)	hex_asc[((x) & 0x0f)]
#define hex_asc_hi(x)	hex_asc[((x) & 0xf0) >> 4]
const char hex_asc[] = "0123456789abcdef";

typedef struct {
  //bool enc_flag;  // 0-解密， 1-加密
  // 0-加密后存储或从文件中解密读取，1-只加密不存储或从buffer中解密
  bool path_flag;
  // 1-再次解密读取
  bool redec_flag;
  int path_index;
  int cipher_type;
  int hash_type;
  int store_type;
  bool restart_server;  // 重启hb_st_server
  bool del_full;        // 0-del_data, 1-del_data_full
  bool data_source;  // 0-default_data, 1-random data
  int data_len;
  bool redel_flag; //反复delete data
  bool register_key; //1-用户key注册，0-默认key注册
  bool destorykey;
  bool registerloop;
  bool redec_after_delete;
  bool encrypt;
  bool decrypt;
  bool userkey;
  int loop;
  int index; //map index
} persist_params;

typedef struct {
  int store_mode;
  bool desc;
  bool keyread;
  bool pubkeyread;
  bool specread;
  bool keyinfo;
  bool keydel;
  bool datadel;
  bool back;
  bool demkey;
  bool debkey;
  bool path_import;
  bool errdata;
  bool reimport;
  bool reinvalite;
  bool rekeydel;
  bool redatadel;
  bool samestore;
  int loop;
  int index; //使用map中的哪一个
} key_data;

typedef struct {
  bool import;
  bool noinit;
  bool back;
  bool desc;
  bool encfail;
  bool decfail;
  bool largedata;
  bool deldata;
  bool delmaindata;
  bool delbackdata;
  bool store;
  bool storekey;
  bool load;
  bool power;
  bool powerkey;
  bool nostore;
  bool randomdata;
  bool bigdata;
  int storeloop;
  int loadloop;
  int cipher_type;
  int hash_type;
  int store_type;
  int data_len;
  int index;
}filedata;


typedef struct {
  bool importkey;
  bool desc;
  bool skeyread;
  bool update;
  bool pubkey;
  bool store;
  bool deldata;
  bool spec_read;
  bool search;
  bool inforead;
  bool filetest;
  bool clearall;
  bool rekeyread;
  bool restore;
  bool reinforead;
  bool descname;
  bool multi;
  int loop;
  int storetype;
  int index;
  int ciphertype;
  int hashtype;
}stability_data;
/*封装*/
void store_key_after_add(hb_key_meta_data* key_meta_data, unsigned char* buffer, 
                        size_t keylen, int index, int storetype, 
                        char* name, uint32_t keytype);
/*...*/
char *hex_byte_pack(char *buf, char byte);
char *bin2hex(char *dst, const void *src, size_t count);
char binhex(unsigned char i);
int64_t GenkeyTest(hb_st_key_type_test key_type_test);
int64_t sm9GenkeyTest(bool search);
size_t read_file_data(const char* filepath,
                             char* buffer,
                             size_t buflen);
void test_persist_data(void* arg);
void test_persist_write_read(void* arg);
void test_key_management(void* arg);
void test_file_store_load(void* arg);
void Powerdown_test(void* arg);
void Stability_test(void* arg);
void store_load_test(void* arg);
void show_key(int len,bool restart);
void Rollback_test(void* arg);
void KeyRollback_test(void* arg);
void Exception_test(void* arg);
void Rollback_write_test(void* arg);
void thread_store_read_import_01010();
void thread_store_read_import_00010();
void thread_store_read_import_00100(hb_st_key_type_test key_type_test);
void thread_store_read_import_00000(hb_st_key_type_test key_type_test);
void thread_store_read_import_00001(hb_st_key_type_test key_type_test);
void thread_store_read_import_10000();
void thread_store_read_import_kek();
void test_managekey(void* arg);
void keyupdate_compare(key_serial_t key_id, unsigned char* buffer, int buflen, 
                          key_serial_t key_ser, unsigned char* buffernew, 
                          hb_mem_common_buf_t updata_buf, char* update_pload, bool check);
extern int len[8];
extern unsigned char default_data[100];
extern char map_file_path[][128];
extern hb_st_key_info_test key_info_map[];

#ifdef __cplusplus
}
#endif /* End of the 'extern "C"' block */
#endif /* SEC_ST_FUNCTION_H */