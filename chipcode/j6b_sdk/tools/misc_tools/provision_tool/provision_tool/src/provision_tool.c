/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
/***************************************************************************
 *  > File Name: provision_tool.c
 *  > Author: li02.wang
 *  > Mail: li02.wang@horizon.ai
 *  > Created Time: 2024-07-24
 *  > Func: Execute the provision process.
 **************************************************************************/

/**
 * @file provision_tool.c
 *
 * @NO{S06E11C08}
 * @ASIL{B}
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <getopt.h>
#include <string.h>
#include <hb_host_prov.h>
#include <hb_autosense.h>
#include <hb_lifecycle.h>
#include <hb_hsm_prov.h>
#include <hb_efuse.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
#define KEYMGT_V2 1
#endif

#define SUCCESS (0)
#define FAILD (-1)
#define PROV_DEBUG_MODE (0u)
#define PROV_RELEASE_MODE (1u)
#define DEBUG_MODE_STR "debug"
#define RELEASE_MODE_STR "release"

#define CUSTOMER_BANK_NUM	(28U)
#define HORIZON_LOCK_BANK_NUM	(3U) //2 bank reserved
#define HCK_BANK_NUM	(4U)
#define HUK_BANK_NUM	(4U)
#define HRK_BANK_NUM	(8U)
#define FLAGRegin_BANK	(1U)
#define SHA256_BANK	(8u)
#define TOTAL_BANKS	(CUSTOMER_BANK_NUM + HUK_BANK_NUM + FLAGRegin_BANK + HRK_BANK_NUM + HCK_BANK_NUM + HORIZON_LOCK_BANK_NUM + SHA256_BANK)

#define FPT_PATH		"/userdata/block/platform/by-name/fpt"

#define HSMFW_PATH		"/userdata/block/platform/by-name/HSM_FW_a"
#define HSMFW_BAK_PATH		"/userdata/block/platform/by-name/HSM_FW_b"

#define KEYIMAGE_PATH		"/userdata/block/platform/by-name/keyimage_a"
#define KEYIMAGE_BAK_PATH	"/userdata/block/platform/by-name/keyimage_b"

#define SBL_PATH		"/userdata/block/platform/by-name/SBL_a"
#define SBL_BAK_PATH	"/userdata/block/platform/by-name/SBL_b"

#define SPL_PATH		"/userdata/block/platform/by-name/spl_a"
#define SPL_BAK_PATH		"/userdata/block/platform/by-name/spl_b"

#define MCU_PATH		"/userdata/block/platform/by-name/MCU_a"
#define MCU_BAK_PATH		"/userdata/block/platform/by-name/MCU_b"

#define HSMFW_OHP_EXPORT_PATH "/userdata/hsmfw_se_ohp.pkg"

#define HSMFW_LEN_BYTE		(1024 * 384)
#define KEYIMAGE_LEN_BYTE	(1024 * 32)
#define SBL_LEN_BYTE	(1024 * 768)
#define SPL_LEN_BYTE    (1024 * 384)
#define MCU_LEN_BYTE    (1024 * 128)
#define FPT_LEN_BYTE	(1024 * 32)
#define SIGN_LEN_BYTE		(1024 * 2)

#define RECOVERY_PATH		"/userdata/block/platform/by-name/recovery"
#define KEYIMAGE_R_OFFSET  0
#define SBL_R_OFFSET (KEYIMAGE_LEN_BYTE)
#define HSMFW_R_OFFSET (KEYIMAGE_LEN_BYTE + SBL_LEN_BYTE)
#define SPL_R_OFFSET (KEYIMAGE_LEN_BYTE + SBL_LEN_BYTE + HSMFW_LEN_BYTE)
#define MCU_R_OFFSET (KEYIMAGE_LEN_BYTE + SBL_LEN_BYTE + HSMFW_LEN_BYTE + SPL_LEN_BYTE)

static uint8_t hsm_debug_gmac[EFUSE_AUTH_GMAC_SIZE] = {0};
static uint8_t hsm_debug_ktk_iv[] = {0xd6,0x9b,0xca,0xee,0xc3,0x92,0xaf,0x9a,0x54,0x86,0xde,0xee};
static uint8_t hsm_debug_nouce[] =  {0xe2,0xc0,0xc2,0x75,0x67,0x86,0x38,0xdc,0x47,0x42,0x4f,0x9c,0xb4,0xa3,0xe0,0x44,
                            0xe2,0xc0,0xc2,0x75,0x67,0x86,0x38,0xdc,0x47,0x42,0x4f,0x9c,0xb4,0xa3,0xe0,0x44};

static uint32_t EfuseMapBuf[TOTAL_BANKS] = {0};

typedef enum{
	CMD_PROV_EFUSEMAP = 0,
	CMD_PROV_FINISH,
	CMD_PROV_IMGS,
	CMD_PROV_SETMODE,
	CMD_PROV_GET_LIFECYCLE,
	CMD_KEEP_AUTOSENSE,
	CMD_DEBUGCTRL_READ,
	CMD_PROV_HELP,
	CMD_PROV_SET_LIFECYCLE,
	CMD_EXPORT_OHP_IMG,
	CMD_PROV_DESTROY_KEY,
}prov_cmd;

const char* LifecycleStr[] = {
	"LIFECYCLE_ATE",
	"LIFECYCLE_HKP",
	"LIFECYCLE_RKG",
	"LIFECYCLE_HIP",
	"LIFECYCLE_OHP(>=OHP)",
	"LIFECYCLE_IFD(>=OHP)",
	"LIFECYCLE_RMA(>=OHP)",
	"LIFECYCLE_RIP(>=OHP)"
};
#if PROVISION_DEBUG
static void hexdump(uint8_t * buf, uint32_t len)
{
	for (int i = 1; i <= len; i++) {
		printf("%02x ", *(buf + i - 1));
		if (!(i % 32))
			printf("\n");
	}
	printf("\n");
}
#endif
static int getFileSize(const char *filename)
{
	struct stat st;
	if (stat(filename, &st) != 0) {
		printf("%s %d failed\n", __func__, __LINE__);
		return FAILD;
	}
	return st.st_size;
}

static int read_file(const char *filename, uint8_t * buffer, uint32_t buffer_len)
{
	int fd;
	int ret = 0;

	fd = open(filename, O_RDONLY);
	if (fd < 0) {
		printf("%s %d failed\n", __func__, __LINE__);
		return FAILD;
	}

	ret = read(fd, buffer, buffer_len);
	if (ret < 0) {
		printf("%s %d failed\n", __func__, __LINE__);
		close(fd);
		return FAILD;
	}

	close(fd);
	return SUCCESS;
}

static int write_file(const char *filename, uint8_t * buffer, uint32_t buffer_len)
{
	int fd;

	fd = open(filename, O_WRONLY);
	if (fd == -1) {
		printf("%s %d failed\n", __func__, __LINE__);
		return FAILD;
	}

	if (write(fd, buffer, buffer_len) < 0) {
		perror(": \n");
		printf("%s %d failed\n", __func__, __LINE__);
		close(fd);
		return FAILD;
	}

	close(fd);

	return SUCCESS;
}

static int creat_and_write_file(const char *filename, uint8_t * buffer, uint32_t buffer_len)
{
	int fd;

	fd = open(filename, O_WRONLY | O_CREAT, 0644);
	if (fd == -1) {
		printf("%s %d failed\n", __func__, __LINE__);
		return FAILD;
	}

	if (write(fd, buffer, buffer_len) < 0) {
		printf("%s %d failed\n", __func__, __LINE__);
		close(fd);
		return FAILD;
	}

	close(fd);

	return SUCCESS;
}

static int prov_img(const char *img_path, const char *img_bak_path, uint32_t img_len)
{
	int res = SUCCESS;
	uint8_t * buffer = NULL;

	if (img_path == NULL) {
		return FAILD;
	}

	buffer = (uint8_t *)malloc(img_len + SIGN_LEN_BYTE);
	if (buffer == NULL) {
		printf("%s %d failed\n", __func__, __LINE__);
		return FAILD;
	}
	memset(buffer, 0, img_len + SIGN_LEN_BYTE);

	printf("%s, img len: %x \n", img_path, img_len + SIGN_LEN_BYTE);
	res = read_file(img_path, buffer, img_len);
	if (res == FAILD) {
		printf("%s %d failed\n", __func__, __LINE__);
		goto end;
	}

	if (img_path != NULL) {
		res = write_file(img_path, buffer, img_len + SIGN_LEN_BYTE);
		if (res == FAILD) {
			printf("%s %d failed\n", __func__, __LINE__);
			goto end;
		}
	}

	if (img_bak_path != NULL) {
		res = write_file(img_bak_path, buffer, img_len + SIGN_LEN_BYTE);
		if (res == FAILD) {
			printf("%s %d failed\n", __func__, __LINE__);
			goto end;
		}
	}
end:
	free(buffer);
	return res;
}

enum image_tag_t {
        TAG_INVALID = 0,

        TAG_IVT = 0xD0,
        TAG_HSCP,
        TAG_HSMFW,
        TAG_HSMRCA,
        TAG_KIMG,
        TAG_SBL,
        TAG_MISC,
        TAG_CMD,
        TAG_IVF,
        TAG_MCU,
        TAG_SPL,
};

/* static int prov_img_recovery(enum image_tag_t tag, uint32_t img_len)
{
	uint8_t * buffer = NULL;
	uint32_t offset = 0;
	uint32_t bytes_read;
	uint32_t bytes_written;
	int fd;

	if (access(RECOVERY_PATH, F_OK) != 0) {
		printf("not have recovery partition .\n");
		return 0;
	}

	printf("%s : tag = %d, img_len = %d\n", __func__, tag, img_len);

	buffer = (uint8_t *)malloc(img_len + SIGN_LEN_BYTE);
	if (buffer == NULL) {
		printf("%s %d failed\n", __func__, __LINE__);
		return FAILD;
	}
	memset(buffer, 0, img_len + SIGN_LEN_BYTE);

	switch (tag) {
		case TAG_HSMFW:
			offset = HSMFW_R_OFFSET;
			break;
		case TAG_KIMG:
			offset = KEYIMAGE_R_OFFSET;
			break;
		case TAG_SBL:
			offset = SBL_R_OFFSET;
			break;
		case TAG_SPL:
			offset = SPL_R_OFFSET;
			break;
		case TAG_MCU:
			offset = MCU_R_OFFSET;
			break;
		default:
			printf("prov_img_recovery tag error\n");
			free(buffer);
			return -1;
	}

	fd = open(RECOVERY_PATH, O_RDWR);
	if (fd == -1) {
		printf("Failed to open %s", RECOVERY_PATH);
		free(buffer);
		return -1;
	}

	if (lseek(fd, offset, SEEK_SET) == -1) {
		perror("lseek failed");
		close(fd);
		free(buffer);
		return -1;
	}

	bytes_read = read(fd, buffer, img_len);
	if (bytes_read == -1) {
		perror("read failed");
		close(fd);
		free(buffer);
		return -1;
	}

	if (lseek(fd, offset, SEEK_SET) == -1) {
		perror("lseek failed");
		close(fd);
		free(buffer);
		return -1;
	}

	bytes_written = write(fd, buffer, bytes_read + SIGN_LEN_BYTE);
	if (bytes_written == -1) {
		perror("write failed");
		close(fd);
		free(buffer);
		return -1;
	}

	close(fd);
	free(buffer);
	return 0;
} */

static int prov_imgs()
{
	int res = SUCCESS;
	uint32_t lc;

	if(hb_lifecycle_read(&lc) != 0) {
		printf("get lifecycle failed\n");
		res = FAILD;
		return res;
	}

	printf("prov imgs lifecycle %d\n", lc);
	if (lc == 2) {
		res = prov_img(HSMFW_PATH, HSMFW_BAK_PATH, HSMFW_LEN_BYTE);
		if (res == FAILD) {
			printf("hsmfw re-encrypt failed\n");
			goto end;
		}

		// res = prov_img_recovery(TAG_HSMFW, HSMFW_LEN_BYTE);
		// if (res == FAILD) {
		// 	printf("hsmfw_r re-encrypt failed\n");
		// 	goto end;
		// }

		res = prov_img(FPT_PATH, NULL, FPT_LEN_BYTE);
		if (res == FAILD) {
			printf("fpt re-encrypt failed\n");
			goto end;
		}
	}

	if (lc != 2) {
		res = prov_img(KEYIMAGE_PATH, KEYIMAGE_BAK_PATH, KEYIMAGE_LEN_BYTE);
		if (res == FAILD) {
			printf("keyimge re-encrypt failed\n");
			goto end;
		}

		res = prov_img(SBL_PATH, SBL_BAK_PATH, SBL_LEN_BYTE);
		if (res == FAILD) {
			printf("sbl re-encrypt failed\n");
			goto end;
		}

		res = prov_img(SPL_PATH, SPL_BAK_PATH, SPL_LEN_BYTE);
		if (res == FAILD) {
			printf("spl re-encrypt failed\n");
			goto end;
		}

		res = prov_img(MCU_PATH, MCU_BAK_PATH, MCU_LEN_BYTE);
		if (res == FAILD) {
			printf("mcu re-encrypt failed\n");
			goto end;
		}

		// res = prov_img_recovery(TAG_KIMG, KEYIMAGE_LEN_BYTE);
		// if (res == FAILD) {
		// 	printf("keyimage_r re-encrypt failed\n");
		// 	goto end;
		// }

		// res = prov_img_recovery(TAG_SBL, SBL_LEN_BYTE);
		// if (res == FAILD) {
		// 	printf("sbl_r re-encrypt failed\n");
		// 	goto end;
		// }

		// res = prov_img_recovery(TAG_SPL, SPL_LEN_BYTE);
		// if (res == FAILD) {
		// 	printf("spl_r re-encrypt failed\n");
		// 	goto end;
		// }

		// res = prov_img_recovery(TAG_MCU, MCU_LEN_BYTE);
		// if (res == FAILD) {
		// 	printf("mcu_r re-encrypt failed\n");
		// 	goto end;
		// }
	}

end:
	return res;
}

static int export_ohp_imgs()
{
	int res = SUCCESS;
	uint8_t * buffer = NULL;
	uint32_t img_len;

	buffer = (uint8_t *)malloc(HSMFW_LEN_BYTE);
	if (buffer == NULL) {
		printf("%s %d failed\n", __func__, __LINE__);
		return FAILD;
	}

	img_len = HSMFW_LEN_BYTE;
	memset(buffer, 0, img_len);
	res = read_file(HSMFW_PATH, buffer, img_len);
	if (res == FAILD) {
		printf("%s %d failed\n", __func__, __LINE__);
		goto end;
	}

	res = creat_and_write_file(HSMFW_OHP_EXPORT_PATH, buffer, img_len);
	if (res == FAILD) {
		printf("%s %d failed\n", __func__, __LINE__);
		goto end;
	}

end:
	free(buffer);
	return res;
}

static void usage(char* app)
{
#ifdef KEYMGT_V2
	printf("provision v2.0.");
#else
	printf("provision v1.0.");
#endif
	printf("%s:\n"
			"--prov-efusemap efuse_map.bin.enc  prov customer efuse map\n"
			"--prov-finish                      set lifecycle to OHP, provision ending\n"
			"--prov-imgs                        re-encrypt hsmfw,hsmrca,keyimage\n"
			"--prov-set-mode {debug | release}  set prov mode to debug or release\n"
			"--get-prov-status                  get prov status\n"
			"--get-lifecycle                    get lifecycle now\n"
			"--set-lifecycle                    set lifecycle(LIFECYCLE_IFD) now\n"
			"--keep-autosense-reset             keep autosense value before reboot\n"
			"--debug_ctrl_read             get debug ctrl val\n"
			"--export_ohp_img             export ohp img\n"
			"--destroy_key                destroy all key\n"
			"--help                             show help info\n"
			, app);
}

int main(int argc, char *argv[])
{
	int res = SUCCESS;
	uint32_t lc;
	uint32_t debugctrl;
	int opt;
	uint32_t mode;

	struct option longOptions[] = {
		{"prov-efusemap", required_argument, NULL, CMD_PROV_EFUSEMAP},
		{"prov-finish", no_argument, NULL, CMD_PROV_FINISH},
		{"prov-imgs", no_argument, NULL, CMD_PROV_IMGS},
		{"prov-set-mode", required_argument, NULL, CMD_PROV_SETMODE},
		{"get-lifecycle", no_argument, NULL, CMD_PROV_GET_LIFECYCLE},
		{"keep-autosense-reset", no_argument, NULL, CMD_KEEP_AUTOSENSE},
		{"debug_ctrl_read", no_argument, NULL, CMD_DEBUGCTRL_READ},
		{"help", no_argument, NULL, CMD_PROV_HELP},
		{"set-lifecycle", required_argument, NULL, CMD_PROV_SET_LIFECYCLE},
		{"export_ohp_img", no_argument, NULL, CMD_EXPORT_OHP_IMG},
		{"destroy_key", required_argument, NULL, CMD_PROV_DESTROY_KEY},
		{NULL, 0, NULL, 0}
	};

	while ((opt = getopt_long(argc, argv, "", longOptions, NULL)) != -1) {
		switch (opt) {
			case CMD_KEEP_AUTOSENSE:
				res = hb_autosense_keep_reset();
				if (res != 0) {
					printf("%s %d failed\n", __func__, __LINE__);
					res = FAILD;
					return res;
				}
				return res;

			case CMD_PROV_EFUSEMAP:
				if(hb_lifecycle_read(&lc) != 0) {
					printf("get lifecycle failed\n");
					res = FAILD;
					return res;
				}
				if (lc > 2) {
					printf("lifecycle should be less than or equal to 2, but now it is %d\n", lc);
					res = FAILD;
					return res;
				}
				res = getFileSize(optarg);
				if (res < 0) {
					printf("%s %d failed\n", __func__, __LINE__);
					return res;
				}
				if (res != (TOTAL_BANKS * 4)) {
					printf("%s size = %d error, it should be %d bytes", optarg, res, TOTAL_BANKS * 4);
					res = FAILD;
					return res;
				}
				res = read_file(optarg, (uint8_t *)EfuseMapBuf, TOTAL_BANKS * 4);
				if (res < 0) {
					printf("%s %d failed\n", __func__, __LINE__);
					return res;
				}
#if PROVISION_DEBUG
				hexdump((uint8_t *)EfuseMapBuf, TOTAL_BANKS * 4);
#endif
				if (hb_host_prov_efusemap(EfuseMapBuf, TOTAL_BANKS)) {
					printf("efusemap prov %s %d failed\n", __func__, __LINE__);
					res = FAILD;
					return res;
				}
				printf("efusemap provision success\n");
				printf("start Re-encryption 1.\n");
				res = prov_imgs();
				if (res == FAILD) {
					printf("hsmfw, hsmrca, ivt, xspicp provision failed\n");
				}
				printf("hsmfw, sbl, ivt, xspicp re-encryt end\n");
				res = hb_hsm_prov_fw_finish();
				if (res != 0) {
					printf("set lifecycle to HIP failed\n");
					res = FAILD;
					return res;
				}
				printf("start Re-encryption 2.\n");
				res = prov_imgs();
				if (res == FAILD) {
					printf("hsmfw, hsmrca, keyimage provision failed\n");
				}
				printf("hsmfw, hsmrca, keyimage re-encryt end\n");

				res = hb_hsm_prov_fw_finish();
				if (res != 0) {
					printf("set lifecycle to OHP failed\n");
					res = FAILD;
					return res;
				}
				printf("all provision end, and lifecycle=OHP\n");
				res = SUCCESS;
				return res;

			case CMD_PROV_FINISH:
				if(hb_lifecycle_read(&lc) != 0) {
					printf("get lifecycle failed\n");
					res = FAILD;
					return res;
				}
#ifdef KEYMGT_V2
				if ((lc != 2) && (lc != 3)) {
#else
				if (lc != 3) {
#endif
					printf("lifecycle should be 2 or 3, but now it is %d\n", lc);
					res = FAILD;
					return res;
				}
				res = hb_hsm_prov_fw_finish();
				if (res != 0) {
					printf("set lifecycle to OHP failed\n");
					res = FAILD;
					return res;
				}
				printf("all provision end, and lifecycle=OHP\n");
				res = SUCCESS;
				return res;

			case CMD_PROV_IMGS:
				if(hb_lifecycle_read(&lc) != 0) {
					printf("get lifecycle failed\n");
					res = FAILD;
					return res;
				}
#ifdef KEYMGT_V2
				if ((lc != 2) && (lc != 3)) {
					printf("lifecycle should be 2 or 3, but now it is %d\n", lc);
#else
				if (lc != 3) {
					printf("lifecycle should be 3, but now it is %d\n", lc);
#endif
					res = FAILD;
					return res;
				}
				res = prov_imgs();
				if (res == FAILD) {
					printf("hsmfw, hsmrca, keyimage provision failed\n");
				}
				printf("hsmfw, hsmrca, keyimage re-encryt end\n");

				return res;

			case CMD_PROV_GET_LIFECYCLE:
				if(hb_lifecycle_read(&lc) != 0) {
					printf("get lifecycle failed\n");
					res = FAILD;
				} else {
					printf("lifecycle: %d -- %s\n", lc, LifecycleStr[lc]);
					res = lc;
				}
				return res;
			case CMD_PROV_SET_LIFECYCLE:
				if(hb_lifecycle_read(&lc) != 0) {
					printf("get lifecycle failed\n");
					res = FAILD;
					return res;
				}
				if (lc != 4) {
					printf("lifecycle should be 4(OHP), but now it is %d\n", lc);
					res = FAILD;
					return res;
				}

				/*Just enter LIFECYCLE_IFD. There is no need to enter LIFECYCLE_IFD(>=OHP).
				 * Therefore, the length of the string to be compared here is the length of
				 * LifecycleStr[0].
				 */
				if(memcmp(optarg, LifecycleStr[5], strlen(LifecycleStr[0])) == 0) {
					lc = 5;
				} else {
					printf("unsupport lc: %s\n", optarg);
					usage(argv[0]);
					return FAILD;
				}
				if(hb_lifecycle_write(lc) != 0) {
					printf("set lifecycle %d failed\n",lc);
					res = FAILD;
				} else {
					printf("set lifecycle %d success\n",lc);
				}
				return res;
			case CMD_DEBUGCTRL_READ:
				res = hb_debugctrl_read(&debugctrl);
				if (res != 0) {
					printf("%s %d failed\n", __func__, __LINE__);
					res = FAILD;
					return res;
				} else {
					printf("debugctrl: %x\n", debugctrl);
					res = debugctrl;
				}
				return res;

			case CMD_PROV_HELP:
				usage(argv[0]);
				return res;

			case CMD_PROV_SETMODE:
				if(memcmp(optarg, DEBUG_MODE_STR, sizeof(DEBUG_MODE_STR)) == 0) {
					mode = PROV_DEBUG_MODE;
				} else if (memcmp(optarg, RELEASE_MODE_STR, sizeof(RELEASE_MODE_STR)) == 0) {
					mode = PROV_RELEASE_MODE;
				} else {
					printf("unsupport mode: %s\n", optarg);
					usage(argv[0]);
					return FAILD;
				}
				return hb_hsm_prov_fw_set_mode(mode);
			case CMD_EXPORT_OHP_IMG:
				if(hb_lifecycle_read(&lc) != 0) {
					printf("get lifecycle failed\n");
					res = FAILD;
					return res;
				}
				if (lc < 4) {
					printf("lifecycle should greater than or equal to 4, but now it is %d\n", lc);
					res = FAILD;
					return res;
				}
				printf("export_ohp_img start.\n");
				export_ohp_imgs();
				printf("export_ohp_img end.\n");
				return res;
			case CMD_PROV_DESTROY_KEY:
				/* get auth gmac */
				res = getFileSize(optarg);
				if (res < 0) {
					printf("%s %d failed\n", __func__, __LINE__);
					return res;
				}
				if (res != (EFUSE_AUTH_GMAC_SIZE)) {
					printf("%s size = %d error, it should be %d bytes", optarg, res, EFUSE_AUTH_GMAC_SIZE);
					res = FAILD;
					return res;
				}
				res = read_file(optarg, (uint8_t *)hsm_debug_gmac, EFUSE_AUTH_GMAC_SIZE);
				if (res < 0) {
					printf("%s %d failed\n", __func__, __LINE__);
					return res;
				}
#if PROVISION_DEBUG
				hexdump((uint8_t *)hsm_debug_gmac, EFUSE_AUTH_GMAC_SIZE);
#endif
				res = hb_efuse_destroy_key(hsm_debug_nouce, EFUSE_AUTH_NOUCE_SIZE, hsm_debug_ktk_iv, EFUSE_AUTH_IV_SIZE, hsm_debug_gmac, EFUSE_AUTH_GMAC_SIZE);
				if (res < 0)
					printf("hb efuse destroy key failed\n");
				else
					printf("hb efuse destroy key succeed\n");
				return res;
			default:
				printf("unsupport: cmd %d\n", opt);
				usage(argv[0]);
				res = FAILD;
				return res;
		}
	}

	printf("parameter parse error\n");
	usage(argv[0]);
	res = FAILD;
	return res;
}
