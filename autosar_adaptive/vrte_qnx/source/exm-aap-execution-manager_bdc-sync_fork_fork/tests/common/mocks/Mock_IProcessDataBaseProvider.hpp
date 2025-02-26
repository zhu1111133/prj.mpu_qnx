//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
//
/// @file   Mock_IProcessDataBaseProvider.hpp
/// @brief  Definition of class Mock_IProcessDataBaseProvider
//====================================================================================

#ifndef _MOCK_IPROCESSDATABASEPROVIDER_HPP_
#define _MOCK_IPROCESSDATABASEPROVIDER_HPP_

#include "gmock/gmock.h"

#include "IProcessDataBaseProvider.hpp"

namespace exm
{
namespace testing
{

/// @brief class definition Mock_IProcessDataBaseProvider
///
/// Mocking class IProcessDataBaseProvider

class Mock_IProcessDataBaseProvider : public pdbp::IProcessDataBaseProvider
{
public:
    MOCK_METHOD(ara::core::Result<void>, Init, (), (noexcept));
    MOCK_METHOD(ara::core::Result<void>, WriteProcessDataBase, (), (noexcept));
    MOCK_METHOD(ara::core::Result<void>, CleanProcessDataBase, (), (noexcept));
    MOCK_METHOD(bool, AppendProcessWithId, (const utils::PmrString& f_processArPath, const exm::AppInstId f_processId), (noexcept));
    MOCK_METHOD(
            bool,
            AppendFuncGroupStateWithId,
            (const utils::PmrString& f_funcGroupStateArPath, const int16_t f_funcGroupStateId),
            (noexcept));
};

} // namespace testing
} // namespace exm

#endif
