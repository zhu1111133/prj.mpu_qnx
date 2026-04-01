/*
 *    COPYRIGHT NOTICE
 *    Copyright 2022 Horizon Robotics, Inc.
 *    All rights reserved.
 */
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <fcntl.h>
#include <string.h>
#include <getopt.h>
#include <sys/types.h>
#include <unistd.h>

#include "hrut_boot_control.h"

#define SECTOR_SIZE 64 *1024
#define BUFFER_SIZE 2048
#define SLOT_MAX_NUM 4
#define NUM_SLOTS 2
#define ARRAY_SIZE(x) (sizeof(x) / sizeof((x)[0]))
#ifndef htole32
#define htole32(x) (x)
#endif


static int g_init_flag = 0;
static struct ota_misc_info g_misc_info;
static char buffer[BUFFER_SIZE];

static const char g_short_options[] = "hgs:p:o:l:";
static const struct option g_long_options[] = {
	{"path",             required_argument, NULL, 'p'},
	{"offset",             required_argument, NULL, 'o'},
	{"len",             required_argument, NULL, 'l'},
	{"getcurslot",             required_argument, NULL, 'g'},
	{"setcurslot",              required_argument, NULL, 's'},
	{"help",             no_argument,       NULL, 'h'},
	{0, 0, 0, 0}
};

static void show_usage(char *process)
{
	printf("%s Usage:\n"
			"   -g, --getcurslot                   get current slot.\n"
			"   -p, --path                         image path.\n"
			"   -o, --offset                       mist partition offset.\n"
			"   -l, --len                          misc partition size.\n"
			"   -s, --setcurslot [slot]            set slot.\n"
			"   -h, --help                         Display this help screen.\n",
	process);
}

static uint32_t CRC32(const uint8_t* buf, size_t size)
{
  static uint32_t crc_table[256];
  // Compute the CRC-32 table only once.
  if (!crc_table[1]) {
    for (uint32_t i = 0; i < 256; ++i) {
      uint32_t crc = i;
      for (uint32_t j = 0; j < 8; ++j) {
        uint32_t mask = -(crc & 1);
        crc = (crc >> 1) ^ (0xEDB88320 & mask);
      }
      crc_table[i] = crc;
    }
  }
  uint32_t ret = -1;
  for (size_t i = 0; i < size; ++i) {
    ret = (ret >> 8) ^ crc_table[(ret ^ buf[i]) & 0xFF];
  }
  return ~ret;
}

static int is_bootctrl_valid(struct bootloader_control *ctrl)
{
	if (ctrl == NULL) {
		printf("Invalid input parameter, null ptr\n");
		return -1;
	}
	uint32_t tmp_CRC = htole32(CRC32((const uint8_t *)ctrl,
		offsetof(struct bootloader_control, crc32_le)));
	if (ctrl->crc32_le == tmp_CRC)  {
		return 1;
	} else {
		return 0;
	}
}

static int bootctrl_read(int fd_dev, int offset, char *buf, int len)
{
	char *buf_tmp = NULL;
	int err;
	int size = len * sizeof(char);

	int n = len;

	if (offset != lseek(fd_dev, offset, SEEK_SET)) {
		printf("%s, lseek() error!\n", __func__);
		goto err0;
	}

retry:
	if ((buf_tmp = (char *) malloc(size)) == NULL) {
#define BUF_TMP_SIZE	(64 * 1024 * sizeof(char))
		fprintf(stderr, "%s: malloc(%#x)\n", __func__, size);
		if (size != BUF_TMP_SIZE) {
			size = BUF_TMP_SIZE;
			fprintf(stderr, "%s: trying buf_tmpfer size %#x\n", __func__, size);
			goto retry;
		}
		perror("malloc()");
		goto err0;
	}

	do {
		if (n <= size)
			size = n;
		err = read(fd_dev, buf_tmp, size);
		if (err < 0) {
			fprintf(stderr, "%s: read, size %#x, n %#x\n", __func__, size, n);
			perror("read()");
			goto err2;
		}

		memcpy(buf, buf_tmp, size);
		n -= size;
	} while (n > 0);

	if (buf_tmp != NULL)
		free(buf_tmp);

	// printf("Copied %zu bytes from address 0x%.8 in flash \n", len, offset);
	return 0;

err2:
	if (buf_tmp != NULL)
		free(buf_tmp);
err0:
	return -1;
}

static int bootctrl_write(int fd_dev, int offset, const char *buf, int len)
{
	int size = 0;
	if (offset != lseek(fd_dev, offset, SEEK_SET)) {
		printf("%s, lseek() error!\n", __func__);
		return -1;
	}

	size = write(fd_dev, buf, len);
	if (size < 0){
		printf("write misc error\n");
		return -1;
	}
	return 0;
}

static int ab_compare_slots(const struct slot_metadata *a, const struct slot_metadata *b)
{
  /* Higher priority is better */
  if (a->priority != b->priority)
    return b->priority - a->priority;

  /* Higher successful_boot value is better, in case of same priority */
  if (a->successful_boot != b->successful_boot)
    return b->successful_boot - a->successful_boot;

  /* Higher tries_remaining is better to ensure round-robin */
  if (a->tries_remaining != b->tries_remaining)
    return b->tries_remaining - a->tries_remaining;

  return 0;
}

static int bootctrl_get_curslot_from_misc(struct bootloader_control *boot_ctrl)
{
  int i, slot;

  if (is_bootctrl_valid(boot_ctrl) != 1) {
    printf("Invalid boot ctrl info\n");
    return -1;
  }

  if (boot_ctrl->nb_slot > ARRAY_SIZE(boot_ctrl->slot_info)) {
    printf("Invalid nb_slot %d, max %ld\n", boot_ctrl->nb_slot, ARRAY_SIZE(boot_ctrl->slot_info));
    return -1;
  }

  slot = -1;
  for (i = 0; i < boot_ctrl->nb_slot; i++) {
    if (boot_ctrl->slot_info[i].verity_corrupted || !boot_ctrl->slot_info[i].tries_remaining) {
      continue;
    }
    if (slot < 0 || ab_compare_slots(&boot_ctrl->slot_info[i], &boot_ctrl->slot_info[slot]) < 0) {
        slot = i;
    }
  }
//   printf("curslot read from misc is: %d\n", slot);
  return slot;
}

/*
* brief: for init misc device info.
*/
static int ota_boot_control_init(void)
{
  int ret;
  if (g_init_flag == 1) {
    return 0;
  }
  g_init_flag = 1;
  return 0;
}

static int bootctrl_get_number_slots(struct bootloader_control *boot_ctrl)
{
  if(is_bootctrl_valid(boot_ctrl) != 1) {
    printf("Invalid boot ctrl info\n");
    return -1;
  }
  return boot_ctrl->nb_slot;
}

static int bootctrl_get_slot_remainig_times(int slot, struct bootloader_control *boot_ctrl)
{
  if(is_bootctrl_valid(boot_ctrl) != 1) {
    printf("Invalid boot ctrl info\n");
    return -1;
  }

  if (slot > boot_ctrl->nb_slot) {
    printf("Invalid boot slot %d\n", slot);
    return -1;
  }

  return boot_ctrl->slot_info[slot].tries_remaining;
}

static int bootctrl_update_and_save(int fd_dev, struct bootloader_control *ctrl)
{
  int offset, ret;

  if (ctrl == NULL) {
    printf("Invalid input parameter, null ptr");
    return -1;
  }

  ctrl->crc32_le = htole32(CRC32((const uint8_t *)ctrl,
          offsetof(struct bootloader_control, crc32_le)));

  offset = offsetof(struct bootloader_message_ab, slot_suffix) + g_misc_info.misc_offset;
  if (offset % SECTOR_SIZE) {
    printf("Boot control block not block aligned.\n");
    return -1;
  }
  if ((ret = bootctrl_write(fd_dev, offset, (char *)ctrl, sizeof(*ctrl))) < 0) {
    printf("bootctrl save failed, ret %d\n", ret);
    return -1;
  }

  return 0;
}

static int bootctrl_mark_boot_successful(int fd_dev, int slot, struct bootloader_control *boot_ctrl)
{
  int ret;

  if (is_bootctrl_valid(boot_ctrl) != 1) {
    printf("Invalid boot ctrl info\n");
    return -1;
  }

  if (slot > boot_ctrl->nb_slot) {
    printf("Invalid boot slot %d\n", slot);
    return -1;
  }

  boot_ctrl->slot_info[slot].successful_boot = 1;
  boot_ctrl->slot_info[slot].tries_remaining = 1;

  if ((ret = bootctrl_update_and_save(fd_dev, boot_ctrl)) < 0) {
    printf("Boot ctrl save failed\n");
    return -1;
  }

  return 0;
}

static int bootctrl_set_active_boot_slot(int fd_dev, unsigned int slot, struct bootloader_control *boot_ctrl)
{
  int i;
  const unsigned int active_priority = 15;
  const unsigned int active_tries = 1;

  if (is_bootctrl_valid(boot_ctrl) != 1) {
    printf("Invalid boot ctrl info\n");
    return -1;
  }

  if (slot > boot_ctrl->nb_slot) {
    printf("Invalid boot slot %d\n", slot);
    return -1;
  }

  for (i = 0; i < boot_ctrl->nb_slot; i++) {
    if (i != slot) {
      if (boot_ctrl->slot_info[i].priority >= active_priority)
        boot_ctrl->slot_info[i].priority = active_priority - 1;
    }
  }

  boot_ctrl->slot_info[slot].priority = active_priority;
  boot_ctrl->slot_info[slot].tries_remaining = active_tries;

  boot_ctrl->slot_info[slot].verity_corrupted = 0;

  if (bootctrl_update_and_save(fd_dev, boot_ctrl) < 0) {
    printf("Boot ctrl save failed\n");
    return -1;
  }

  return 0;
}

static int bootctrl_set_slot_as_unbootable(int fd_dev, int slot, struct bootloader_control *boot_ctrl)
{
  if (is_bootctrl_valid(boot_ctrl) != 1) {
    printf("Invalid boot ctrl info\n");
    return -1;
  }

  if (slot > boot_ctrl->nb_slot) {
    printf("Invalid boot slot %d\n", slot);
    return -1;
  }

  boot_ctrl->slot_info[slot].successful_boot = 0;
  boot_ctrl->slot_info[slot].tries_remaining = 0;

  if (bootctrl_update_and_save(fd_dev, boot_ctrl) < 0) {
    printf("Boot ctrl save failed\n");
    return -1;
  }

  return 0;
}

static int bootctrl_is_slot_bootable(int slot, struct bootloader_control *boot_ctrl)
{
  if (is_bootctrl_valid(boot_ctrl) != 1) {
    printf("Invalid boot ctrl info\n");
    return -1;
  }
  if (slot > boot_ctrl->nb_slot) {
    printf("Invalid boot slot %d\n", slot);
    return -1;
  }
  return boot_ctrl->slot_info[slot].tries_remaining;
}

static int bootctrl_is_slot_marked_successful(int slot, struct bootloader_control *boot_ctrl)
{
  if (is_bootctrl_valid(boot_ctrl) != 1) {
    printf("Invalid boot ctrl info\n");
    return -1;
  }
  if (slot > boot_ctrl->nb_slot) {
    printf("Invalid boot slot %d\n", slot);
    return -1;
  }
  return boot_ctrl->slot_info[slot].successful_boot &&
      boot_ctrl->slot_info[slot].tries_remaining;
}

static int ab_control_default(struct bootloader_control *abc)
{
  int i;
  const struct slot_metadata metadata = {
    .priority = 15,
    .tries_remaining = 7,
    .successful_boot = 0,
    .verity_corrupted = 0,
    .reserved = 0
  };

  if (!abc)
    return -1;

  memcpy(abc->slot_suffix, "a\0\0\0", 4);
  abc->magic = BOOT_CTRL_MAGIC;
  abc->version = BOOT_CTRL_VERSION;
  abc->nb_slot = NUM_SLOTS;
  memset(abc->reserved0, 0, sizeof(abc->reserved0));
  for (i = 0; i < abc->nb_slot; ++i)
    abc->slot_info[i] = metadata;

  memset(abc->reserved1, 0, sizeof(abc->reserved1));
  abc->crc32_le = htole32(CRC32((const uint8_t *)abc,
        offsetof(struct bootloader_control, crc32_le)));

  return 0;
}

static int bootctrl_set_default(int fd_dev, struct bootloader_control *bt)
{
	int ret = 0;
	uint32_t offset;
	memset(bt, 0, sizeof(struct bootloader_control));
	ab_control_default(bt);

	offset = offsetof(struct bootloader_message_ab, slot_suffix) + g_misc_info.misc_offset;
	if (offset % SECTOR_SIZE) {
		printf("Boot control block not block aligned.\n");
		return -1;
	}

	ret = bootctrl_write(fd_dev, offset, (const char*)bt, sizeof(struct bootloader_control));
	if (ret) {
		printf("%s bootctrl_write failed, ret %d\n", __func__, ret);
		return ret;
	}

	return ret;
}

static int bootctrl_get_info(int fd_dev, struct bootloader_control *boot_ctrl)
{
  int ret, offset;

  offset = offsetof(struct bootloader_message_ab, slot_suffix) + g_misc_info.misc_offset;
  if (offset % SECTOR_SIZE) {
    printf("Boot control block not block aligned.\n");
    return -1;
  }

  if ((ret = bootctrl_read(fd_dev, offset, (char *)boot_ctrl, sizeof(struct bootloader_control))) < 0) {
    printf("bootctrl read failed, ret %d\n", ret);
    return -1;
  }

  if (is_bootctrl_valid(boot_ctrl) != 1) {
	printf("misc partition information invalid\n");
	ret = bootctrl_set_default(fd_dev, boot_ctrl);
	if (ret) {
		printf("set default slot info failed, ret %d\n", ret);
		close(fd_dev);
		return -1;
	}
  }

  return 0;
}

int ota_get_next_expected_slot()
{
  int slot = 0;
  int fd_dev = -1;
  struct bootloader_control boot_ctrl = {0};
  if (ota_boot_control_init()) {
    printf("Error:boot ctrl init failed!\n");
    return -1;
  }
  fd_dev = open(g_misc_info.img_path, O_RDWR | O_SYNC);
  if (fd_dev < 0) {
    printf("Error: open %s fail\n", g_misc_info.img_path);
    return -1;
  }
  if (bootctrl_get_info(fd_dev, &boot_ctrl)) {
    printf("get boot ctrl info failed!\n");
    close(fd_dev);
    return -1;
  }
  slot = bootctrl_get_curslot_from_misc(&boot_ctrl);
  if (slot < 0) {
    printf("get next expected slot error!\n");
    close(fd_dev);
    return -1;
  }
//   printf("next expected slot is:%d\n", slot);
  close(fd_dev);
  return slot;
}

int ota_set_next_expected_slot(int slot)
{
  int ret;
  int fd_dev = -1;
  struct bootloader_control boot_ctrl = {0};
  if (ota_boot_control_init()) {
    printf("Error:boot ctrl init failed!\n");
    return -1;
  }
  fd_dev = open(g_misc_info.img_path, O_RDWR | O_SYNC);
  if (fd_dev < 0) {
    printf("Error: open %s fail\n", g_misc_info.img_path);
    return -1;
  }
  if (bootctrl_get_info(fd_dev, &boot_ctrl)) {
    printf("get boot ctrl info failed!\n");
    close(fd_dev);
    return -1;
  }
  ret = bootctrl_set_active_boot_slot(fd_dev, slot, &boot_ctrl);
  if (ret < 0) {
    printf("set active boot slot to %d error!\n", slot);
    close(fd_dev);
    return -1;
  }
  close(fd_dev);
  printf("set slot:%d to next expected success!\n", slot);
  return 0;
}

int main(int argc, char *argv[])
{
	int ret, slot = 0, misc_offset = 0, misc_size = 0;
	int opt = 0;
	int32_t flag_get_cur_slot = 0, flag_set_cur_slot = 0;
	char img_path[256] = {0};

	while ((opt = getopt_long(argc, argv, g_short_options,
				g_long_options, NULL)) != -1) {
		switch (opt) {
			case 'g':
				flag_get_cur_slot = 1;
				break;
			case 's':
				flag_set_cur_slot = 1;
				slot = atoi(optarg);
				break;
			case 'p':
				if (optarg) {
					(void)snprintf(g_misc_info.img_path, sizeof(g_misc_info.img_path), "%s", optarg);
				} else {
					show_usage(argv[0]);
					return 0;
				}
				break;
			case 'o':
				if (optarg) {
					g_misc_info.misc_offset = atoi(optarg);
				} else {
					show_usage(argv[0]);
					return 0;
				}
				break;
			case 'l':
				if (optarg) {
					g_misc_info.misc_size = atoi(optarg);
				} else {
					show_usage(argv[0]);
					return 0;
				}
				break;
			case 'h':
				show_usage(argv[0]);
				return 0;
			default:
				show_usage(argv[0]);
				return 0;
		}
	}

	if (flag_get_cur_slot) {
		ret = ota_get_next_expected_slot();
		if(ret < 0) {
			return -1;
		}
		printf("%d\n", ret);
	} else if (flag_set_cur_slot) {
		ret = ota_set_next_expected_slot(slot);
		if (ret < 0) {
			printf("%s set default boot ctrl info failed, ret %d\n", __func__, ret);
			return -1;
		}
	}
	return 0;
}

