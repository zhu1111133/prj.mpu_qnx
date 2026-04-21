/**
 * @file        sys_spinlock.h
 * @brief       header file for system spinlock
 * @details     include spinlock interface layer driver interface
 * @author      zhipeng.shi@horizon.cc
 * @date        2024-05-16
 * @version     v1.0.0
 * @copyright   Copyright (C) 2024 Horizon Robotics Inc.
 * @NO{S03E04C02}
 * @ASIL{D}
 */
#ifndef SYS_SPINLOCK_H_
#define SYS_SPINLOCK_H_

/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/
typedef signed int *spinlock;

/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/

/*********************************************************************
 ************************* Function Declaration  *********************
 *********************************************************************/
void i_spinlock_init(spinlock *spin);
void i_spinlock_request(spinlock *spin);
void i_spinlock_release(spinlock *spin);

#endif  // SYS_SPINLOCK_H_
