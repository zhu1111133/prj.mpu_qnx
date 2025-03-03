#include "gtest/gtest.h"
#include <getopt.h>
#include <iostream>
#include <stdint.h>
#include "sec_st_common.h"
using namespace std;
int pathindex;
int storetype;
int data_len;
int loop_time;
int ciphertype;
int hashtype;
int key_st_type;
char *desc_name;
char *keydesc1;
char *keydesc2;
void print_usage(const char *prog) {
    printf("Usage: %s \n", prog);
    puts("  -a --pathindex             e.g. map_file_path[0]\n");
    puts("  -b --storetype             e.g. 0:rpmb 1:REE fs\n");
    puts("  -c --data_len              e.g. 20M\n");
    puts("  -d --loop_time              e.g. 100\n");
    puts("  -e --desc_name              e.g. testkey\n");
    puts("  -f --ciphertype              e.g. 0~8\n");
    puts("  -g --hashtype              e.g. 1 or 2\n");
    puts("  -h --keydesc1              e.g. add key1 name\n");
    puts("  -i --keydesc2              e.g. add key2 name\n");
    puts("  -j --key_st_type             e.g. key_st_type [0,31]\n");
}

void parse_opts(int argc, char *argv[]) {
    while (1) {
        static const char short_options[] = "a:b:c:d:e:f:g:h:i:j:";
        static const struct option long_options[] = {
            {"pathindex", 1, 0, 'a'},
            {"storetype", 1, 0, 'b'},
            {"data_len", 1, 0, 'c'},
            {"loop_time", 1, 0, 'd'},
            {"desc_name", 1, 0, 'e'},
            {"ciphertype", 1, 0, 'f'},
            {"hashtype", 1, 0, 'g'},
            {"keydesc1", 1, 0, 'h'},
            {"keydesc2", 1, 0, 'i'},
            {"key_st_type", 1, 0, 'j'},
            {NULL, 0, 0, 0},
        };

        int cmd_ret;
        cmd_ret = getopt_long(argc, argv, short_options, long_options, NULL);
        if (cmd_ret == -1)
            break;
        switch (cmd_ret) {
            case 'a':
                pathindex = atoi(optarg);
                printf("pathindex = %d\n", pathindex);
                break;
            case 'b':
                storetype = atoi(optarg);
                printf("storetype = %d\n", storetype);
                break;
            case 'c':
                data_len = atoi(optarg);
                printf("data_len = %d\n", data_len);
                break;
            case 'd':
                loop_time = atoi(optarg);
                printf("loop_time = %d\n", loop_time);
                break;
            case 'e':
                desc_name = optarg;
                printf("desc_name = %s\n", desc_name);
                break;
            case 'f':
                ciphertype = atoi(optarg);
                printf("ciphertype = %d\n", ciphertype);
                break;
            case 'g':
                hashtype = atoi(optarg);
                printf("hashtype = %d\n", hashtype);
                break;
            case 'h':
                keydesc1 = optarg;
                printf("keydesc1 = %s\n", keydesc1);
                break;
            case 'i':
                keydesc2 = optarg;
                printf("keydesc2 = %s\n", keydesc2);
                break;
            case 'j':
                key_st_type = atoi(optarg);
                printf("key_st_type = %d\n", key_st_type);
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
    //testing::GTEST_FLAG(output) = "xml:";
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
 }
