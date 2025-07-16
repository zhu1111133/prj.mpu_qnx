//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2024 ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef ARA_CORE_MOCK_ABORT_H
#define ARA_CORE_MOCK_ABORT_H

#include <gmock/gmock.h>

namespace ara
{
namespace core
{
namespace mock
{
class Mock_Abort
{
public:
    MOCK_METHOD1(Abort, void(const char*));
};

} // namespace mock
} // namespace core
} // namespace ara

#endif // ARA_CORE_MOCK_ABORT_H
