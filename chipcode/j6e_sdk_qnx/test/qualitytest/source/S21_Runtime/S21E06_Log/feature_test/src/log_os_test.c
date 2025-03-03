#include <limits.h>
#include <stdint.h>
#include <float.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>
#include <logging.h>

void test_all_without_tag()
{
  char c='a';
  char* p=&c;
  char* str="Hello World";
  pr_verbose("func:test_pr_verbose %d %d %u %d %d %d %u %d %d %d %u %d %d %d %u %d %f %e %f %e %ld %ld %lu %d %c %p %s\n",
    INT_MAX,INT_MIN,UINT_MAX,0,
    INT8_MAX,INT8_MIN,UINT8_MAX,0,
    INT16_MAX,INT16_MIN,UINT16_MAX,0,
    INT32_MAX,INT32_MIN,UINT32_MAX,0,
    FLT_MAX,FLT_MIN,DBL_MAX,DBL_MIN,
    INT64_MAX,INT64_MIN,UINT64_MAX,0,
    c,p,str);
  pr_debug("func:test_pr_debug %d %d %u %d %d %d %u %d %d %d %u %d %d %d %u %d %f %e %f %e %ld %ld %lu %d %c %p %s\n",
    INT_MAX,INT_MIN,UINT_MAX,0,
    INT8_MAX,INT8_MIN,UINT8_MAX,0,
    INT16_MAX,INT16_MIN,UINT16_MAX,0,
    INT32_MAX,INT32_MIN,UINT32_MAX,0,
    FLT_MAX,FLT_MIN,DBL_MAX,DBL_MIN,
    INT64_MAX,INT64_MIN,UINT64_MAX,0,
    c,p,str);
  pr_info("func:test_pr_info %d %d %u %d %d %d %u %d %d %d %u %d %d %d %u %d %f %e %f %e %ld %ld %lu %d %c %p %s\n",
    INT_MAX,INT_MIN,UINT_MAX,0,
    INT8_MAX,INT8_MIN,UINT8_MAX,0,
    INT16_MAX,INT16_MIN,UINT16_MAX,0,
    INT32_MAX,INT32_MIN,UINT32_MAX,0,
    FLT_MAX,FLT_MIN,DBL_MAX,DBL_MIN,
    INT64_MAX,INT64_MIN,UINT64_MAX,0,
    c,p,str);
  pr_warn("func:test_pr_warn %d %d %u %d %d %d %u %d %d %d %u %d %d %d %u %d %f %e %f %e %ld %ld %lu %d %c %p %s\n",
    INT_MAX,INT_MIN,UINT_MAX,0,
    INT8_MAX,INT8_MIN,UINT8_MAX,0,
    INT16_MAX,INT16_MIN,UINT16_MAX,0,
    INT32_MAX,INT32_MIN,UINT32_MAX,0,
    FLT_MAX,FLT_MIN,DBL_MAX,DBL_MIN,
    INT64_MAX,INT64_MIN,UINT64_MAX,0,
    c,p,str);
  pr_err("func:test_pr_err %d %d %u %d %d %d %u %d %d %d %u %d %d %d %u %d %f %e %f %e %ld %ld %lu %d %c %p %s\n",
    INT_MAX,INT_MIN,UINT_MAX,0,
    INT8_MAX,INT8_MIN,UINT8_MAX,0,
    INT16_MAX,INT16_MIN,UINT16_MAX,0,
    INT32_MAX,INT32_MIN,UINT32_MAX,0,
    FLT_MAX,FLT_MIN,DBL_MAX,DBL_MIN,
    INT64_MAX,INT64_MIN,UINT64_MAX,0,
    c,p,str);
  pr_fatal("func:test_pr_fatal %d %d %u %d %d %d %u %d %d %d %u %d %d %d %u %d %f %e %f %e %ld %ld %lu %d %c %p %s\n",
    INT_MAX,INT_MIN,UINT_MAX,0,
    INT8_MAX,INT8_MIN,UINT8_MAX,0,
    INT16_MAX,INT16_MIN,UINT16_MAX,0,
    INT32_MAX,INT32_MIN,UINT32_MAX,0,
    FLT_MAX,FLT_MIN,DBL_MAX,DBL_MIN,
    INT64_MAX,INT64_MIN,UINT64_MAX,0,
    c,p,str);
}

void test_all_with_tag()
{
    char c='a';
    char* p=&c;
    char* str="Hello World";
    pr_verbose_with_tag("tagtest","func:test_pr_verbose_with_tag %d %d %u %d %d %d %u %d %d %d %u %d %d %d %u %d %f %e %f %e %ld %ld %lu %d %c %p %s\n",
      INT_MAX,INT_MIN,UINT_MAX,0,
      INT8_MAX,INT8_MIN,UINT8_MAX,0,
      INT16_MAX,INT16_MIN,UINT16_MAX,0,
      INT32_MAX,INT32_MIN,UINT32_MAX,0,
      FLT_MAX,FLT_MIN,DBL_MAX,DBL_MIN,
      INT64_MAX,INT64_MIN,UINT64_MAX,0,
      c,p,str);
    pr_debug_with_tag("tagtest","func:test_pr_debug_with_tag %d %d %u %d %d %d %u %d %d %d %u %d %d %d %u %d %f %e %f %e %ld %ld %lu %d %c %p %s\n",
      INT_MAX,INT_MIN,UINT_MAX,0,
      INT8_MAX,INT8_MIN,UINT8_MAX,0,
      INT16_MAX,INT16_MIN,UINT16_MAX,0,
      INT32_MAX,INT32_MIN,UINT32_MAX,0,
      FLT_MAX,FLT_MIN,DBL_MAX,DBL_MIN,
      INT64_MAX,INT64_MIN,UINT64_MAX,0,
      c,p,str);
    pr_info_with_tag("tagtest","func:test_pr_info_with_tag %d %d %u %d %d %d %u %d %d %d %u %d %d %d %u %d %f %e %f %e %ld %ld %lu %d %c %p %s\n",
      INT_MAX,INT_MIN,UINT_MAX,0,
      INT8_MAX,INT8_MIN,UINT8_MAX,0,
      INT16_MAX,INT16_MIN,UINT16_MAX,0,
      INT32_MAX,INT32_MIN,UINT32_MAX,0,
      FLT_MAX,FLT_MIN,DBL_MAX,DBL_MIN,
      INT64_MAX,INT64_MIN,UINT64_MAX,0,
      c,p,str);
    pr_warn_with_tag("tagtest","func:test_pr_warn_with_tag %d %d %u %d %d %d %u %d %d %d %u %d %d %d %u %d %f %e %f %e %ld %ld %lu %d %c %p %s\n",
      INT_MAX,INT_MIN,UINT_MAX,0,
      INT8_MAX,INT8_MIN,UINT8_MAX,0,
      INT16_MAX,INT16_MIN,UINT16_MAX,0,
      INT32_MAX,INT32_MIN,UINT32_MAX,0,
      FLT_MAX,FLT_MIN,DBL_MAX,DBL_MIN,
      INT64_MAX,INT64_MIN,UINT64_MAX,0,
      c,p,str);
    pr_err_with_tag("tagtest","func:test_pr_err_with_tag %d %d %u %d %d %d %u %d %d %d %u %d %d %d %u %d %f %e %f %e %ld %ld %lu %d %c %p %s\n",
      INT_MAX,INT_MIN,UINT_MAX,0,
      INT8_MAX,INT8_MIN,UINT8_MAX,0,
      INT16_MAX,INT16_MIN,UINT16_MAX,0,
      INT32_MAX,INT32_MIN,UINT32_MAX,0,
      FLT_MAX,FLT_MIN,DBL_MAX,DBL_MIN,
      INT64_MAX,INT64_MIN,UINT64_MAX,0,
      c,p,str);
    pr_fatal_with_tag("tagtest","func:test_pr_fatal_with_tag %d %d %u %d %d %d %u %d %d %d %u %d %d %d %u %d %f %e %f %e %ld %ld %lu %d %c %p %s\n",
      INT_MAX,INT_MIN,UINT_MAX,0,
      INT8_MAX,INT8_MIN,UINT8_MAX,0,
      INT16_MAX,INT16_MIN,UINT16_MAX,0,
      INT32_MAX,INT32_MIN,UINT32_MAX,0,
      FLT_MAX,FLT_MIN,DBL_MAX,DBL_MIN,
      INT64_MAX,INT64_MIN,UINT64_MAX,0,
      c,p,str);
}

void test_fatigue()
{
  for(int i=0;i<1000;++i)
  {
    //test_all_with_tag();
    //test_all_without_tag();
    char c='a';
    char* p=&c;
    char* str="Hello World";
    pr_err("func:test_pr_err %d %d %u %d %d %d %u %d %d %d %u %d %d %d %u %d %f %e %f %e %ld %ld %lu %d %c %p %s\n",
      INT_MAX,INT_MIN,UINT_MAX,0,
      INT8_MAX,INT8_MIN,UINT8_MAX,0,
      INT16_MAX,INT16_MIN,UINT16_MAX,0,
      INT32_MAX,INT32_MIN,UINT32_MAX,0,
      FLT_MAX,FLT_MIN,DBL_MAX,DBL_MIN,
      INT64_MAX,INT64_MIN,UINT64_MAX,0,
      c,p,str);
    pr_fatal_with_tag("tagtest","func:test_pr_fatal_with_tag %d %d %u %d %d %d %u %d %d %d %u %d %d %d %u %d %f %e %f %e %ld %ld %lu %d %c %p %s\n",
      INT_MAX,INT_MIN,UINT_MAX,0,
      INT8_MAX,INT8_MIN,UINT8_MAX,0,
      INT16_MAX,INT16_MIN,UINT16_MAX,0,
      INT32_MAX,INT32_MIN,UINT32_MAX,0,
      FLT_MAX,FLT_MIN,DBL_MAX,DBL_MIN,
      INT64_MAX,INT64_MIN,UINT64_MAX,0,
      c,p,str);
  }
}

void test_thread()
{
  char c='a';
  char* p=&c;
  char* str="Hello World";

  pr_err("[tid  %u]func:test_pr_err %c %p %s",gettid(),c,p,str);
}

void test_multi_thread()
{
  pthread_t tid[10];
  int ret;
  int p_ret;
  for(int i=0;i<10;++i)
  {
    ret=pthread_create(&(tid[i]),NULL,(void *)test_thread,(void *)&i);
	  if(ret!=0)
	  {
	    pr_err("pthread_create error with result %d\n",ret);
    }
  }
  for(int i=0;i<10;++i)
  {
    p_ret=pthread_join(tid[i],(void **)NULL);
    if(p_ret!=0)
	  {
      pr_err("pthread_join error with result %d\n",p_ret);
	  }
  }
}

void test_null_string()
{
  pr_debug("","Hello");
  pr_debug_with_tag("LOG_DEBUG","","Hello");
}

void test_fill_buffer()
{
  char c='a';
  char* p=&c;
  char* str="Hello World";
  struct timespec currentTime;
  for(int i=0;i<4000;i++)
  {
	  clock_gettime(CLOCK_REALTIME, &currentTime);
    long us = currentTime.tv_nsec / 1000; // Convert nanoseconds to microseconds
    pr_fatal("timestamp:[%ld] pr_fatal %d %d %u %d %d %d %u %d %d %d %u %d %d %d %u %d %f %e %f %e %ld %ld %lu %d %c %p %s",
      us,
      INT_MAX,INT_MIN,UINT_MAX,0,
      INT8_MAX,INT8_MIN,UINT8_MAX,0,
      INT16_MAX,INT16_MIN,UINT16_MAX,0,
      INT32_MAX,INT32_MIN,UINT32_MAX,0,
      FLT_MAX,FLT_MIN,DBL_MAX,DBL_MIN,
      INT64_MAX,INT64_MIN,UINT64_MAX,0,
      c,p,str);
  }
}

int main(int argc, char* argv[])
{
  int ret;
  if((ret=getopt(argc, argv, "hawtnfb"))!=-1){
    switch(ret)
    {
      case 'h':
        printf("parameter options description:\n");
        printf("-h : help information.\n");
        printf("-a : check common parameter types for printing.\n");
        printf("-w : check common parameter types without tag for printing.\n");
        printf("-t : check supporting for multithread.\n");
        printf("-n : check if fmt is an empty string.\n");
        printf("-f : check API fatigue testing.\n");
        printf("-b : check logs filling buffer.\n");
        break;
      case 'a':
        test_all_with_tag();
        break;
      case 'w':
        test_all_without_tag();
        break;
      case 't':
        test_multi_thread();
        pthread_exit(NULL);
        break;
      case 'n':
        test_null_string();
        break;
      case 'f':
        test_fatigue();
        break;
      case 'b':
        test_fill_buffer();
        break;
      default:
        break;
    }
  }
return 0;
}