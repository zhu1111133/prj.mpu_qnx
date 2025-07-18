#ifndef HB_REBOOT_REASON_CTRL_H
#define HB_REBOOT_REASON_CTRL_H

#define HB_REBOOT_REASON_KPANIC 0xdeadf002

enum hb_reboot_reason_setsel {
	HB_REBOOT_REASON_NORMAL,
	HB_REBOOT_REASON_PANIC,
};

int32_t hb_reboot_reason_get(uint32_t *reason, uint64_t *timestamp, uint8_t *reason_name);
int32_t hb_reboot_reason_set(enum hb_reboot_reason_setsel reason_id);

#endif
