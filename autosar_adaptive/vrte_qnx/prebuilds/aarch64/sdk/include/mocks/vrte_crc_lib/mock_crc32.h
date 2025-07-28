//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/mocks/vrte_crc_lib/mock_crc32.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Maurizio Lanza (lma1mi)
/// @version
/// @remarks

#ifndef UCM_AAP_PROCESSING_VRTE_TESTS_VRTE_UT_MOCKS_ARA_CRYPTO_MOCK_CRC32_H_
#define UCM_AAP_PROCESSING_VRTE_TESTS_VRTE_UT_MOCKS_ARA_CRYPTO_MOCK_CRC32_H_
#include <vrte_crc_lib/Std_Types.h>
#include <vrte_crc_lib/Crc_Cfg.h>

inline uint8 Crc_CalculateCRC8(const uint8* , uint32 , uint8 , boolean )
{
    return 0;
}

inline uint8 Crc_CalculateCRC8H2F(const uint8* , uint32 , uint8 , boolean )
{
    return 0;
}

inline uint16 Crc_CalculateCRC16(const uint8* , uint32 , uint16 , boolean )
{
    return 0;
}

inline uint32 Crc_CalculateCRC32(const uint8* , uint32 , uint32 , boolean )
{
    return 0;
}

inline uint32 Crc_CalculateCRC32P4(const uint8* , uint32 , uint32 , boolean )
{
    return 0;
}

inline uint64 Crc_CalculateCRC64(const uint8* , uint32 , uint64 , boolean )
{
    return 0;
}


#endif  //UCM_AAP_PROCESSING_VRTE_TESTS_VRTE_UT_MOCKS_ARA_CRYPTO_MOCK_CRC32_H_
