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

// Include the header files which contain the definition of PHM library functions and classes
#include "ara/phm/supervised_entity.h"
// Include the generated header files for the Supervised Entities and Health Channels
#include "ara/phm/supervised_entities/se0.h"
// Include the header for utility functions
#include "phmdemo_utilities.hpp"

// namespace with non-generated phm code
using namespace ara::phm;

// namespaces with the generated code
using namespace ara::phm::supervised_entities;

int main(void)
{
    struct timespec delay;
    struct timespec short_delay;
    struct timespec abs_timer1;
    struct timespec abs_timer2;
    int32_t nanosleep_retval1{0};
    int32_t nanosleep_retval2{0};

    bosch::vrte::demo::PhmDemoUtilities phmDemoUtility;

    // Initialize delay as "10ms"
    delay.tv_sec = 0;
    delay.tv_nsec = 10000000;  // Setting sleep time of 10ms

    // Initialize short_delay as "1ms"
    short_delay.tv_sec = 0;
    short_delay.tv_nsec = 1000000;  // Setting sleep time of 1ms

    std::cout << "\n"
              << "***************PLATFORM HEALTH MANAGEMENT DEMONSTRATION**********************\n"
              << "This supervised entity uses Deadline supervision feature of PHM. It shall \n"
              << "report the source checkpoint for its deadline supervision, and reports its \n"
              << "final checkpoints within maxDeadline (finite value). \n"
              << "For infinite maxDeadline, only source checkpoint is reported. \n"
              << "In both cases, PHM shall evaluate that there is no failure \n"
              << "for those Deadline supervisions configured by this supervised entity.\n"
              << "Therefore, no error reactions will be taken by PHM\n";

    ara::core::StringView instanceSpecifierPath0("phm_se0Normal/RootSwComponentPrototype_se0Normal/Prototype0");
    ara::core::StringView instanceSpecifierPath1("phm_se0Normal/RootSwComponentPrototype_se0Normal/Prototype1");

    ara::core::InstanceSpecifier instanceSpecifierObj0 =
        ara::core::InstanceSpecifier::Create(instanceSpecifierPath0).Value();
    ara::core::InstanceSpecifier instanceSpecifierObj1 =
        ara::core::InstanceSpecifier::Create(instanceSpecifierPath1).Value();

    // Example : prototype of SE (se0) with 4 checkpoints
    std::cout << "\nExample : prototype of SE (SE0) with 4 checkpoints\n\n";

    std::cout << "1. Maximum Deadline (finite value)\n";

    std::cout << "************* SE0 - prototype 0 **************\n";

    std::cout << "Instance Specifier metamodel path of SE0 : " << instanceSpecifierObj0.ToString().data() << std::endl;

    std::cout << "Creating the Supervised entity instance with prototype0....\n\n";

    SupervisedEntity<se0::Checkpoints> supervisedEntityInital(instanceSpecifierObj0);
    SupervisedEntity<se0::Checkpoints> supervisedEntityMoved(std::move(supervisedEntityInital));

    for (int32_t cycle{0}; cycle < 5; cycle++)
    {
        supervisedEntityMoved.ReportCheckpoint(se0::Checkpoints::SE0_CP_Final);
        supervisedEntityMoved.ReportCheckpoint(se0::Checkpoints::SE0_CP_Initial);

        // Get the current timestamp into 'abs_timer1'
        (void)clock_gettime(CLOCK_MONOTONIC, &abs_timer1);

        // 'abs_timer1' = 'abs_timer1' + short_delay
        abs_timer1 = phmDemoUtility.addTime(abs_timer1, short_delay);

        // Sleep till the absolute time present in 'abs_timer1' is reached (sleep for 1ms)
        nanosleep_retval1 = clock_nanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, &abs_timer1, NULL);

        // If sleep couldn't happen, log the error and exit
        if (nanosleep_retval1 != 0)
        {
            std::cout << "Fatal error: Short sleep encountered an error for supervised entity "
                      << "SE0-Prototype0 with error code = " << nanosleep_retval1 << "\n";
            exit(EXIT_FAILURE);
        }

        /// Report the final CP for this prototype
        supervisedEntityMoved.ReportCheckpoint(se0::Checkpoints::SE0_CP_Final);

        // Causing 10ms delay
        (void)clock_gettime(CLOCK_MONOTONIC, &abs_timer2);
        abs_timer2 = phmDemoUtility.addTime(abs_timer2, delay);
        nanosleep_retval2 = clock_nanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, &abs_timer2, NULL);

        // If sleep couldn't happen, log the error and exit
        if (nanosleep_retval2 != 0)
        {
            std::cout << "Fatal error: Long sleep encountered an error for supervised entity "
                      << "SE0-Prototype0 with error code = " << nanosleep_retval2 << "\n";
            exit(EXIT_FAILURE);
        }
    }

    std::cout << "**********************************************\n\n";

    std::cout << "2. Maximum Deadline (infinite value)\n";

    std::cout << "************* SE0 - prototype 1 **************\n";

    std::cout << "Instance Specifier metamodel path of SE0 : " << instanceSpecifierObj1.ToString().data() << std::endl;

    std::cout << "Creating the Supervised entity instance with prototype1....\n\n";

    SupervisedEntity<se0::Checkpoints> se0_prototype1(instanceSpecifierObj1);

    // reporting source checkpoint only
    se0_prototype1.ReportCheckpoint(se0::Checkpoints::SE0_CP_Infinity_MaxDeadline_Initial);

    // sleep for 1s
    sleep(1);

    std::cout << "**********************************************\n\n";

    std::cout << "***************END OF PLATFORM HEALTH MANAGEMENT DEMONSTRATION*****************\n";

    return 0;
}
