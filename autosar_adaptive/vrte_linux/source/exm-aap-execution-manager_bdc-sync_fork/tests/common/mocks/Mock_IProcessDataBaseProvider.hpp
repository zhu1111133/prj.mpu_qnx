//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file   Mock_IProcessDataBaseProvider.hpp
/// @brief  Definition of class Mock_IProcessDataBaseProvider
//=============================================================================

#ifndef _MOCK_IPROCESSDATABASEPROVIDER_HPP_
#define _MOCK_IPROCESSDATABASEPROVIDER_HPP_

#include "gmock/gmock.h"

#include "IProcessDataBaseProvider.hpp"

namespace exm {
namespace testing {

/// @brief class definition Mock_IProcessDataBaseProvider
///
/// Mocking class IProcessDataBaseProvider

class Mock_IProcessDataBaseProvider : public pdbp::IProcessDataBaseProvider
{
public:
    MOCK_METHOD(ara::core::Result<void>, Init, (), (noexcept));
    MOCK_METHOD(ara::core::Result<void>, WriteProcessDataBase, (), (noexcept));
    MOCK_METHOD(ara::core::Result<void>, CleanProcessDataBase, (), (noexcept));
    MOCK_METHOD(bool, AppendProcessWithId,
        (const ara::core::String& f_processArPath, const exm::AppInstId f_processId), (noexcept));
    MOCK_METHOD(bool, AppendFuncGroupStateWithId,
        (const ara::core::String& f_funcGroupStateArPath, const int16_t f_funcGroupStateId), (noexcept));
};

}} // namespaces

#endif
