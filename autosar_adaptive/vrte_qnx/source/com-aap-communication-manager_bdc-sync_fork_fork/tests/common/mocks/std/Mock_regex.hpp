//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================
#ifndef MOCK_REGEX_HPP
#define MOCK_REGEX_HPP

#include "gmock/gmock.h"
#include <regex>

namespace std
{
inline namespace mock
{
class Mock_regex
{
public:
    MOCK_METHOD2(construct, void(const char*, std::basic_regex<char>::flag_type));
};

} // namespace mock
} // namespace std

#endif // MOCK_REGEX_HPP
