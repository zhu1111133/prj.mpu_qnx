/**
 *  Horizon Robotics
 *
 *  Copyright (C) 2022 Horizon Robotics Inc.
 *  All rights reserved.
 *
 * @file        crc32.h
 * @brief       caculate crc32
 * @details     caculate crc32
 * @todo        Pending Reviews
 * @author      shaobo.zhu@horizon.ai
 * @date        2022-7-13
 * @version     v0.0.1
 */
#ifndef HB_CRC32_H_
#define HB_CRC32_H_

/* compute CRC using C function
 *
 * @crc: previous accumulated CRC
 * @buf: buffer base address
 * @len: the size of the buffer
 *
 * Return calculated CRC value
 */
unsigned long hb_crc32(unsigned long crc, const unsigned char *buf, unsigned int len);

#endif /* CRC32_H_ */

