/**
* @swcomponent macro
* @{
* @file        macro.h
* @brief       Print Macro during compile
* @copyright   (C) 2020 Robert Bosch GmbH.
*              The reproduction, distribution and utilization of this file as
*              well as the communication of its contents to others without express
*              authorization is prohibited. Offenders will be held liable for the
*              payment of damages. All rights reserved in the event of the grant
*              of a patent, utility model or design.
* @}
**/
#ifndef _MACRO_PRINTER_H_
#define _MACRO_PRINTER_H_
#define MACRO2STR(macro) #macro
#define PRINT_MACRO(x) #x "=" MACRO2STR(x)

#endif /* _MACRO_PRINTER_H_ */
