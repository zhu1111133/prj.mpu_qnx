//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/ara/diag/meta_info.h
/// @brief     Header for ara::diag::MetaInfo class
/// @copyright Robert Bosch GmbH 2022
/// @author    VRTE StM Team
//
//=============================================================================
#ifndef META_INFO_H_INCLUDED
#define META_INFO_H_INCLUDED

namespace ara
{
namespace diag
{

/// @brief: Header for ara::diag::MetaInfo class. It is only used to be able to construct a MetaInfo object
/// and be used in EcuResetRequest UT

class MetaInfo
{
public:
    MetaInfo() = default;

    ~MetaInfo() = default;
};
}  // namespace diag
}  // namespace ara

#endif  // META_INFO_H_INCLUDED
