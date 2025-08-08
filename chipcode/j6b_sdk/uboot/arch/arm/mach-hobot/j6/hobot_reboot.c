
#include <common.h>
#include <hobot/hb_reboot_mode_ctrl.h>

void board_reset_prepare(int argc, char *const argv[])
{
	hb_reboot_mode_set(argc < 2 ? NULL : argv[1]);
}
