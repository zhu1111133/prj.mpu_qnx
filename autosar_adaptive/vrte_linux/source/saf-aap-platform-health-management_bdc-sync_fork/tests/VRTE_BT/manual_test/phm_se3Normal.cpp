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
#include <unistd.h>
// For errno
#include <ara/core/string_view.h>
#include <errno.h>

// Include the header files which contain the definition of PHM library functions and classes
#include "ara/phm/supervised_entity.h"
// Include the generated header files for the Supervised Entities and Health Channels
#include "ara/phm/supervised_entities/se3.h"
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
    int32_t cycle{0};
    int32_t nanosleep_return{0};
    delay.tv_sec = 0;
    delay.tv_nsec = 15000000;  // 15ms

    bosch::vrte::demo::PhmDemoUtilities phmDemoUtility;

    std::cout << "\n"
              << "***************PLATFORM HEALTH MANAGEMENT DEMONSTRATION**********************\n"
              << "This supervised entity uses Deadline supervision feature of PHM. It shall \n"
              << "report the source checkpoint for its deadline supervision, and reports its \n"
              << "final checkpoints within maxDeadline.\n"
              << "In that case PHM shall evaluate that there is no failure \n"
              << "for the Deadline supervisions configured by this supervised entity.\n"
              << "Therefore, no error reactions will be taken by PHM\n";

    ara::core::StringView instanceSpecifierPath_proto0("phm_se3Normal/RootSwComponentPrototype_se3Normal/Prototype0");
    ara::core::StringView instanceSpecifierPath_proto1("phm_se3Normal/RootSwComponentPrototype_se3Normal/Prototype1");
    ara::core::StringView instanceSpecifierPath_proto2("phm_se3Normal/RootSwComponentPrototype_se3Normal/Prototype2");
    ara::core::StringView instanceSpecifierPath_proto3("phm_se3Normal/RootSwComponentPrototype_se3Normal/Prototype3");

    ara::core::InstanceSpecifier instanceSpecifierObj_proto0 =
        ara::core::InstanceSpecifier::Create(instanceSpecifierPath_proto0).Value();

    ara::core::InstanceSpecifier instanceSpecifierObj_proto1 =
        ara::core::InstanceSpecifier::Create(instanceSpecifierPath_proto1).Value();

    ara::core::InstanceSpecifier instanceSpecifierObj_proto2 =
        ara::core::InstanceSpecifier::Create(instanceSpecifierPath_proto2).Value();

    ara::core::InstanceSpecifier instanceSpecifierObj_proto3 =
        ara::core::InstanceSpecifier::Create(instanceSpecifierPath_proto3).Value();

    std::cout << "Instance Specifier metamodel path of SE3-Prototype0 : "
              << instanceSpecifierObj_proto0.ToString().data() << std::endl;
    std::cout << "Instance Specifier metamodel path of SE3-Prototype1 : "
              << instanceSpecifierObj_proto1.ToString().data() << std::endl;
    std::cout << "Instance Specifier metamodel path of SE3-Prototype2 : "
              << instanceSpecifierObj_proto2.ToString().data() << std::endl;
    std::cout << "Instance Specifier metamodel path of SE3-Prototype3 : "
              << instanceSpecifierObj_proto3.ToString().data() << std::endl;

    // Example : four prototypes of SE (se3), each with 2 checkpoints
    std::cout << "\nExample : Four prototypes of SE (SE3) with 2 checkpoints\n";

    std::cout << "Creating the Supervised entity instances with four prototypes....\n\n";

    SupervisedEntity<se3::Checkpoints> se3_prototype0(instanceSpecifierObj_proto0);
    SupervisedEntity<se3::Checkpoints> se3_prototype1(instanceSpecifierObj_proto1);
    SupervisedEntity<se3::Checkpoints> se3_prototype2(instanceSpecifierObj_proto2);
    SupervisedEntity<se3::Checkpoints> se3_prototype3(instanceSpecifierObj_proto3);

    while (cycle < 2)
    {

        std::cout << "************* SE3 - prototype 0 **************\n";

        // Report a not configured checkpoint
        se3_prototype0.ReportCheckpoint(static_cast<se3::Checkpoints>(4242));

        // Report initial checkpoint
        se3_prototype0.ReportCheckpoint(se3::Checkpoints::SE3_CP_Initial);

        // Get the current timestamp into 'abs_timer1'
        (void)clock_gettime(CLOCK_MONOTONIC, &abs_timer1);

        // 'abs_timer1' = 'abs_timer1' + delay
        abs_timer1 = phmDemoUtility.addTime(abs_timer1, delay);

        // Sleep till the absolute time present in 'abs_timer1' is reached (sleep for 15ms)
        nanosleep_return = clock_nanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, &abs_timer1, NULL);

        // If sleep couldn't happen, log the error and exit
        if (nanosleep_return != 0)
        {
            std::cout << "Fatal error: Short sleep encountered an error for supervised entity "
                      << "SE3-Prototype0 with error code = " << nanosleep_return << "\n";
            exit(EXIT_FAILURE);
        }

        se3_prototype0.ReportCheckpoint(se3::Checkpoints::SE3_CP_Final);

        std::cout << "************* SE3 - prototype 1 **************\n";

        se3_prototype1.ReportCheckpoint(se3::Checkpoints::SE3_CP_Initial);

        // Get the current timestamp into 'abs_timer1'
        (void)clock_gettime(CLOCK_MONOTONIC, &abs_timer1);

        // 'abs_timer1' = 'abs_timer1' + delay
        abs_timer1 = phmDemoUtility.addTime(abs_timer1, delay);

        // Sleep till the absolute time present in 'abs_timer1' is reached (sleep for 15ms)
        nanosleep_return = clock_nanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, &abs_timer1, NULL);

        // If sleep couldn't happen, log the error and exit
        if (nanosleep_return != 0)
        {
            std::cout << "Fatal error: Short sleep encountered an error for supervised entity "
                      << "SE3-Prototype1 with error code = " << nanosleep_return << "\n";
            exit(EXIT_FAILURE);
        }

        se3_prototype1.ReportCheckpoint(se3::Checkpoints::SE3_CP_Final);

        std::cout << "************* SE3 - prototype 2 **************\n";

        se3_prototype2.ReportCheckpoint(se3::Checkpoints::SE3_CP_Initial);

        // Get the current timestamp into 'abs_timer1'
        (void)clock_gettime(CLOCK_MONOTONIC, &abs_timer1);

        // 'abs_timer1' = 'abs_timer1' + delay
        abs_timer1 = phmDemoUtility.addTime(abs_timer1, delay);

        // Sleep till the absolute time present in 'abs_timer1' is reached (sleep for 15ms)
        nanosleep_return = clock_nanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, &abs_timer1, NULL);

        // If sleep couldn't happen, log the error and exit
        if (nanosleep_return != 0)
        {
            std::cout << "Fatal error: Short sleep encountered an error for supervised entity "
                      << "SE3-Prototype2 with error code = " << nanosleep_return << "\n";
            exit(EXIT_FAILURE);
        }

        se3_prototype2.ReportCheckpoint(se3::Checkpoints::SE3_CP_Final);

        std::cout << "************* SE3 - prototype 3 **************\n";

        se3_prototype3.ReportCheckpoint(se3::Checkpoints::SE3_CP_Initial);
        se3_prototype3.ReportCheckpoint(se3::Checkpoints::SE3_CP_Final);

        cycle++;
    }

   /// @todo the delay needs to be removed once the Phm deamon functionality is updated.
   /// Delay has been introduced to avoid reporting false errors incase application terminates before
   /// PHM deamon reads the reported Checkpoint
    usleep(20000);
    std::cout << "***************END OF PLATFORM HEALTH MANAGEMENT DEMONSTRATION*****************\n";

    return 0;
}
