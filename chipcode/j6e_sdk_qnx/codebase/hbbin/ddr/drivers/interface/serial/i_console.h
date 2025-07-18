/**
 * @file        i_console.h
 * @brief       interface layer header file for console
 * @details     None
 * @author      zhipeng.shi@horizon.cc
 * @date        2024-05-16
 * @version     v1.0.0
 * @copyright   Copyright (C) 2024 Horizon Robotics Inc.
 * @NO{S03E04C02}
 * @ASIL{D}
 */
#ifndef I_CONSOLE_H_
#define I_CONSOLE_H_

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
 * @brief writes the character c, cast to an unsigned char, to stream.
 * @param ch the write character c
 * @param f stream
 * @return return the character written as an unsigned char cast to an int or EOF on error.
 */
unsigned char fputc(unsigned char ch);

#endif  // I_CONSOLE_H_
