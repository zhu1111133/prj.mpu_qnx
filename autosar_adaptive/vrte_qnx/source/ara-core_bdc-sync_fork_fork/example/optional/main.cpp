// ====================================================================================
// C O P Y R I G H T
// ------------------------------------------------------------------------------------
/// @copyright (c) 2023 by Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
// ====================================================================================

#include "ara/core/optional.h"
#include <ara/core/vector.h>
#include <iostream>

ara::core::Optional<int> halve_if_even(int x) {
    // Empty optional
    ara::core::Optional<int> o;
    if (x%2 == 0) {
        o = x/2;
    } 
    
    return o;
}

template <typename T>
ara::core::Optional<ara::core::Vector<T>> first_three_elements(ara::core::Vector<T> v) {
    if (v.size() >= 3) {
        v.erase(v.begin()+3, v.end());
        return v;
    }
    // Same as return ara::core::nullopt
    return {};
}

int main() {
    for (int i = 0; i < 5; i++) {
        auto result = halve_if_even(i);
        if (result) {
            std::cout << "Half of " << i << " is " << *result << std::endl;
        } else {
            std::cout << i << " is not even" << std::endl;
        }
    }

    ara::core::Vector<int> vec1 = {1,2,3,4,5};
    ara::core::Vector<int> vec2 = {1,2};

    auto truncated_vec1 = first_three_elements(vec1);
    auto truncated_vec2 = first_three_elements(vec2);

    if (truncated_vec1.has_value()) {
        std::cout << "First element of truncated vec1: " << truncated_vec1->front() << std::endl;
        std::cout << "Last element of truncated vec1: " << (*truncated_vec1).back() << std::endl;
    } else {
        std::cout << "vec1 too short to truncate" << std::endl;
    }

    if (truncated_vec2.has_value()) {
        std::cout << "First element of truncated vec2: " << (*truncated_vec2)[0] << std::endl;
        std::cout << "Last element of truncated vec2: " << (*truncated_vec2).back() << std::endl;
    } else {
        std::cout << "vec2 too short to truncate" << std::endl;
    }
}
