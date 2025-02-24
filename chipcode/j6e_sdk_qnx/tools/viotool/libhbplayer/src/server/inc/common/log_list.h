#ifndef __LOGGER_LIST__
#define __LOGGER_LIST__

#include <stdarg.h>
#include <string.h>

typedef enum __log_level_e {
    ELogNothing = 0,    // 0
    ELogError,          // 1
    ELogWarning,        // 2
    ELogInfo,           // 3
    ELogDebug           // 4
} log_level_t;

void set_log_level(const log_level_t lvl);

void vm_log_err(const char* context, const char* format, ... );
void vm_log_warning(const char* context, const char* format, ... );
void vm_log_info(const char* context, const char* format, ... );
void vm_log_debug(const char* context, const char* format, ... );

#define vmon_err(format, ...) printf("[%s]%s[%d] hbplayer E: "format"\n",__TIME__, __func__, __LINE__, ##__VA_ARGS__)
#define vmon_info(format, ...) printf("[%s]%s[%d] hbplayer L: "format"\n",__TIME__, __func__, __LINE__, ##__VA_ARGS__)
// #define vmon_dbg(format, ...) printf("[%s]%s[%d] hbplayer D: "format"\n",__TIME__, __func__, __LINE__, ##__VA_ARGS__)
#define vmon_dbg(format, ...)                                       \
	do {                                                            \
		static uint32_t loglevel_check = 0;                         \
		static uint32_t vmon_debug = 0;                             \
		if (loglevel_check == 0) {                                  \
			loglevel_check = 1;                                     \
			char *vmon_debug_char = NULL;                           \
			vmon_debug_char = getenv("HBPLAYER_LOGLEVEL");          \
			if (vmon_debug_char) {                                  \
				vmon_debug = atoi(vmon_debug_char);                 \
			}                                                       \
		}                                                           \
		if (vmon_debug >= 4) {                                      \
			printf("[%s]%s[%d] hbplayer D: "format"\n",             \
					__TIME__, __func__, __LINE__, ##__VA_ARGS__);   \
		}                                                           \
	} while(0)

#endif // __ATL_LOGGER__
