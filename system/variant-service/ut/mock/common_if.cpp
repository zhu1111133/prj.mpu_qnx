/*
 * Copyright (c) 2020, NVIDIA CORPORATION.  All rights reserved.
 *
 * NVIDIA CORPORATION and its licensors retain all intellectual property
 * and proprietary rights in and to this software, related documentation
 * and any modifications thereto.  Any use, reproduction, disclosure or
 * distribution of this software and related documentation without an express
 * license agreement from NVIDIA CORPORATION is strictly prohibited.
 */

/**
 * @file common_if.h
 * @brief <b> Header file for common interfaces to MCU </b>
 *
 * File contains data types and API declarations for
 * MCU common interface library.
 */

/*==================[inclusions]==============================================*/
#include "common_if.h"

int mock_mcu_flag = 0;

CommonIf_RET_Types MCU_CommonIf_GetActive_BootChain(CommonIf_Tegra_Device_ID Tegra_id, U8 *ActiveBootChain)
{
    if (mock_mcu_flag == 1)
    {
        *ActiveBootChain = 0x00;
    }
    else if (mock_mcu_flag == 2)
    {
        *ActiveBootChain = 0x01;
    }
    return 0;
}
