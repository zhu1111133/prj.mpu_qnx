//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <utility>

#include "ara/core/string.h"
#include "ara/core/vector.h"

int main() {
    const auto data = {
        "45", "+45", " -45", "3.14159", "31337 with words", "words and 2", "12345678901",
    };

    for (const ara::core::String& s : data) {
        std::size_t pos{};
        try {
            std::cout << "ara::core::stoi('" << s.c_str() << "'): ";
            const int i{ara::core::stoi(s, &pos)};
            std::cout << i << "; pos: " << pos << '\n';
        } catch (std::invalid_argument const& ex) {
            std::cout << "std::invalid_argument::what(): " << ex.what() << '\n';
        } catch (std::out_of_range const& ex) {
            std::cout << "std::out_of_range::what(): " << ex.what() << '\n';
            const long long ll{ara::core::stoll(s, &pos)};
            std::cout << "ra::core::stoll('" << s << "'): " << ll << "; pos: " << pos << '\n';
        }
    }

    ara::core::Vector<std::pair<const char*, int>> vec{{"11", 2},  {"22", 3},  {"33", 4},  {"77", 8},
                                                       {"99", 10}, {"FF", 16}, {"jJ", 20}, {"Zz", 36}};

    std::cout << "\nCalling with different radixes:\n";
    for (const std::pair<const char*, int>& p : vec) {
        const int i{std::stoi(p.first, nullptr, p.second)};
        std::cout << "std::stoi('" << p.first << "', " << p.second << "): " << i << '\n';
    }
}
