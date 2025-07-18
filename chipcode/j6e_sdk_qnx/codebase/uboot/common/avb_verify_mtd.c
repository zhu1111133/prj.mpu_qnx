#include <avb_verify.h>
#include <blk.h>
#include <fastboot.h>
#include <image.h>
#include <malloc.h>
#include <part.h>
#include <tee.h>
#include <tee/optee_ta_avb.h>
#include <mtd.h>
#include <linux/mtd/mtd.h>

struct mtd_avb_info {
	struct AvbOpsData ops_data;
	struct hb_avb_if_info *info;
	struct mtd_info *mtd;
};

#define OPS_TO_INFO(ops)					\
	container_of(ops, struct mtd_avb_info, ops_data.ops)

/**
 * ============================================================================
 * AVB 2.0 operations
 * ============================================================================
 */

static struct mtd_info *mtd_get_partition_level(
	struct mtd_info *mtd, const char *partition, int level)
{
	struct mtd_info *part;
	struct mtd_info *out;

	list_for_each_entry(part, &mtd->partitions, node) {
		if (!strcmp(part->name, partition))
			return part;

		out = mtd_get_partition_level(part, partition, level + 1);
		if (out)
			return out;
	}

	return NULL;
}

static struct mtd_info *mtd_get_partition(struct mtd_info **mtd,
					const char *partition)
{
	if (!mtd || !(*mtd)) {
		/* Ensure all devices (and their partitions) are probed */
		mtd_probe_devices();

		*mtd = get_mtd_device(NULL, 0);
		if (IS_ERR_OR_NULL(*mtd)) {
			*mtd = NULL;
			pr_err("Failed to get mtd device\n");
			return NULL;
		}
		put_mtd_device(*mtd);
	}

	return mtd_get_partition_level(*mtd, partition, 1);
}

static AvbIOResult mtd_byte_io(AvbOps *ops,
			const char *partition,
			s64 offset,
			size_t num_bytes,
			void *buffer,
			size_t *out_num_read,
			enum mmc_io_type io_type)
{
	struct mtd_avb_info *info = OPS_TO_INFO(ops);
	struct mtd_info *part = mtd_get_partition(&info->mtd, partition);
	u64 start_offset;
	int ret;

	if (!partition || !buffer || io_type > IO_WRITE)
		return AVB_IO_RESULT_ERROR_IO;

	if (!part)
		return AVB_IO_RESULT_ERROR_NO_SUCH_PARTITION;

	start_offset = offset < 0 ? part->size + offset : offset;
        if (io_type == IO_READ) {
		ret = mtd_read(part, start_offset, num_bytes, out_num_read, buffer);
        } else {
		ret = mtd_write(part, start_offset, num_bytes, out_num_read, buffer);
	}

	if (ret)
		return AVB_IO_RESULT_ERROR_IO;

	return AVB_IO_RESULT_OK;
}

/**
 * read_from_partition() - reads @num_bytes from  @offset from partition
 * identified by a string name
 *
 * @ops: contains AVB ops handlers
 * @partition_name: partition name, NUL-terminated UTF-8 string
 * @offset: offset from the beginning of partition
 * @num_bytes: amount of bytes to read
 * @buffer: destination buffer to store data
 * @out_num_read:
 *
 * @return:
 *      AVB_IO_RESULT_OK, if partition was found and read operation succeed
 *      AVB_IO_RESULT_ERROR_IO, if i/o error occurred from the underlying i/o
 *            subsystem
 *      AVB_IO_RESULT_ERROR_NO_SUCH_PARTITION, if there is no partition with
 *      the given name
 */
static AvbIOResult read_from_partition(AvbOps *ops,
				       const char *partition_name,
				       s64 offset_from_partition,
				       size_t num_bytes,
				       void *buffer,
				       size_t *out_num_read)
{
	return mtd_byte_io(ops, partition_name, offset_from_partition,
			   num_bytes, buffer, out_num_read, IO_READ);
}

/**
 * write_to_partition() - writes N bytes to a partition identified by a string
 * name
 *
 * @ops: AvbOps, contains AVB ops handlers
 * @partition_name: partition name
 * @offset_from_partition: offset from the beginning of partition
 * @num_bytes: amount of bytes to write
 * @buf: data to write
 * @out_num_read:
 *
 * @return:
 *      AVB_IO_RESULT_OK, if partition was found and read operation succeed
 *      AVB_IO_RESULT_ERROR_IO, if input/output error occurred
 *      AVB_IO_RESULT_ERROR_NO_SUCH_PARTITION, if partition, specified in
 *            @partition_name was not found
 */
static AvbIOResult write_to_partition(AvbOps *ops,
				      const char *partition_name,
				      s64 offset_from_partition,
				      size_t num_bytes,
				      const void *buffer)
{
	return mtd_byte_io(ops, partition_name, offset_from_partition,
			   num_bytes, (void *)buffer, NULL, IO_WRITE);
}

/**
 * get_unique_guid_for_partition() - gets the GUID for a partition identified
 * by a string name
 *
 * @ops: contains AVB ops handlers
 * @partition: partition name (NUL-terminated UTF-8 string)
 * @guid_buf: buf, used to copy in GUID string. Example of value:
 *      527c1c6d-6361-4593-8842-3c78fcd39219
 * @guid_buf_size: @guid_buf buffer size
 *
 * @return:
 *      AVB_IO_RESULT_OK, on success (GUID found)
 *      AVB_IO_RESULT_ERROR_IO, if incorrect buffer size (@guid_buf_size) was
 *             provided
 *      AVB_IO_RESULT_ERROR_NO_SUCH_PARTITION, if partition was not found
 */
static AvbIOResult get_unique_guid_for_partition(AvbOps *ops,
						const char *partition,
						char *guid_buf,
						size_t guid_buf_size)
{
	static const char fake_guid[] = "00000000-0000-0000-0000-000000000000";
	if (guid_buf_size < sizeof(fake_guid)) {
		printf("guid_buf_size %ld < fack_guid size %ld\n", guid_buf_size, sizeof(fake_guid));
		return AVB_IO_RESULT_ERROR_OOM;
	}
	memcpy(guid_buf, fake_guid, sizeof(fake_guid));
	guid_buf[guid_buf_size - 1 ] = '\0';

	return AVB_IO_RESULT_OK;
}

/**
 * get_size_of_partition() - gets the size of a partition identified
 * by a string name
 *
 * @ops: contains AVB ops handlers
 * @partition: partition name (NUL-terminated UTF-8 string)
 * @out_size_num_bytes: returns the value of a partition size
 *
 * @return:
 *      AVB_IO_RESULT_OK, on success (GUID found)
 *      AVB_IO_RESULT_ERROR_INSUFFICIENT_SPACE, out_size_num_bytes is NULL
 *      AVB_IO_RESULT_ERROR_NO_SUCH_PARTITION, if partition was not found
 */
static AvbIOResult get_size_of_partition(AvbOps *ops, const char *partition,
                                         u64 *out_size_num_bytes)
{
	struct mtd_avb_info *info = OPS_TO_INFO(ops);
	struct mtd_info *part = mtd_get_partition(&info->mtd, partition);

	if (!out_size_num_bytes)
		return AVB_IO_RESULT_ERROR_INSUFFICIENT_SPACE;

	if (!part)
		return AVB_IO_RESULT_ERROR_NO_SUCH_PARTITION;

	*out_size_num_bytes = part->size;

	return AVB_IO_RESULT_OK;
}

static AvbIOResult get_preloaded_partition (AvbOps* ops,
                                         const char* partition,
                                         size_t num_bytes,
                                         uint8_t** out_pointer,
                                         size_t* out_num_bytes_preloaded)
{
    void *buffer;

    buffer = (void *)env_get_ulong("kernel_addr_r", 16, 0);
    *out_pointer = buffer;
    return ops->read_from_partition(ops, partition, 0, num_bytes, buffer,
                           out_num_bytes_preloaded);
}


/**
 * ============================================================================
 * AVB2.0 AvbOps alloc/initialisation/free
 * ============================================================================
 */
static int mtd_avb_opsdata_alloc(struct AvbOpsData **ops,
				const char *if_typename, int boot_device)
{
	struct mtd_info *mtd;
	struct mtd_avb_info *info;

	if (strcmp(if_typename, "mtd")) {
		return -EINVAL;
	}

	/* Ensure all devices (and their partitions) are probed */
	mtd_probe_devices();

	mtd = get_mtd_device(NULL, boot_device);
	if (!mtd) {
		printf("Failed to get mtd device\n");
		return -ENODEV;
	}
	put_mtd_device(mtd);

        info = avb_calloc(sizeof(*info));
	if (!info)
		return -ENOMEM;

	info->ops_data.if_type = HB_IF_TYPE_MTD;
	info->mtd = mtd;

	info->ops_data.ops.read_from_partition = read_from_partition;
	info->ops_data.ops.write_to_partition = write_to_partition;
	info->ops_data.ops.get_unique_guid_for_partition =
		get_unique_guid_for_partition;
	info->ops_data.ops.get_size_of_partition = get_size_of_partition;
	info->ops_data.ops.get_preloaded_partition = get_preloaded_partition;

	*ops =  &info->ops_data;

	return 0;
}

HB_AVB_IF_INFO(mtd, mtd_avb_opsdata_alloc);
