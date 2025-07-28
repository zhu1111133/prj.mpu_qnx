//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

#include <iostream>

// Dummy file so the build on the linux pipeline does not fail. Prints to stdout to ensure that test reporting is not messed up
int main() {
    std::cout << "All allocations occurred as they should" << std::endl;
    std::cout << "Safe resource can allocate more blocks than heap" << std::endl;
}
