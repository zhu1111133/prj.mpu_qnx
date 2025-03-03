/*
 * Horizon Robotics
 *
 *  Copyright (C) 2022-2024 Horizon Robotics Inc.
 *  All rights reserved.
 *  Author: zhe01.zhang<zhe01.zhang@horizon.cc>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */

#include "osal.h"

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <string.h>
#include <sys/resource.h>

#include <dlfcn.h>
#include <getopt.h>
#include <osal_log_ctx.h>

#define pr_err      osal_pr_err
#define pr_info     osal_pr_info

/* 只加载一个so请看这里，加载多个stl so往下看 */
/* ==================================================================================================== */
typedef int (*probe_t)(struct platform_device *dev);
char *stl_so_file = NULL;

void parse_options(int argc, char *argv[])
{
	int opt;
    static struct option long_options[] = {  
        {"sofile", required_argument, 0, 's'},  
        {0, 0, 0, 0}  
    };  

	while ((opt = getopt_long(argc, argv, "s:", long_options, NULL)) != -1) {
		switch (opt) {
			case 's':
				stl_so_file = optarg;
				break;
			default:
				pr_info("Not valid para! %d\n", opt);
				break;
		}
	}
}

static void* diag_test_thread(void *arg){

    void* handle = NULL;
    probe_t probe;
    int32_t ret = 0;

    struct platform_device dev;
    memset(&dev, 0, sizeof(dev));

	pr_info("dlopen and dlsym start, stl_so_file = %s\n", stl_so_file);
    handle = dlopen(stl_so_file, RTLD_NOW );
    if (handle == NULL) {  
        pr_err("Error opening shared object file %s: %s\n", stl_so_file, dlerror());  
        return NULL;
    }

    probe = (probe_t)dlsym(handle, "diag_test_probe" );
	if(probe == NULL) {
		pr_info("probe function not found\n");
        dlclose(handle);
		return NULL;
	}

    ret = (*probe)(&dev);
    
    if (ret) {
        pr_err("probe failed\n");
        dlclose(handle);
        return NULL;
    }

    return NULL;
}


int main(int argc, char **argv)
{
    pthread_t pth_diag_test;
    int32_t ret;

    parse_options(argc, argv);

    /* 驱动代码.... */
 
    if (stl_so_file != NULL) {
        if (pthread_create(&pth_diag_test, NULL, diag_test_thread, NULL) != 0) {
            pr_info("Create vpf thread error\n");
            return -1;
        }
    }

    while(1) {
        osal_msleep(1000);
    }

    return ret;
}


/* 加载多个so */
/* ==================================================================================================== */

// typedef int (*probe_t)(struct platform_device *dev);
// #define MAX_STL_NUM 10
// pthread_t stl_thread;
// char *stl_so_file[MAX_STL_NUM];
  
// int32_t *diag_test_thread(void *arg) {  
//     int32_t file_num = *((int32_t*)arg); 
//     void *handle;  
//     probe_t probe;
//     struct platform_device dev;
//     int32_t ret;
//     memset(&dev, 0, sizeof(dev));
//     for (int32_t i = 0; i < file_num; i++) {
//         pr_info("dlopen and dlsym start, stl_so_file = %s\n", stl_so_file[i]);
//         handle = dlopen(stl_so_file[i], RTLD_NOW);  
//         if (!handle) {  
//             pr_info("Error opening shared object file %s: %s\n", stl_so_file[i], dlerror());  
//             return -1;
//         }

//         /* 测试案例中两个so的probe名称相同，所以可以共用，请根据自己的情况调用so的probe */
//         probe = (probe_t)dlsym(handle, "diag_test_probe");  
//         if(probe == NULL) {
//             dlclose(handle);
//             pr_info("probe NULL\n");
//             return -1;
//         } 
  
//         ret = (*probe)(&dev);
//         if(ret) {
//             pr_info("probe failed\n");
//             dlclose(handle);
//             return -1;
//         }
//     }
//     return ret;
    
// } 
  
// void parse_options(int argc, char *argv[], int *file_num) {  
//     int opt;  
//     static struct option long_options[] = {  
//         {"sofile", required_argument, 0, 's'},  
//         {0, 0, 0, 0}  
//     };  
  
//     *file_num = 0;  
//     while ((opt = getopt_long(argc, argv, "s:", long_options, NULL)) != -1) {  
//         if (opt == 's') {  
//             (*file_num)++;  
//         }  
//     }  
  
//     // 重新设置 optind 以允许 getopt_long 再次从命令行参数开始解析  
//     optind = 1;  
  
//     int i = 0;  
//     while ((opt = getopt_long(argc, argv, "s:", long_options, NULL)) != -1) {  
//         if (opt == 's') {  
//             stl_so_file[i] = strdup(optarg);  
//             stl_thread = 0; // 初始化为0，表示线程尚未创建  
//             i++;
//         }  
//     }  
// }  
  
// int main(int argc, char **argv) {  
 
//     int file_num;  
  
//     parse_options(argc, argv, &file_num);  

//     if (pthread_create(&stl_thread, NULL, diag_test_thread, &file_num) != 0) {  
//         pr_info("Error creating thread failed\n");  
//         return -1;
//     }

//     while(1) {
//         osal_msleep(1000);
//     }
  
//     return 0;  
// }

/* ==================================================================================================== */

// typedef int (*probe_t)(struct platform_device *dev);
// #define MAX_STL_NUM 10
// pthread_t stl_thread1;
// pthread_t stl_thread2;
// char *stl_so_file[MAX_STL_NUM];
  
// static void* diag_test_thread0(void *arg) {  

//     void *handle;  
//     probe_t probe;
//     struct platform_device dev;
//     int32_t ret;
//     memset(&dev, 0, sizeof(dev));

//     pr_info("dlopen and dlsym start, stl_so_file = %s\n", stl_so_file[0]);
//     handle = dlopen(stl_so_file[0], RTLD_NOW);  
//     if (!handle) {  
//         pr_err("Error opening shared object file %s: %s\n", stl_so_file[0], dlerror());  
//         return NULL;
//     }

//     /* 测试案例中两个so的probe名称相同，所以可以共用，请根据自己的情况调用so的probe */
//     probe = (probe_t)dlsym(handle, "diag_test_probe");  
//     if(probe == NULL) {
//         pr_err("probe NULL\n");
//         dlclose(handle);
//         return NULL;
//     } 

//     ret = (*probe)(&dev);
    
//     if(ret) {
//         pr_err("probe failed\n");
//         dlclose(handle);
//         return NULL;
//     }
//     return NULL;
// } 


// static void* diag_test_thread1(void *arg) {  
//     void *handle;  
//     probe_t probe;
//     struct platform_device dev;
//     int32_t ret;
//     memset(&dev, 0, sizeof(dev));
//     pr_info("dlopen and dlsym start, stl_so_file = %s\n", stl_so_file[1]);
//     handle = dlopen(stl_so_file[1], RTLD_NOW);  
//     if (!handle) {  
//         pr_err("Error opening shared object file %s: %s\n", stl_so_file[1], dlerror());  
//         return NULL;
//     }

//     /* 测试案例中两个so的probe名称相同，所以可以共用，请根据自己的情况调用so的probe */
//     probe = (probe_t)dlsym(handle, "diag_test_probe");  
//     if(probe == NULL) {
//         pr_err("probe NULL\n");
//         dlclose(handle);
//         return NULL;
//     } 

//     ret = (*probe)(&dev);
//     if(ret) {
//         pr_err("probe failed\n");
//         dlclose(handle);
//         return NULL;
//     }
//     return NULL;
    
// } 
  
  
// void parse_options(int argc, char *argv[], int *file_num) {  
//     int opt;  
//     static struct option long_options[] = {  
//         {"sofile", required_argument, 0, 's'},  
//         {0, 0, 0, 0}  
//     };  
  
//     *file_num = 0;  
//     while ((opt = getopt_long(argc, argv, "s:", long_options, NULL)) != -1) {  
//         if (opt == 's') {  
//             (*file_num)++;  
//         }  
//     }  
  
//     // 重新设置 optind 以允许 getopt_long 再次从命令行参数开始解析  
//     optind = 1;  
  
//     int i = 0;  
//     while ((opt = getopt_long(argc, argv, "s:", long_options, NULL)) != -1) {  
//         if (opt == 's') {  
//             stl_so_file[i] = strdup(optarg);  
//             i++;
//         }  
//     }  
// }  
  
// int main(int argc, char **argv) {  
 
//     int file_num;  
  
//     parse_options(argc, argv, &file_num);  

//     if (pthread_create(&stl_thread1, NULL, diag_test_thread0, NULL) != 0) {  
//         pr_err("Error creating thread failed\n");  
//         return -1;
//     }

//     pr_info("file_num = %d\n", file_num);
//     if (file_num == 2) {
//         if (pthread_create(&stl_thread2, NULL, diag_test_thread1, NULL) != 0) {  
//             pr_err("Error creating thread failed\n");  
//             return -1;
//         }
//     }

//     while(1) {
//         osal_msleep(1000);
//     }
  
//     return 0;  
// }
