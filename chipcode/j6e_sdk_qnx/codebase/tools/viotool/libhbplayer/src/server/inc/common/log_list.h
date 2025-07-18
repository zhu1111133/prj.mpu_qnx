#ifndef __LOGGER_LIST__
#define __LOGGER_LIST__

#include <stdarg.h>
#include <string.h>

void vmon_utils_log_wrapper(const char *format, ...);
#define vmon_err(format, ...) vmon_utils_log_wrapper("%s[%d] hbplayer E: "format"\n", __func__, __LINE__, ##__VA_ARGS__)
#define vmon_info(format, ...) vmon_utils_log_wrapper("%s[%d] hbplayer L: "format"\n", __func__, __LINE__, ##__VA_ARGS__)
// #define vmon_dbg(format, ...) vmon_utils_log_wrapper("%s[%d] hbplayer D: "format"\n", __func__, __LINE__, ##__VA_ARGS__)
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
			vmon_utils_log_wrapper("%s[%d] hbplayer D: "format"\n",             \
					__func__, __LINE__, ##__VA_ARGS__);   \
		}                                                           \
	} while(0)

#endif // __ATL_LOGGER__
