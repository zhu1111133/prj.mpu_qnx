/**
 *  Horizon Robotics
 *
 *  Copyright (C) 2022 Horizon Robotics Inc.
 *  All rights reserved.
 *
 * @file        images.h
 * @brief       header file template
 * @details     header file to reference
 * @todo        Pending Reviews
 * @author      peng.liu@horizon.ai
 * @date        2022-2-22
 * @version     v0.0.1
 */
#ifndef PHARSE_H_
#define PHARSE_H_

/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/
#include <stdint.h>
#include <stdbool.h>
#include <libxml/parser.h>

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/

/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/

/*********************************************************************
 ************************* Function Declaration  *********************
 *********************************************************************/
bool xml_analysis_img_layout(char *name);

bool xml_analysis_file_info(char *name);

bool xml_analysis_cmd_info(char *xml_name);

#endif /*PHARSE_H_*/
