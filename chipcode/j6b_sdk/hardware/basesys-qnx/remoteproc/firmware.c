
#include "firmware.h"

#define FW_PATH_SIZE				(256U)

static char fw_path_para[FW_PATH_SIZE];

static const char * const fw_path[] = {
	fw_path_para,
	// "/lib/firmware/updates/" UTS_RELEASE,
	"/lib/firmware/updates",
	// "/lib/firmware/" UTS_RELEASE,
	"/lib/firmware",
	"/usr/bin",
	"/qnx6fs"
};

int hb_set_fw_path(const char *path)
{
	uint32_t path_len = 0;

	if (NULL == path) {
		osal_pr_err("%s: path is null\n", __func__);
		return -EINVAL;
	}

	path_len = strlen(path);

	if (path_len >= FW_PATH_SIZE) {
		osal_pr_err("%s: path length overflow %d.\n", __func__, FW_PATH_SIZE);
		return -E2BIG;
	}

	strncpy(fw_path_para, path, FW_PATH_SIZE);

	return 0;
}

int hb_get_fw_path(char *path)
{
	if (NULL == path) {
		osal_pr_err("%s: path is null\n", __func__);
		return -EINVAL;
	}

	(void)strncpy(path, fw_path_para, FW_PATH_SIZE);

	return 0;
}

void release_firmware(const struct firmware *fw)
{
	if (fw) {
		if (fw->data)
			osal_free((void *)fw->data);

		osal_kfree((void *)fw);
	}
}

static ssize_t _read_file(int fd, void *buf, ssize_t file_size)
{
	ssize_t copied;
	int ret;

	if (!buf || !file_size)
		return -EINVAL;

	copied = 0;
	while (copied < file_size) {
		ssize_t bytes;
		size_t wanted = file_size - copied;

		bytes = read(fd, buf + copied, wanted);
		if (bytes < 0) {
			osal_pr_err("read file error: ret:%ld\n", bytes);
			return bytes;
		}

		if (bytes == 0)
			break;
		copied += bytes;
	}

	if (copied < file_size) {
		osal_pr_err("read file error: read size:%ld, need:%ld\n", copied, file_size);
		return copied;
	}

	return file_size;
}

int request_firmware(const struct firmware **firmware_p,
			const char *name, struct device *device)
{
	struct firmware *firmware = NULL;
	char *fw_data = NULL;
	ssize_t fw_size = 0;
	ssize_t read_size = 0;
	int i = 0;
	int fd = 0;
	int len;
	int ret = 0;
	char path[FW_PATH_SIZE] = {0};

	*firmware_p = firmware = osal_kzalloc(sizeof(*firmware), OSAL_KMALLOC_KERNEL);
	if (!firmware) {
		dev_err(device, "%s: kmalloc(struct firmware) failed\n",
			__func__);
		return -ENOMEM;
	}

	for (i = 0; i < ARRAY_SIZE(fw_path); i++) {
		size_t file_size = 0;
		size_t *file_size_ptr = NULL;
		struct stat f_stat;

		/* skip the unset customized path */
		if (!fw_path[i][0])
			continue;

		len = snprintf(path, sizeof(path), "%s/%s", fw_path[i], name);
		if (len >= sizeof(path)) {
			ret = -ENAMETOOLONG;
			break;
		}

		path[sizeof(path) - 1] = '\0';

		if (access(path, F_OK) != 0) {
			osal_pr_info("%s is not exist!\n", path);
			continue;
		}

		if (stat(path, &f_stat) != 0) {
			osal_pr_info("%s stat error! %s\n", path, strerror(errno));
			continue;
		}

		fw_size = f_stat.st_size;
		osal_pr_info("firmware:%s, size:%ld\n", path, fw_size);

		fw_data = osal_malloc(fw_size);
		if (!fw_data) {
			osal_pr_err("No memory left. size:%lu\n", fw_size);
			continue;
		}

		fd = open(path, O_RDONLY);
		if (fd <= 0) {
			osal_pr_info("firmware:%s, open error,fd:%d\n", path, fd);
			osal_free(fw_data);
			continue;
		}

		read_size = _read_file(fd, fw_data, fw_size);

		close(fd);

		if (read_size == fw_size) {
			osal_pr_info("firmware %s read ok!\n", path);
			break;
		}
		osal_pr_err("read file %s error! read size:%d, need size:%ld\n", path, read_size, fw_size);
		osal_free(fw_data);
	}

	if (i == ARRAY_SIZE(fw_path)) {
		osal_pr_err("request_firmware fail\n");
		osal_kfree(firmware);
		return -ENODEV;
	}
	// firmware->priv = fw_priv;
	firmware->size = fw_size;
	firmware->data = fw_data;

	return 0;
}
