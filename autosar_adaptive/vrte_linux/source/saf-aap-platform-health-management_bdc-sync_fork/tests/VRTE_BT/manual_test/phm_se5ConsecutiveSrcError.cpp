//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// \copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=============================================================================

// To use nanosleep
#include <time.h>

// To use sleep
#include <ara/core/string_view.h>
#include <unistd.h>

#include <utility>

// Include the header files which contain the definition of PHM library functions and classes
#include "ara/phm/supervised_entity.h"
// Include the generated header files for the Supervised Entities and Health Channels
#include "ara/phm/supervised_entities/se5.h"
// Include the header for utility functions
#include "phmdemo_utilities.hpp"

// namespace with non-generated phm code
using namespace ara::phm;

// namespaces with the generated code
using namespace ara::phm::supervised_entities;

int main(void)
{
    struct timespec delay;
    struct timespec abs_timer1;
    struct timespec short_delay;
    int32_t nanosleep_retval1{0};

    bosch::vrte::demo::PhmDemoUtilities phmDemoUtility;

    // Initialize delay as "50ms"
    delay.tv_sec = 0;
    delay.tv_nsec = 50000000;  // Setting sleep time of 50ms

    // Initialize delay as "20ms"
    short_delay.tv_sec = 0;
    short_delay.tv_nsec = 20000000;  // Setting sleep time of 20ms

    std::cout << "\n"
              << "***************PLATFORM HEALTH MANAGEMENT DEMONSTRATION**********************\n"
              << "This supervised entity uses Deadline supervision feature of PHM. It shall \n"
              << "report the source checkpoint for its deadline supervision consecutively before \n"
              << "maxDeadline time is reached. (for finite value and infinite value) \n"
              << "Since the source and target checkpoints configured are different, \n"
              << "PHM shall consider this to be as a Deadline supervision failure.\n"
              << "Therefore, configured error reactions can be taken by PHM\n";

    ara::core::StringView instanceSpecifierPath0(
        "phm_se5Consecutive/RootSwComponentPrototype_se5Consecutive/Prototype0");
    ara::core::StringView instanceSpecifierPath1(
        "phm_se5Consecutive/RootSwComponentPrototype_se5Consecutive/Prototype1");

    ara::core::InstanceSpecifier instanceSpecifierObj0 =
        ara::core::InstanceSpecifier::Create(instanceSpecifierPath0).Value();

    ara::core::InstanceSpecifier instanceSpecifierObj1 =
        ara::core::InstanceSpecifier::Create(instanceSpecifierPath1).Value();

    // Example : prototype of SE (se5) with 4 checkpoints
    std::cout << "\nExample : prototype of SE (SE5) with 4 checkpoints\n\n";

    std::cout << "1. Maximum Deadline (finite value)\n";

    std::cout << "************* SE5 - prototype 0 **************\n";

    std::cout << "Instance Specifier metamodel path of SE5 : " << instanceSpecifierObj0.ToString().data() << std::endl;

    std::cout << "Creating the Supervised entity instance with prototype0 ....\n\n";

    SupervisedEntity<se5::Checkpoints> se5_prototype0(instanceSpecifierObj0);

    // Report the source checkpoint
    se5_prototype0.ReportCheckpoint(se5::Checkpoints::SE5_CP_Initial);

    // Get the current timestamp into 'abs_timer1'
    (void)clock_gettime(CLOCK_MONOTONIC, &abs_timer1);

    // 'abs_timer1' = 'abs_timer1' + delay
    abs_timer1 = phmDemoUtility.addTime(abs_timer1, delay);

    // Sleep till the absolute time present in 'abs_timer1' is reached (sleep for 1ms)
    nanosleep_retval1 = clock_nanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, &abs_timer1, NULL);

    // If sleep couldn't happen, log the error and exit
    if (nanosleep_retval1 != 0)
    {
        std::cout << "Fatal error: Short sleep encountered an error for supervised entity "
                  << "SE5-Prototype0 with error code = " << nanosleep_retval1 << "\n";
        exit(EXIT_FAILURE);
    }

    std::cout << "Moving the Supervised entity instance with prototype0 to another object....\n\n";

    // Move the contents into the new object, using move constructor
    SupervisedEntity<se5::Checkpoints> se5_prototype0_1 = std::move(se5_prototype0);

    // Report the source checkpoint again, but using the move constructed object
    se5_prototype0_1.ReportCheckpoint(se5::Checkpoints::SE5_CP_Initial);

    // Get the current timestamp into 'abs_timer1'
    (void)clock_gettime(CLOCK_MONOTONIC, &abs_timer1);
    // 'abs_timer1' = 'abs_timer1' + delay
    abs_timer1 = phmDemoUtility.addTime(abs_timer1, short_delay);

    // Sleep till the absolute time present in 'abs_timer1' is reached (sleep for 1ms)
    nanosleep_retval1 = clock_nanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, &abs_timer1, NULL);

    std::cout << "**********************************************\n\n";

    std::cout << "2. Maximum Deadline (infinite value)\n";

    std::cout << "************* SE5 - prototype 1 **************\n";

    std::cout << "Instance Specifier metamodel path of SE5 : " << instanceSpecifierObj1.ToString().data() << std::endl;

    std::cout << "Creating the Supervised entity instance with one prototype1 ....\n\n";

    SupervisedEntity<se5::Checkpoints> se5_prototype1(instanceSpecifierObj1);

    // Report the source checkpoint
    se5_prototype1.ReportCheckpoint(se5::Checkpoints::SE5_CP_Infinity_MaxDeadline_Initial);

    SupervisedEntity<se5::Checkpoints> se5_prototype1_1(instanceSpecifierObj1);

    std::cout << "Moving the Supervised entity instance with prototype1 to another object....\n\n";

    // Move the contents into the new object, using move assignment operator
    se5_prototype1_1 = std::move(se5_prototype1);

    sleep(1);

    // Report the source checkpoint again, but using the move assigned object
    se5_prototype1_1.ReportCheckpoint(se5::Checkpoints::SE5_CP_Infinity_MaxDeadline_Initial);

    sleep(1);

    std::cout << "**********************************************\n\n";

    std::cout << "***************END OF PLATFORM HEALTH MANAGEMENT DEMONSTRATION*****************\n";

    return 0;
}
