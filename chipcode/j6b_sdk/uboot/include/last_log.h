#ifndef _LAST_LOG_H_
#define _LAST_LOG_H_

#include <linux/types.h>

#define CONSOLE_RECORD_MAGIC 0xCAFEBABE

/* size must less than 32 byte */
struct console_record_header {
    uint32_t magic;
    char *head;
};


#define LAST_LOG_MAGIC 0x4C415354 //"LAST"
#define LAST_LOG_VERSION 0x00010001

enum last_log_stage {
    STAGE_INVALID    = 0,
    STAGE_HSM        = 1,
    STAGE_SBL        = 2,
    STAGE_MCU        = 3,
    STAGE_SPL        = 4,
    STAGE_BL31       = 5,
    STAGE_OPTEE      = 6,
    STAGE_UBOOT      = 7,
    STAGE_HYPERVISOR = 8,
    STAGE_MAX
};

struct last_log_header {
    uint32_t magic;       // 0x4C415354 ("LAST")
    uint32_t version;     // Version
    uint32_t stage_id;    // Stage identifier
    uint32_t length;      // Length
    uint32_t crc;         // CRC32 checksum (optional)
    uint32_t reserved[3]; // Reserved fields
    char data[];          // Log data
};

int spl_uboot_last_log_save(void);
int plat_console_record_init(void);
void plat_console_record_flush(void);

#endif /* _LAST_LOG_H_ */