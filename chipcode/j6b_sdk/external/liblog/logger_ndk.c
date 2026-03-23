/*
* Copyright (C) 2007 The Android Open Source Project
* Copyright (C) 2023 Horizon Robotics
*
* Licensed under the Apache License, Version 2.0 (the "License");
* you may not use this file except in compliance with the License.
* You may obtain a copy of the License at
*
*      http://www.apache.org/licenses/LICENSE-2.0
*
* Unless required by applicable law or agreed to in writing, software
* distributed under the License is distributed on an "AS IS" BASIS,
* WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
* See the License for the specific language governing permissions and
* limitations under the License.
*
*/
#include <stdio.h>
#include <stdarg.h>
#include <dlfcn.h>
#include <stdbool.h>
#include <pthread.h>
#include "android/log.h"
#include "logger.h"

enum LoggerLevel {
	kLoggerOff = 0,
	kLoggerDebug,
	kLoggerInfo,
	kLoggerWarn,
	kLoggerError,
	kLoggerFatal
};

const int prio_map[] = {
    [ANDROID_LOG_DEBUG] = kLoggerDebug,
    [ANDROID_LOG_INFO] = kLoggerInfo,
    [ANDROID_LOG_WARN] = kLoggerWarn,
    [ANDROID_LOG_ERROR] = kLoggerError,
    [ANDROID_LOG_FATAL] = kLoggerFatal
};

typedef struct LoggerLocationT {
	const char *function_name;
	const char *file_name;
	size_t line_number;
} LoggerLocation;
static LoggerLocation log_location = {"alog", "alog", 0};

typedef bool (*_logger_ndk_level)(int level, const char *tag);
typedef void (*_logger_ndk_output)(const LoggerLocation *location, int level, const char *tag,
				   const char *fmt, ...);
static _logger_ndk_level logger_ndk_level = NULL;
static _logger_ndk_output logger_ndk_output = NULL;
static pthread_mutex_t init_mutex = PTHREAD_MUTEX_INITIALIZER;

static int hobot_log_print(int prio, const char *tag, const char *msg);
_log_print log_print = hobot_log_print;

int logger_ndk_print(int prio, const char *tag, const char *msg)
{
	int logger_prio = kLoggerOff;

	if (prio >= ANDROID_LOG_DEBUG && prio <= ANDROID_LOG_FATAL)
		logger_prio = prio_map[prio];
	else
		logger_prio = kLoggerOff;

	if (tag == NULL)
		tag = "null";

	if (logger_ndk_level(logger_prio, tag))
		logger_ndk_output(&log_location, logger_prio, tag, "%s", msg);

	return 0;
}

void init_logger_ndk(void)
{
	void* lib_handle = NULL;

	if (log_print == hobot_log_print) {
		pthread_mutex_lock(&init_mutex);
		if (log_print == hobot_log_print) {
			lib_handle = dlopen("liblogger.so", RTLD_LAZY);
			if (lib_handle == NULL) {
				log_print = __android_log_write;
				pthread_mutex_unlock(&init_mutex);
				return;
			}

			logger_ndk_output = (_logger_ndk_output)dlsym(lib_handle, "LogOutput");
			if (logger_ndk_output == NULL) {
				dlclose(lib_handle);
				log_print = __android_log_write;
				pthread_mutex_unlock(&init_mutex);
				return;
			}

			logger_ndk_level = (_logger_ndk_level)dlsym(lib_handle, "LogOutputLevelEnable");
			if (logger_ndk_level == NULL) {
				dlclose(lib_handle);
				log_print = __android_log_write;
				pthread_mutex_unlock(&init_mutex);
				return;
			}

			log_print = logger_ndk_print;
		}
		pthread_mutex_unlock(&init_mutex);
	}
}

int hobot_log_print(int prio, const char *tag, const char *msg)
{
	init_logger_ndk();
	return log_print(prio, tag, msg);
}
