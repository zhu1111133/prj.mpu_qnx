/**
 * @file hb_zip.h
 *
 * @NO{S21E03C04U}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */
#ifndef __OTASERVICE_HB_ZIP_H__
#define __OTASERVICE_HB_ZIP_H__
#include <stdio.h>
#include <stdint.h>
#include "unzip.h"

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Get the uncompressed size of the zip file
 *
 * @param[in] zipfile: zip file path
 * @param[in] img_size: image file size
 *
 * @retval other: the uncompressed size of the zip file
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
int64_t hb_get_zip_size(const char *zipfile, uint64_t *size);

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Extract a file from a zip package
 *
 * @param[in] src: zip file path
 * @param[in] dest: decompression directory
 * @param[in] file_name: file name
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
int32_t hb_uncompress_one(const char *src, const char *dest,
			  const char *file_name);

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Unzip file from src to dest
 *
 * @param[in] src: zip file path
 * @param[in] dest: decompression directory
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
int32_t hb_uncompress(const char *src, const char *dest);

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Get the size of all zip file in the zip file
 *
 * @param[in] path: zip file path
 *
 * @retval other: file size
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
int64_t hb_all_image_size(const char *path);

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Check whether there is a image file in the zip file
 *
 * @param[in] zipfile:zip file path
 * @param[in] file_name: image file name
 *
 * @retval =0: unfind
 * @retval =1: find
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
int32_t hb_zip_has_file(const char *zipfile, const char *file_name);

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Get the size of the largest zip file in the zip file
 *
 * @param[in] path: zip file path
 *
 * @retval other: file size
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
int64_t hb_get_max_zip_size(const char *path);

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Create a multi-level directory
 *
 * @param[in] newdir: directory path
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
int makedir(const char *newdir);

void change_data_of_file(const char *filename, uLong dosdate, tm_unz tmu_date);

#endif // __OTASERVICE_HB_ZIP_H__
