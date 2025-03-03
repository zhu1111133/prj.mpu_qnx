#include "gtest/gtest.h"
#include <getopt.h>
#include <iostream>
#include <stdint.h>

#include "com_crypto.h"

using namespace std;
int key_type;
int key_size;
char *key_desc;
char *pubkey_path;
char *privkey_path;
char *file_name;
int data_len;
char *aes_mode;
char *algo_name;

void print_usage(const char *prog) {
  printf("Usage: %s \n", prog);
  puts("  -a --key_type             e.g. 716(NID_secp521r1)\n"      // 算法类型
       "  -b --key_size             e.g. 2048\n"                    // 密钥长度
       "  -c --key_desc             e.g. rsa-v1.5_sha256\n"         // 导入密钥的description
       "  -d --pubkey_path          e.g. ./rsa_2048_pubkey.pem\n"   // 公钥路径和名字，用于非对称算法密钥导入
       "  -e --privkey_path         e.g. ./rsa_2048_privkey.pem\n"  // 私钥路径和名字，用于非对称算法密钥导入
       "  -f --file_name            e.g. ./data.txt\n"              // data的名字路径
       "  -g --data_len             e.g. 16384\n"                   // 测试data的长度
       "  -h --aes_mode             e.g. ecb,cbc,xts\n"            // 加解密模式, 局限于armce测试
       "  -i --algo_name            e.g. sha256\n"                  // 算法名称, 局限于armce测试
       ); 
}

void parse_opts(int argc, char *argv[]) {
  while (1) {
    static const char short_options[] = "a:b:c:d:e:f:g:h:i:";
    static const struct option long_options[] = {
        {"key_type", 1, 0, 'a'},
        {"key_size", 1, 0, 'b'},
        {"key_desc", 1, 0, 'c'},
        {"pubkey_path", 1, 0, 'd'},
        {"privkey_path", 1, 0, 'e'},
        {"file_name", 1, 0, 'f'},
        {"data_len", 1, 0, 'g'},
        {"aes_mode", 1, 0, 'h'},
        {"algo_name", 1, 0, 'i'},
        {NULL, 0, 0, 0},
    };

    int cmd_ret;

    cmd_ret = getopt_long(argc, argv, short_options, long_options, NULL);

    if (cmd_ret == -1)
      break;

    switch (cmd_ret) {
    case 'a':
      key_type = atoi(optarg);
      printf("key_type = %u\n", key_type);
      break;
    case 'b':
      key_size = atoi(optarg);
      printf("key_size = %u\n", key_size);
      break;
    case 'c':
      key_desc = optarg;
      printf("key_desc = %s\n", key_desc);
      break;
    case 'd':
      pubkey_path = optarg;
      printf("pubkey_path = %s\n", pubkey_path);
      break;
    case 'e':
      privkey_path = optarg;
      printf("privkey_path = %s\n", privkey_path);
      break;
    case 'f':
      file_name = optarg;
      printf("file_name = %s\n", file_name);
      break;
    case 'g':
      data_len = atoi(optarg);
      printf("data_len = %u\n", data_len);
      break;
    case 'h':
      aes_mode = optarg;
      printf("aes_mode = %s\n", aes_mode);
      break;
    case 'i':
      algo_name = optarg;
      printf("algo_name = %s\n", algo_name);
      break;

    }
  }
}

int main(int argc, char *argv[]) {
  parse_opts(argc, argv);
  if (argc < 2) {
    print_usage(argv[0]);
    exit(1);
  }
  testing::GTEST_FLAG(output) = "xml:";
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
