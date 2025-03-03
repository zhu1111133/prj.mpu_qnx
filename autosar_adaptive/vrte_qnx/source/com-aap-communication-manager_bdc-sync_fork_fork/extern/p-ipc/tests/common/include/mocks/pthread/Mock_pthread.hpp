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

#ifndef MOCK_PTHREAD_HPP
#define MOCK_PTHREAD_HPP

#include <gmock/gmock.h>

namespace pthread
{
namespace mock
{
class Mock_pthread
{
public:
    MOCK_METHOD0(pthread_join_, int());
    MOCK_METHOD0(pthread_create_, int());
    MOCK_METHOD1(pthread_attr_init, int(pthread_attr_t*));
    MOCK_METHOD2(pthread_attr_setstacksize, int(pthread_attr_t*, size_t));
    MOCK_METHOD1(pthread_setname_np_, int(const char*));
};
} // namespace mock
} // namespace pthread

#endif // MOCK_PTHREAD_HPP