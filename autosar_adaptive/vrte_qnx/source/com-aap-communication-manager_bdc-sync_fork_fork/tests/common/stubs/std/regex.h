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
#ifndef STUB_REGEX_H
#define STUB_REGEX_H

#include "mocks/std/Mock_regex.hpp"

#include <memory>
#include <regex>

namespace std
{
inline namespace stub
{
std::unique_ptr<Mock_regex> Mock_Regex_ptr;

class stub_regex : public std::basic_regex<char>
{
public:
    stub_regex(const char* s, flag_type f) : std::basic_regex<char>(s, f)
    {
        Mock_Regex_ptr->construct(s, f);
    }
};
} // namespace stub
} // namespace std
#endif // STUB_REGEX_H
