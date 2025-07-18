/**
 * @file        string.h
 * @brief       header file string.h
 * @details     header file string.h
 * @author      peng.liu@horizon.ai
 * @date        2024-05-16
 * @version     v1.0.0
 * @copyright   Copyright (C) 2024 Horizon Robotics Inc.
 */
#ifndef STRING_H_
#define STRING_H_

/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/
#include <stddef.h>

//#define CONFIG_MEM_USE_EDA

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
 * @brief The strlen() function calculates the length of the string s, excluding the terminating null byte ('\0').
 * @param s pointer of caculate string
 * @return The strlen() function returns the number of bytes in the string s.
 */
size_t strlen(const char *s);

#if 0
/**
 * @brief The memset() function fills the first n bytes of the memory area pointed to by s with the constant byte c.
 * @param s Start address of memory set
 * @param c memory set character
 * @param n memory set length
 * @return The memset() function returns a pointer to the memory area s.
 */
void *memset(void *s, int c, size_t n);
#endif


/**
 * @brief The memcpy() function copies n bytes from memory area src to memory area dest.  The memory areas must not
 * overlap.  Use memmove(3) if the memory areas do overlap.
 * @param dest memory copy destination
 * @param src memory copy source
 * @param n memory copy length
 * @return The memcpy() function returns a pointer to dest.
 */
void *memcpy(void *dest, const void *src, size_t n);


#if defined(CONFIG_MEM_USE_EDA)
void *memset_ddr_len(void *dest, int c, size_t size, int byte_len);
void *memcpy_ddr_len(void *dest, const void *src, size_t size, int byte_len);
#endif

#endif /* STRING_H_ */
