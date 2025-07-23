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
#include <ara/core/string_view.h>
#include <time.h>

// Include the header files which contain the definition of PHM library functions and classes
#include "ara/phm/supervised_entity.h"
// Include the generated header files for the Supervised Entities and Health Channels
#include "ara/phm/supervised_entities/se4.h"
// Include the header for utility functions
#include "phmdemo_utilities.hpp"

// namespace with non-generated phm code
using namespace ara::phm;

// namespaces with the generated code
using namespace ara::phm::supervised_entities;

int main(void)
{
    // Define a test variable 'isFirstExecution' to enable/disable reporting of final checkpoint to PHM
    // isFirstExecution = true -> indicates it is the first execution of SE4, final CP will be reported
    // once isFirstExecution = false -> the final CP will no longer be reported
    bool isFirstExecution{true};

    struct timespec delay;
    struct timespec short_delay;
    struct timespec abs_timer1;
    struct timespec abs_timer2;
    int32_t nanosleep_retval1{0};
    int32_t nanosleep_retval2{0};

    bosch::vrte::demo::PhmDemoUtilities phmDemoUtility;

    // Initialize delay as "15ms"
    delay.tv_sec = 0;
    delay.tv_nsec = 15000000;  // Setting sleep time of 15ms

    // Initialize short_delay as "1ms"
    short_delay.tv_sec = 0;
    short_delay.tv_nsec = 1000000;  // Setting sleep time of 1ms

    std::cout << "\n"
              << "***************PLATFORM HEALTH MANAGEMENT DEMONSTRATION**********************\n"
              << "This supervised entity uses Deadline supervision feature of PHM. It shall \n"
              << "report the source checkpoint for its deadline supervision, and reports its \n"
              << "final checkpoints only once but it misses to report the final checkpoint \n"
              << "later on. In that case PHM shall detect that the target checkpoint \n"
              << "for the Deadline supervisions configured by this supervised entity has not \n"
              << "been reported within the maximum deadline period configured. \n"
              << "PHM shall consider this to be as a Deadline supervision failure.\n"
              << "Therefore, configured error reactions can be taken by PHM\n";

    ara::core::StringView instanceSpecifierPath("phm_se4Timeout/RootSwComponentPrototype_0/Prototype0");
    ara::core::InstanceSpecifier instanceSpecifierObj =
        ara::core::InstanceSpecifier::Create(instanceSpecifierPath).Value();

    std::cout << "Instance Specifier metamodel path of SE4 : " << instanceSpecifierObj.ToString().data() << std::endl;

    // Example : single prototype of SE (se4) with 2 checkpoints
    std::cout << "\nExample : single prototype of SE (SE4) with 3 checkpoints\n";

    std::cout << "Creating the Supervised entity instance with one prototype....\n\n";

    SupervisedEntity<se4::Checkpoints> se4_prototype0(instanceSpecifierObj);

    std::cout << "************* SE4 - prototype 0 **************\n";

    for (int32_t cycle{0}; cycle < 5; cycle++)
    {
        se4_prototype0.ReportCheckpoint(se4::Checkpoints::SE4_CP_Initial);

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
                      << "SE4-Prototype0 with error code = " << nanosleep_retval1 << "\n";
            exit(EXIT_FAILURE);
        }

        if (isFirstExecution != false)
        {
            isFirstExecution = false;

            se4_prototype0.ReportCheckpoint(se4::Checkpoints::SE4_CP_Final);
        }
        else
        {
            std::cout << "\nMissed reporting the final checkpoint to PHM....\n";
        }

        // Causing 15ms delay
        (void)clock_gettime(CLOCK_MONOTONIC, &abs_timer2);
        abs_timer2 = phmDemoUtility.addTime(abs_timer2, delay);
        nanosleep_retval2 = clock_nanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, &abs_timer2, NULL);

        // If sleep couldn't happen, log the error and exit
        if (nanosleep_retval2 != 0)
        {
            std::cout << "Fatal error: Long sleep encountered an error for supervised entity SE4 with error code = "
                      << nanosleep_retval2 << "\n";
            exit(EXIT_FAILURE);
        }
    }
    std::cout << "**********************************************\n\n";
    std::cout << "***************END OF PLATFORM HEALTH MANAGEMENT DEMONSTRATION*****************\n";

    return 0;
}
