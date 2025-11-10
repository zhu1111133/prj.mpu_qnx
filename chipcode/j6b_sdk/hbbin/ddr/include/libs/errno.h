/**
 * @file        errno.h
 * @brief       Provide error code macro definition
 * @details     Provide error code definitions for return value checking
 * @author      zhipeng.shi@horizon.cc
 * @date        2024-05-16
 * @version     v1.0.0
 * @copyright   Copyright (C) 2024 Horizon Robotics Inc.
 */
#ifndef ERRNO_H_
#define ERRNO_H_

/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/
#define EPERM   1   /* not permitted */
#define ENOENT  2   /* file or directory not found */
#define EIO     5   /* input/output error */
#define ENOMEM  12  /* not enough space */
#define EACCES  13  /* permission denied */
#define EFAULT  14  /* bad address */
#define EBUSY   16  /* resource busy */
#define EEXIST  17  /* file already exists */
#define ENODEV  19  /* device not found */
#define EINVAL  22  /* invalid argument */
#define EDOM    33  /* math argument out of domain of func */
#define ERANGE  34  /* math result not representable */
#define ENOFREQ 35  /* not found frequency */

/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/

/*********************************************************************
 ************************* Function Declaration  *********************
 *********************************************************************/

#endif /* ERRNO_H_ */
