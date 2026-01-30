/*
 * Horizon Robotics
 *
 *  Copyright (C) 2022 Horizon Robotics Inc.
 *  All rights reserved.
 *
 */
#ifndef HASH_H_
#define HASH_H_

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Calculate crc32 value for the valid image area of the input frame buffer
 *  @param buf Points to the memory of the input frame buffer
 *  @param bx Start x in bytes of the valid image area
 *  @param by Start y in lines of the valid image area
 *  @param bw Width in bytes of the valid image area
 *  @param bh Height in lines of the valid image area
 *  @param stride Total bytes per line of the frame buffer
 *  @param init_val CRC initial value
 *  @param xor_val CRC result xor value
 *  @return The crc32 value on success, 0 on failure
 */
uint32_t hash_frame_crc32(const void *buf, uint32_t bx, uint32_t by, uint32_t bw, uint32_t bh,
			  uint32_t stride, uint32_t init_val, uint32_t xor_val);

/** @brief Calculate crc32 value for the continuous buffer
 *  @param buf Points to the memory of the input frame buffer
 *  @param buf_size The buffer size
 *  @param init_val CRC initial value
 *  @param xor_val CRC result xor value
 *  @return The crc32 value on success, 0 on failure
 */
uint32_t hash_buffer_crc32(const void *buf, size_t buf_size, uint32_t init_val, uint32_t xor_val);

/** @brief Calculate md5 value for the valid content of input raw buffer
 *  @param result Points to the calculated md5 string buffer
 *  @param result_size Size in bytes of the md5 string buffer
 *  @param buf Points to the memory of input raw image
 *  @param bx Start x in bytes of the valid image area
 *  @param by Start y in lines of the valid image area
 *  @param bw Width in bytes of the valid image area
 *  @param bh Height in lines of the valid image area
 *  @param stride Total bytes per line of the frame buffer
 *  @return The md5 string on success, NULL on failure
 */
char *hash_frame_md5(char *result, size_t result_size, const void *buf, uint32_t bx, uint32_t by,
		     uint32_t bw, uint32_t bh, uint32_t stride);

/** @brief Calculate md5 value for continuous buffer
 *  @param result Points to the calculated md5 string buffer
 *  @param result_size Byte size of the md5 string buffer
 *  @param buf Points to the memory of input raw image
 *  @param buf_size The buffer size
 *  @return The md5 string on success, NULL on failure
 */
char *hash_buffer_md5(char *result, size_t result_size, const void *buf, size_t buf_size);

uint16_t hash_buffer_crc16_256(const void *buf, size_t buf_size, uint16_t init_val, uint16_t xor_val);

#ifdef __cplusplus
}
#endif

#endif // HASH_H_
