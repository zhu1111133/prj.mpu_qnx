// =============================================================================================
// C O P Y R I G H T
// ---------------------------------------------------------------------------------------------
/// (c) 2023-2024 by Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
// =============================================================================================

#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <utility>

#include "ara/core/pmr/safe_memory_resource.h"
#include "ara/core/string.h"
#include "ara/core/vector.h"

/// @brief String demonstration
///
/// This is a small example that demonstrates how to use the ara::core::String in general.
///
/// The expected output of the example looks as follows:
///
/// ara::core::stoi('45'): 45; pos: 2
/// ara::core::stoi('+45'): 45; pos: 3
/// ara::core::stoi(' -45'): -45; pos: 4
/// ara::core::stoi('3.14159'): 3; pos: 1
/// ara::core::stoi('31337 with words'): 31337; pos: 5
/// ara::core::stoll('12345678901'): 12345678901; pos: 11
///
/// Calling with different radixes:
/// std::stoi('11', 2): 3
/// std::stoi('22', 3): 8
/// std::stoi('33', 4): 15
/// std::stoi('77', 8): 63
/// std::stoi('99', 10): 99
/// std::stoi('FF', 16): 255
/// std::stoi('jJ', 20): 399
/// std::stoi('Zz', 36): 1295


int main() {
    const ara::core::Vector<ara::core::String> data = {
        "45", "+45", " -45", "3.14159", "31337 with words",
    };

    for (const ara::core::String& s : data) {
        std::size_t pos{};
        std::cout << "ara::core::stoi('" << s.c_str() << "'): ";
        const int i{ara::core::stoi(s, &pos)};
        std::cout << i << "; pos: " << pos << '\n';
    }

    ara::core::Vector<std::pair<const char*, int>> vec{{"11", 2},  {"22", 3},  {"33", 4},  {"77", 8},
                                                       {"99", 10}, {"FF", 16}, {"jJ", 20}, {"Zz", 36}};

    std::cout << "\nCalling with different radixes:\n";
    for (const std::pair<const char*, int>& p : vec) {
        const int i{std::stoi(p.first, nullptr, p.second)};
        std::cout << "std::stoi('" << p.first << "', " << p.second << "): " << i << '\n';
    }
}

void conversion() {
    // The sto[X] and to_string() functions can be used with strings that use a custom allocator
    using PmrString = ara::core::BasicString<ara::core::pmr::polymorphic_allocator<char>>;
    ara::core::pmr::safe_memory_resource resource{16000};
    ara::core::pmr::polymorphic_allocator<char> alloc(&resource);

    PmrString s1{"42", alloc};
    int i{ara::core::stoi(s1)};

    std::cout << "i is " << i << std::endl;

    // to_string can be passed an instance of the resulting String's allocator type.
    // This instance will then be used to allocate the memory for the string
    PmrString s2{ara::core::to_string(1234, alloc)};

    std::cout << "s2 is " << s2 << std::endl;

    // Attention: Here, a default constructed polymorphic_allocator will be used.
    // This will lead to memory allocation on the heap, since the default memory resource
    // is the new_delete_memory_resource
    PmrString s3{ara::core::to_string(3.14159)};

    std::cout << "s3 is " << s3 << std::endl;
}
