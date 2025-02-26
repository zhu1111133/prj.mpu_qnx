#include <string>
#include <iostream>

#include "Common.hpp"
#include "MySkeleton.hpp"

/**********************************************************************************
 * 
 * USING TEMPLATE FUNCTIONS TO GENERATE FACTORY CALLS
 * 
 * Pros:
 * - No code generator required for a service-specific factory
 * - Code looks very clean, as we move the complexity into the templates
 * -> Possibly less error-prone with template-based compilation?
 * - No pointer to factory required in the skeleton
 * - No interface means no virtual inheritance
 * - Everything can be put on the stack without any problems
 * 
 * 
 * Cons:
 * - The code generator needs to include the factory calls separately in the constructor
 * -> BUT otherwise it would need to create a new factory for each service
 * 
 * 
 ***********************************************************************************/



int main()
{
    std::cout << "Hello" << std::endl;

    // Skeleton using instance ID 0 / binding A
    MySkeleton mySkeletonA{0};
    std::cout << "Skeleton with ID 0:" << std::endl;
    std::cout << "Value event1: " << mySkeletonA.event1.getValue() << std::endl;
    std::cout << "Value event2: " << mySkeletonA.event2.getValue() << std::endl;


    // Skeleton using instance ID 1 / binding B
    MySkeleton mySkeletonB{1};
    std::cout << "Skeleton with ID 1:" << std::endl;
    std::cout << "Value event1: " << mySkeletonB.event1.getValue() << std::endl;
    std::cout << "Value event2: " << mySkeletonB.event2.getValue() << std::endl;
}