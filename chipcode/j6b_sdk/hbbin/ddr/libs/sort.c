/**
 * @file        sort.c
 * @brief       sort related interface
 * @details     sample sort interface
 * @author      zhipeng.shi@horizon.cc
 * @date        2024-05-16
 * @version     v1.0.0
 * @copyright   Copyright (C) 2024 Horizon Robotics Inc.
 * @NO{S03E04C02}
 * @ASIL{D}
 */

/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

/*********************************************************************
 ************************* Function Declaration  *********************
 *********************************************************************/

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/

/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/

/*********************************************************************
 *************************** Global Variable  ************************
 *********************************************************************/

/*********************************************************************
 ************************* Function Definition  **********************
 *********************************************************************/
/**
 * @NO{S03E04C02I0003}
 * @ASIL{D}
 * @brief Sort array
 * @param[out] arr: Array to be sorted
 * @param[in] arr_size: Array element number
 * @param[in] is_increase: Increase or Decrease sort
 * @return None
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
void sort_arr(uint32_t *arr, uint8_t arr_size, bool is_increase)
{
	uint8_t i;
	uint8_t j;
	uint32_t tmp_v;

	for(i = 1; i < arr_size; i++) {
		for(j = (arr_size - 1); j >= i; j--) {
			if (is_increase ? (arr[j] < arr[j-1]) : (arr[j] > arr[j-1])) {
					tmp_v = arr[j-1];
					arr[j-1] = arr[j];
					arr[j] = tmp_v;
			}
		}
	}
}
