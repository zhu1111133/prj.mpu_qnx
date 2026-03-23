/**
 * @file        ffs.h
 * @brief       Provide find bit related interface
 * @details     Provide find bit related interface
 * @author      zhipeng.shi@horizon.cc
 * @date        2024-05-16
 * @version     v1.0.0
 * @copyright   Copyright (C) 2024 Horizon Robotics Inc.
 */
#ifndef FFS_H_
#define FFS_H_

/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/
#include <errno.h>

/*********************************************************************
 ************************* Function Declaration  *********************
 *********************************************************************/

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/

/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/
/**
 * __ffs - find first bit in 32bit data.
 * @word: The word to search
 * @return non-negative number if success otherwise -EINVAL if failed
 *
 * Undefined if no bit exists, so code should check against 0 first.
 */
static __always_inline int8_t ffs_32(unsigned int word)
{
	int num = 0;

	if (0x0 == word)
		return -EINVAL;

	if ((word & 0xffff) == 0) {
		num += 16;
		word >>= 16;
	}
	if ((word & 0xff) == 0) {
		num += 8;
		word >>= 8;
	}
	if ((word & 0xf) == 0) {
		num += 4;
		word >>= 4;
	}
	if ((word & 0x3) == 0) {
		num += 2;
		word >>= 2;
	}
	if ((word & 0x1) == 0)
		num += 1;
	return num;
}

#endif // FFS_H_
