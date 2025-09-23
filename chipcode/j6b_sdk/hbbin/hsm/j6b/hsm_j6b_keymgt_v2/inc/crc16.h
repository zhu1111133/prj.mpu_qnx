/**
 *  Horizon Robotics
 *
 *  Copyright (C) 2022 Horizon Robotics Inc.
 *  All rights reserved.
 *
 * @file        crc16.h
 * @brief       caculate crc16
 * @details     caculate crc16
 * @todo        Pending Reviews
 * @author      peng.liu@horizon.ai
 * @date        2022-3-16
 * @version     v0.0.1
 */
#ifndef CRC16_H_
#define CRC16_H_

/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/

/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/

/*********************************************************************
 ************************* Function Declaration  *********************
 *********************************************************************/
/**
 * @brief Xmodem recieve data
 * @param buf caculate data start address
 * @param len caculate data length
 * @return
 *        crc   CRC value
 */
unsigned short crc16_ccitt(const void *buf, int len);

#endif /* CRC16_H_ */
