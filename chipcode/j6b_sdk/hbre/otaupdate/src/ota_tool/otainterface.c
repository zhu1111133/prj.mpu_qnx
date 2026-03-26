/**
 * @file otainterface.c
 *
 * @NO{S21E03C01U}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */

#define OTA_NON_PCV
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>
#include <unistd.h>
#include <getopt.h>
#include <stdbool.h>
#include <unistd.h>
#include <string.h>
#include <pthread.h>
#include <openssl/ec.h>
#include <openssl/ecdsa.h>
#include <openssl/obj_mac.h>
#include <openssl/evp.h>
#include <openssl/pem.h>

#include "hobot_ota_hl.h"

#define SIGN_PRIKEY_FILE "/path/to/key/file" /**< ota signature private key */
#define SIGN_READ_BUF_LEN 10 * 1024 * 1024 /**< max read buffer 10M */
#define SIGNATURE_LEN 512
#define MAX_LEN_128 (128)
#define OTA_RUNTIME_CONFIG "/etc/runtime_config"

//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
extern char **environ;

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static char	     g_sign_read_buf[SIGN_READ_BUF_LEN] = { 0 };
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static unsigned char g_signature_buf[SIGNATURE_LEN] = { 0 };
static char g_ota_force_upgrade_stash[MAX_LEN_128]="/ota/ota_tool_force_upgrade";

typedef struct pkg_info_s {
	char path[ARRAY_256];
	char signature[ARRAY_256];
} _pkg_info_t;

typedef struct ota_pkg_info_s {
	uint8_t	    num;
	_pkg_info_t info[ARRAY_4];
} ota_pkg_info_t;

static bool		   g_is_reboot = true;
#ifdef  OTA_NON_PCV
static bool		   g_skip_set_partition = false;
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const char	   g_short_options[] = "vbfs:gt:p:nci:fhk";
#else
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const char	   g_short_options[] = "vbfs:gt:p:nci:fh";
#endif
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const struct option g_long_options[] = {
	{ "version", no_argument, NULL, (int)'v' },
	{ "boot", no_argument, NULL, (int)'b' },
	{ "setpartition", required_argument, NULL, (int)'s' },
	{ "getpartition", no_argument, NULL, (int)'g' },
	{ "package", required_argument, NULL, (int)'p' },
	{ "noreboot", no_argument, NULL, (int)'n' },
	{ "verify", no_argument, NULL, (int)'c' },
	{ "signature", required_argument, NULL, (int)'i' },
	{ "force", no_argument, NULL, (int)'f' },
	#ifdef  OTA_NON_PCV
	{ "skip_set_partition", no_argument, NULL, (int)'k' },
	#endif
	{ "help", no_argument, NULL, (int)'h' },
	{ 0, 0, 0, (int)0 }
};

/**
 * @NO{S21E03C01U}
 * @ASIL{B}
 * @brief show usage information
 *
 * @param[in] process: Executed file name
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void show_usage(char *process)
{
	printf("%s Usage:\n"
	       "   -v, --version                      get this library's version, \n"
	       "                                          system version, \n"
	       "                                          antirollback version\n"
	       "   -b, --boot                         check ota update status when boot.\n"
	       "   -s, --setpartition [partition]     set A/B slot partition, 0--A; 1--B.\n"
	       "   -g, --getpartition                 get A/B slot partition, 0--A; 1--B.\n"
	       "   -p, --package [package_path]       specify the path of package, the package paths can be relative or absolute, it's length must be smaller than 64 bytes.\n"
	       "   -n, --noreboot                     request ota without reboot.\n"
	       "   -c, --checksign                    signature check.\n"
	       "   -i, --signature                    signature information file.\n"
#ifdef OTA_NON_PCV
	       "   -k, --skip_set_partition           skipping setting partition to the opposite.\n"
#endif
	       "   -h, --help                         Display this help screen.\n",
	       process);
}

/**
 * @NO{S21E03C01U}
 * @ASIL{B}
 * @brief Get the lib version
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void get_all_version()
{
	char version[ARRAY_256] = { 0 };
#ifdef ANTIROLLBACK // ANTIROLLBACK
	char hsm_ver[ARRAY_256] = { 0 };
	char host_ver[ARRAY_256] = { 0 };
#endif // ANTIROLLBACK
	if (otaGetLibVersion(version, (int32_t)sizeof(version)) == 0) {
		printf("OTA Library version is %s\n", version);
	} else {
		printf("get OTA library version failed\n");
		return;
	}

	memset(version, 0, sizeof(version));
	if (otaGetSysVersion(version, (int32_t)sizeof(version)) == 0) {
		printf("system version is %s\n", version);
	} else {
		printf("get system version failed\n");
		return;
	}

#ifdef ANTIROLLBACK // ANTIROLLBACK
	if (ota_get_antirollback_version(hsm_ver, host_ver, sizeof(hsm_ver)) ==
	    0) {
		printf("HSM antirollback version is %s\n", hsm_ver);
		printf("HOST antirollback version is %s\n", host_ver);
	} else {
		printf("get antirollback version failed\n");
	}
#endif // ANTIROLLBACK
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Run shell commands
 *
 * @param[in] cmd: Shell command string pointer
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
static int ota_system_exe(const char *cmd)
{
	/*执行系统命令，*/
	pid_t status;
	if (cmd == NULL) {
		printf("system cmd is NULL!\n");
		return -1;
	}
	// coverity[cert_env33_c_violation:SUPPRESS]
	status = system(cmd);
	if (status == -1) {
		printf("execute cmd:%s failed!\n", cmd);
		return -1;
	} else {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		if (WIFEXITED(status)) {
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			if (0 == WEXITSTATUS(status)) {
				printf("execute cmd:%s success!\n", cmd);
				return 0;
			}
		}
	}
	printf("execute cmd:%s failed!\n", cmd);
	return -1;
}

#ifdef CONFIG_OPENSSL_VERSION_1
/**
 * @NO{S21E03C01U}
 * @ASIL{B}
 * @brief Image signature verify
 *
 * @param[in] update_img_path: zip package path
 * @param[in] signature_file: signature file path
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t image_sign_check(const char *zip_path,
				const char *signature_file)
{
	int32_t	    ret = 0;
	RSA	   *rsa = NULL;
	FILE	   *publicKeyFilePtr = NULL;
	FILE	   *inputFilePtr = NULL;
	FILE	   *signatureFilePtr = NULL;
	size_t	    signature_len = 0;
	size_t	    bytes_read = 0;
	EVP_PKEY   *pkey = NULL;
	EVP_MD_CTX *md_ctx = NULL;

	if ((zip_path[0] == '\0') || (signature_file[0] == '\0')) {
		printf("image path or signature file is empty\n");
		return -1;
	}

	if ((publicKeyFilePtr = fopen(SIGN_PUBKEY_FILE, "rb")) == NULL) {
		printf("Failed to open public key file\n");
		return -1;
	}

	if ((rsa = PEM_read_RSAPublicKey(publicKeyFilePtr, NULL, NULL, NULL)) ==
	    NULL) {
		printf("Failed to read public key from file\n");
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err3;
	}

	if ((inputFilePtr = fopen(zip_path, "rb")) == NULL) {
		printf("Failed to open input file\n");
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err2;
	}

	if ((signatureFilePtr = fopen(signature_file, "rb")) == NULL) {
		printf("Failed to open signature file\n");
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}
	pkey = EVP_PKEY_new();
	EVP_PKEY_set1_RSA(pkey, rsa);
	md_ctx = EVP_MD_CTX_new();

	if (EVP_DigestInit(md_ctx, EVP_sha256()) != 1) {
		printf("Failed to initialize message digest\n");
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err0;
	}

	while ((bytes_read = fread(g_sign_read_buf, 1, sizeof(g_sign_read_buf),
				   inputFilePtr)) > 0U) {
		if (EVP_DigestUpdate(md_ctx, g_sign_read_buf, bytes_read) !=
		    1) {
			printf("Failed to update digest\n");
			ret = -1;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err;
		}
	}

	signature_len = fread(g_signature_buf, 1, sizeof(g_signature_buf),
			      signatureFilePtr);

	if (EVP_VerifyFinal(md_ctx, g_signature_buf, (unsigned int)signature_len, pkey) !=
	    1) {
		printf("Signature verification failed\n");
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	} else {
		printf("Signature verification succeeded.\n");
	}

err:
	EVP_MD_CTX_free(md_ctx);
err0:
	(void)fclose(signatureFilePtr);
	EVP_PKEY_free(pkey);
err1:
	(void)fclose(inputFilePtr);
err2:
	RSA_free(rsa);
err3:
	(void)fclose(publicKeyFilePtr);
	return ret;
}
#else
static int32_t image_sign_check(const char *zip_path, const char *signature_file) {
	int32_t ret = 0;
	FILE *publicKeyFilePtr = NULL;
	FILE *inputFilePtr = NULL;
	FILE *signatureFilePtr = NULL;
	size_t signature_len = 0;
	size_t bytes_read = 0;
	EVP_PKEY *pkey = NULL;
	EVP_MD_CTX *md_ctx = NULL;

	if ((zip_path[0] == '\0') || (signature_file[0] == '\0')) {
	printf("image path or signature file is empty\n");
	return -1;
	}

	// Open public key file
	if ((publicKeyFilePtr = fopen(SIGN_PUBKEY_FILE, "rb")) == NULL) {
	printf("Failed to open public key file\n");
	return -1;
	}

	// Read public key
	pkey = PEM_read_PUBKEY(publicKeyFilePtr, NULL, NULL, NULL);
	if (pkey == NULL) {
	printf("Failed to read public key from file\n");
	ret = -1;
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
	goto err3;
	}

	// Open input file
	if ((inputFilePtr = fopen(zip_path, "rb")) == NULL) {
	printf("Failed to open input file\n");
	ret = -1;
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
	goto err2;
	}

	// Open signature file
	if ((signatureFilePtr = fopen(signature_file, "rb")) == NULL) {
	printf("Failed to open signature file\n");
	ret = -1;
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
	goto err1;
	}

	// Create message digest context
	md_ctx = EVP_MD_CTX_new();
	if (md_ctx == NULL) {
	printf("Failed to create message digest context\n");
	ret = -1;
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
	goto err0;
	}

	// Initialize digest context
	if (EVP_DigestVerifyInit(md_ctx, NULL, EVP_sha256(), NULL, pkey) != 1) {
	printf("Failed to initialize message digest\n");
	ret = -1;
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
	goto err;
	}

	// Update digest with input file data
	while ((bytes_read = fread(g_sign_read_buf, 1, sizeof(g_sign_read_buf), inputFilePtr)) > 0U) {
	if (EVP_DigestVerifyUpdate(md_ctx, g_sign_read_buf, bytes_read) != 1) {
		printf("Failed to update digest\n");
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}
	}

	// Read signature file
	signature_len = fread(g_signature_buf, 1, sizeof(g_signature_buf), signatureFilePtr);

	// Verify the signature
	if (EVP_DigestVerifyFinal(md_ctx, g_signature_buf, signature_len) != 1) {
	printf("Signature verification failed\n");
	ret = -1;
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
	goto err;
	} else {
	printf("Signature verification succeeded.\n");
	}

err:
	EVP_MD_CTX_free(md_ctx);
err0:
	(void)fclose(signatureFilePtr);
	EVP_PKEY_free(pkey);
err1:
	(void)fclose(inputFilePtr);
err2:
	(void)fclose(publicKeyFilePtr);
err3:
	return ret;
}
#endif

static int32_t force_upgrade(void) {
	FILE *fp;
	uint8_t argc = 1;
	char arg_content[16][256];
	char *args[16] = {arg_content[0]};
	char line[512];

	if (readlink("/proc/self/exe", arg_content[0], sizeof(arg_content[0])) < 0) {
		perror("readlink error\n");
		return -1;
	}

	if ((fp = fopen(g_ota_force_upgrade_stash, "r")) == NULL) {
		printf("cannot open %s\n", g_ota_force_upgrade_stash);
		return -1;
	}

	while (fgets(line, (int)sizeof(line), fp) != NULL) {
		// coverity[cert_fio37_c_violation:SUPPRESS]
		if (line[strlen(line) - 1U] == '\n') {
			// coverity[cert_fio37_c_violation:SUPPRESS]
			line[strlen(line) - 1U] = '\0';
		}
		if (strcmp(line, "-f") == 0) {
			continue;
		}
		strcpy(arg_content[argc], line);
		args[argc] = arg_content[argc];
		argc++;
	}

	(void)fclose(fp);
	(void)remove(g_ota_force_upgrade_stash);
	//coverity[misra_c_2012_directive_4_14_violation:SUPPRESS], ## violation reason SYSSW_V_4.14_01
	execve(args[0], args, environ);

	/* Never reach here */
	return -1;
}

/**
 * @NO{S21E03C01U}
 * @ASIL{B}
 * @brief Check the upgrade result after restarting
 *
 * @retval =0: success
 * @retval other: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
static int32_t ota_boot_check(void)
{
	int32_t		      ret = 0;
	enum ota_update_owner owner = 0;

	if ((ret = otaInitLib()) != 0) {
		printf("error: init failed!\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto exit;
	}

	if ((ret = otaGetOwnerFlag(&owner)) != 0) {
		printf("error: Get owner flag failed!\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto exit;
	}

	if (owner == NORMAL_BOOT) {
		printf("Normal boot\n");
		if ((ret = otaMarkOTASuccessful()) != 0) {
			printf("error: mark boot success failed\n");
		}
		return ret;
	}

	if (owner != OTA_TOOL) {
		printf("ota_tool is not owner, owner is [%d]\n", owner);
		return 0;
	}

	if ((ret = otaCheckUpdate()) != 0) {
		printf("error: boot check failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto exit;
	}

	if ((ret = otaMarkOTASuccessful()) != 0) {
		printf("error: mark boot success failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto exit;
	}

	if ((ret = otaPartitionSync()) != 0) {
		printf("error: partition sync failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto exit;
	}

	ret = otaDeinitLib();

//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
exit:
	otaClearFlags();
	return ret;
}

/**
 * @NO{S21E03C01U}
 * @ASIL{B}
 * @brief Show OTA update progress bar
 *
 * @param[in] part_name: Current partition
 * @param[in] progress: Current upgrade progress
 * @param[in] info: The information currently being upgraded
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void OTA_show_Process_Bar(char *part_name, int32_t progress, char *info)
{
	char	bar[256] = { 0 };
	int i = 0, j = 0;

	bar[i++] = '[';
	for (j = 0; j < progress; j++) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		i += snprintf(bar + i, sizeof(bar) - (size_t)i, "#");
	}
	for (j = progress + 1; j <= 100; j++) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		i += snprintf(bar + i, sizeof(bar) - (size_t)i, " ");
	}
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	i += snprintf(bar + i, sizeof(bar) - (size_t)i, "%d%%", progress);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	i += snprintf(bar + i, sizeof(bar) - (size_t)i, "]");
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	i += snprintf(bar + i, sizeof(bar) - (size_t)i, "[%s]", info);
	(void)i;
	printf("\033[s\033[1B\r\033[K%s\033[u", bar);
	(void)fflush(stdout);
}

/**
 * @NO{S21E03C01U}
 * @ASIL{B}
 * @brief OTA Upgrade Function
 *
 * @param[in] zip_path: zip package path
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_read g_is_reboot: Automatic restart flag
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
static int32_t ota_update_all_img(const char *zip_path)
{
	int32_t progress = 0;

	uint8_t		    slot = 0;
	uint8_t		    next_slot = 0;
	int32_t		    ret = 0;
	int32_t			mcu_ret = 0;
	otahl_update_result_e result = 0;
	char		    part_name[ARRAY_32] = { 0 };

	ret = otaGetPartition(&slot);
	if (ret < 0) {
		return ret;
	}

	if (slot == 2U) {
		next_slot = 0;
		printf("The slot [%d] to be burned\n", next_slot);
	} else {
		next_slot = (uint8_t)1 - slot;
		printf("The slot [%d] to be burned\n", next_slot);
	}

	ret = otaInitLib();
	if (ret < 0) {
		printf("error:init failed!\n");
		return ret;
	}

	printf("notify mcu to start ota\n");
	mcu_ret = otaNotifyMCU(HL_MCU_START_OTA);
	if(mcu_ret < 0){
		printf("notify mcu to start ota failed, ret is %d\n", mcu_ret);
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}

	ret = otaRequestStart(zip_path, OTA_TOOL);
	if (ret < 0) {
		printf("error: start ota update failed!\n");
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}
	while (otaGetResult() != (int32_t)OTA_UPGRADE_SUCCESS && otaGetResult() != (int32_t)OTA_UPGRADE_FAILED) {
		progress = otaGetProgress();
		//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5.01
		result = (otahl_update_result_e)otaGetResult();
		otaGetUpdatingImageName(part_name, (int)sizeof(part_name));

		if (result == OTA_UPGRADE_FAILED) {
			printf("error: ota update failed!\n");
			ret = -1;
			break;
		}
		OTA_show_Process_Bar(part_name, progress,
				     "OTA is upgrading ...");
		usleep(100 * 1000);
	}

	if (otaGetResult() == (int32_t)OTA_UPGRADE_SUCCESS) {
		printf("notify mcu to post ota\n");
		mcu_ret = otaNotifyMCU(HL_MCU_POST_OTA);
		if(mcu_ret < 0){
			printf("notify mcu to post ota failed, ret is %d\n", mcu_ret);
			ret = -1;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err;
		}
#ifdef OTA_NON_PCV
		if (g_skip_set_partition == true) {
			printf("skipped partition setting.\n");
		} else {
			printf("setting slot to %u\n", next_slot);
			ret = otaSetPartition(next_slot);
			if (ret < 0) {
				printf("error: set partition failed!\n");
				return ret;
			}
		}
#else
		ret = otaSetPartition(next_slot);
		if (ret < 0) {
			printf("error: set partition failed!\n");
			return ret;
		}
#endif
		OTA_show_Process_Bar("OTA DONE", 100, "OTA SUCCESSFULL");
		if (g_is_reboot == true) {
			printf("notify mcu to pre reboot\n");
			mcu_ret = otaNotifyMCU(HL_MCU_PRE_REBOOT);
			if(mcu_ret < 0){
				printf("notify mcu to pre reboot failed, ret is %d\n", mcu_ret);
				ret = -1;
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
				goto err;
			}
			printf("reboot system!\n");
			ota_system_exe("reboot");
		} else {
			printf("ota update success and waiting for reboot!\n");
		}
	}
err:
	if (otaGetResult() != (int32_t)OTA_UPGRADE_SUCCESS) {
		printf("notify mcu to abort ota\n");
		mcu_ret = otaNotifyMCU(HL_MCU_ABORT_OTA);
		if (mcu_ret < 0)
			printf("notify mcu to abort ota failed, ret is %d\n", mcu_ret);
		ret = -1;
	}
	otaDeinitLib();

	return ret;
}

static int32_t otarecovery_command_write(int argc, char **argv) {
	FILE *fp;
	int i;

	if ((fp = fopen(g_ota_force_upgrade_stash, "w")) == NULL) {
		printf("cannot open %s\n", g_ota_force_upgrade_stash);
		return -1;
	}

	for (i = 1; i < argc; i++) {
		(void)fwrite(argv[i], strlen(argv[i]), 1, fp);
		(void)fwrite("\n", 1, 1, fp);
	}

	(void)fclose(fp);
	return 0;
}

static int32_t ota_get_config_values(const char *file_path, char *const ota_dir) {
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
    FILE *file = fopen(file_path, "r");
    if (NULL == file) {
        printf("warning runtime_config not opend\n");
        return -1;
    }

    char line[MAX_LEN_128];
    while (NULL != fgets(line, (int)sizeof(line), file)) {
        if (strncmp(line, "OTA_DEPLOY_DIR=", 15) == 0) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
            (void)sscanf(line + 15, "%s", ota_dir);
			printf("using ota partition %s\n", ota_dir);
			break;
        }
    }

    (void)fclose(file);
    return 0;
}

static int32_t ota_get_ota_mount_path(char *const ota_dir){
    int32_t res;

    res = ota_get_config_values(OTA_RUNTIME_CONFIG, ota_dir);
    if (res) {
        printf("warning %s not function properly\n", __FUNCTION__);
        return -1;
    }
	printf("ota_dir %s\n", ota_dir);

    return 0;
}

static int ota_fetch_force_update_path(char* const force_upgrade_stash){
	int res;
	char ota_path[MAX_LEN_128] = "";
	const char force_path_suffix[]="/ota_tool_force_upgrade";
	res = ota_get_ota_mount_path(ota_path);
	if (res < 0) {
		printf("using default ota force update path\n");
		strcpy(force_upgrade_stash, "/ota");
		strcat(force_upgrade_stash, force_path_suffix);
	} else {
		if (strlen(ota_path) + strlen(force_path_suffix) < (unsigned long)MAX_LEN_128) {
			strcpy(force_upgrade_stash, ota_path);
			strcat(force_upgrade_stash, force_path_suffix);
		} else{
			perror("ota force update path too long\n");
			return -1;
		}
	}
	return 0;
}

/**
 * @NO{S21E03C01U}
 * @ASIL{B}
 * @brief ota_tool main function
 *
 * @param[in] argc: the number of input parameter
 * @param[in] argv:input parameter
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read g_short_options: Short parameter list
 * @data_read g_long_options: Long parameter list
 * @data_read g_is_reboot: Automatic restart flags
 * @data_updated g_is_reboot: Automatic restart flags
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
int main(int argc, char *argv[])
{
	uint8_t	       i = 0;
	uint8_t	       slot = 0;
	int32_t	       opt = 0;
	int32_t	       opt_index = 0;
	uint8_t	       package_num = 0;
	ota_pkg_info_t pkg = { 0 };
	char	       dir_path[ARRAY_256 / 2] = { 0 };
	char	       zip_path[ARRAY_256 * ARRAY_4] = { 0 };
	bool	       sign_check_flag = false;
	bool           is_force = false;
	int32_t	       ret;

	if (argc < 2) {
		show_usage(argv[0]);
		return 0;
	}
	if (argv[1][0] != '-') {
		printf("%s: invalid option -- %s\n", argv[0], argv[1]);
		show_usage(argv[0]);
		return -1;
	}

	ota_fetch_force_update_path(g_ota_force_upgrade_stash);

	while ((opt = getopt_long(argc, argv, g_short_options, g_long_options,
				  &opt_index)) != -1) {
		switch (opt) {
		case (int)'v':
			get_all_version();
			return 0;
		case (int)'b':
			//coverity[misra_c_2012_directive_4_14_violation:SUPPRESS], ## violation reason SYSSW_V_4.14_01
			if (access(g_ota_force_upgrade_stash, R_OK) == 0) {
				if (force_upgrade() < 0) {
					printf("Force upgrade failed\n");
				}
				/* Never reach here */
				return -1;
			}
			if (ota_boot_check() != 0) {
				printf("ota boot check failed\n");
				return -1;
			}
			return 0;
		case (int)'c':
			sign_check_flag = true;
			break;
		case (int)'s':
			if ((NULL != optarg) &&
			    (0 == strcmp(optarg, "0") || 0 == strcmp(optarg, "1"))) {
				ret = otaInitLib();
                //coverity[misra_c_2012_rule_21_7_violation:SUPPRESS], ## violation reason SYSSW_V_21.7_01
				otaSetPartition((uint8_t)atoi(optarg));
				ret = otaDeinitLib();
			} else {
				show_usage(argv[0]);
				return -1;
			}
			return ret;
		case (int)'g':
			if (otaGetPartition(&slot) < 0)
				return -1;
			return 0;
		case (int)'p': {
			if (pkg.num == ARRAY_4) {
				printf("OTA package is too much\n");
				return -1;
			}
			package_num = pkg.num;
			if ((NULL != optarg) && (strlen(optarg) < ARRAY_256)) {
				if (optarg[0] != '/') {
					getcwd(dir_path, sizeof(dir_path));
					(void)snprintf(pkg.info[pkg.num].path,
						 ARRAY_256, "%s/%s", dir_path,
						 optarg);
				} else {
					(void)snprintf(pkg.info[pkg.num].path,
						 ARRAY_256, "%s", optarg);
				}
			} else {
				show_usage(argv[0]);
				return -1;
			}
			pkg.num++;
			break;
		}
		case (int)'i': {
			if ((NULL != optarg) && (strlen(optarg) < ARRAY_256)) {
				if (optarg[0] != '/') {
					getcwd(dir_path, sizeof(dir_path));
					(void)snprintf(
						pkg.info[package_num].signature,
						ARRAY_256, "%s/%s", dir_path,
						optarg);
				} else {
					(void)snprintf(
						pkg.info[package_num].signature,
						ARRAY_256, "%s", optarg);
				}
			} else {
				show_usage(argv[0]);
				return -1;
			}
			break;
		}
		case (int)'n':
			g_is_reboot = false;
			break;
#ifdef OTA_NON_PCV
		case (int)'k':
			g_skip_set_partition = true;
			break;
#endif
		case (int)'f':
			is_force = true;
			break;
		case (int)'h':
			show_usage(argv[0]);
			return 0;
		default:
			show_usage(argv[0]);
			return 0;
		}
	}

	if (is_force) {
		if (otarecovery_command_write(argc, argv) < 0) {
			return -1;
		}

		printf("reboot system to recovery!\n");
		ota_system_exe("reboot recovery");
	}

	if (sign_check_flag == true) {
		for (i = 0; i < pkg.num; i++) {
			if (pkg.info[i].signature[0] != '\0') {
				if (image_sign_check(pkg.info[i].path,
						     pkg.info[i].signature) !=
				    0) {
					printf("%s and %s signature verify failed\n",
					       pkg.info[i].path,
					       pkg.info[i].signature);
					return -1;
				}
			} else {
				printf("%s signature path is empty\n",
				       pkg.info[i].path);
				return -1;
			}
		}
	}

	for (i = 0; i < pkg.num; i++) {
		if (strcmp(pkg.info[i].path, "") != 0) {
			if (strcmp(zip_path, "") != 0) {
				strcat(zip_path, ";");
			}
			strcat(zip_path, pkg.info[i].path);
		}
	}

	return ota_update_all_img(zip_path);
}
