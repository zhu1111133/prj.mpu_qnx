#include "sec_log.h"

void __attribute__((constructor)) GPCALogInit(void);
/*buffer cfg*/
slog2_buffer_set_config_t kBuffConfig;

void GPCALogInit(void) {
    kBuffConfig.num_buffers = 1;
    kBuffConfig.buffer_set_name = "SecServer";
    kBuffConfig.verbosity_level = SLOG2_INFO;
    kBuffConfig.buffer_config[0].buffer_name = "default";
    kBuffConfig.buffer_config[0].num_pages = 8;
    kBuffConfig.max_retries = 0;
    if (0 == slog2_register(&kBuffConfig, &kSlogBuffer, 0)) {
        (void)slog2_set_default_buffer(kSlogBuffer);
    }
}
