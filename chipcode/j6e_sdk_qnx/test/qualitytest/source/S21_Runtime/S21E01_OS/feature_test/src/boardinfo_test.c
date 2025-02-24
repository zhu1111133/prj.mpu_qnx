#include <getopt.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include "boardinfo.h"

char *hb_key=NULL;

void print_usage(const char *prog){
  printf("Usage: %s \n", prog);
  puts(
    "-k --hb_key\n"
    );
}

void parse_opts(int argc, char *argv[]){
  while (1) {
    static const char short_options[] = "k:";
    static const struct option long_options[] = {
        {"hb_key",1,0,'k'},
        {NULL,0,0,0},
    };
    int cmd_ret;
    cmd_ret = getopt_long(argc, argv, short_options, long_options, NULL);
    if (cmd_ret == -1)
      break;
      switch (cmd_ret) {
        case 'k': hb_key = optarg;break;
        default: print_usage(argv[0]);break;
      }
  }
}

int main(int argc, char *argv[]) {
  parse_opts(argc, argv);
  int32_t ret;
  char buf[1024];

  ret = hb_get_boardinfo(hb_key, buf, 1024);
  if (ret) {
    printf("hb_get_boardinfo failed, ret:%d\n", ret);
  }
  else {
    printf("%s\n", buf);
  }
}