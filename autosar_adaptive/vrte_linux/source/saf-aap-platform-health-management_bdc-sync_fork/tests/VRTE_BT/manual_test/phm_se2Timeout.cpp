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
// For errno
#include <errno.h>
// For strerror
#include <ara/core/string_view.h>

#include <cstring>

// Include the header files which contain the definition of PHM library functions and classes
#include "ara/phm/supervised_entity.h"
// Include the generated header files for the Supervised Entities and Health Channels
#include "ara/phm/supervised_entities/se2.h"
// Include the header for utility functions
#include "phmdemo_utilities.hpp"

// namespace with non-generated phm code
using namespace ara::phm;

// namespaces with the generated code
using namespace ara::phm::supervised_entities;

int main(void)
{
    int32_t cycle{0};
    int32_t nanosleep_retval{0};

    struct timespec abs_timer;
    timespec DelayTime;

    bosch::vrte::demo::PhmDemoUtilities phmDemoUtility;

    DelayTime.tv_sec = 0;
    DelayTime.tv_nsec = 20000000;  // 20ms

    std::cout << "\n"
              << "***************PLATFORM HEALTH MANAGEMENT DEMONSTRATION**********************\n"
              << "This supervised entity uses Deadline supervision feature of PHM. It shall\n"
              << "report the source checkpoint for its deadline supervision, and reports its\n"
              << "final checkpoints after maxDeadline is crossed.\n"
              << "In that case PHM shall detect that the target checkpoints\n"
              << "for the Deadline supervisions configured by this supervised entity has not\n"
              << "been reported within the maximum deadline period configured.\n"
              << "PHM shall consider this to be as a Deadline supervision failure.\n"
              << "Therefore, configured error reactions can be taken by PHM\n";

    ara::core::StringView instanceSpecifierPath("phm_se2Timeout/RootSwComponentPrototype_0/Prototype0");
    ara::core::InstanceSpecifier instanceSpecifierObj =
        ara::core::InstanceSpecifier::Create(instanceSpecifierPath).Value();

    std::cout << "Instance Specifier metamodel path of SE2 : " << instanceSpecifierObj.ToString().data() << std::endl;

    // Example : One prototypes of SE (se2) with 2 checkpoints
    std::cout << "\nExample : One prototype of SE (SE2) with 2 checkpoints\n";

    std::cout << "Creating the Supervised entity instance with one prototype....\n\n";

    SupervisedEntity<se2::Checkpoints> se2_prototype0(instanceSpecifierObj);

    std::cout << "************* SE2 - prototype 0 **************\n";

    while (cycle < 10)
    {
        // Reporting the initial CP to PHM
        se2_prototype0.ReportCheckpoint(se2::Checkpoints::SE2_CP_Initial);

        // Get the current timestamp into 'abs_timer1'
        (void)clock_gettime(CLOCK_MONOTONIC, &abs_timer);

        // 'abs_timer1' = 'abs_timer' + short_delay
        abs_timer = phmDemoUtility.addTime(abs_timer, DelayTime);

        // Sleep till the absolute time present in 'abs_timer' is reached (sleep for 1ms)
        nanosleep_retval = clock_nanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, &abs_timer, NULL);

        if (nanosleep_retval != 0)
        {
            std::cout << "Error in adding delay\n";
            std::cout << "Error description:" << strerror(errno) << "\n";
        }

        // Reporting the final CP to PHM
        se2_prototype0.ReportCheckpoint(se2::Checkpoints::SE2_CP_Final);

        cycle++;
    }

    std::cout << "**********************************************\n\n";
    std::cout << "***************END OF PLATFORM HEALTH MANAGEMENT DEMONSTRATION*****************\n";
    return 0;
}
