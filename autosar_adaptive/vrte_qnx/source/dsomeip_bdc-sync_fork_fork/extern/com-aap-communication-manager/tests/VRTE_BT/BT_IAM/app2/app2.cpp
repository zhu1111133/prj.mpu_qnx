//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2024 ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "Definitions.hpp"
#include "RootlessExecution.hpp"
#include "SkeletonImpls.hpp"
#include "ac3log/simplelogger.hpp"
#include "ara/core/initialization.h"
#include "ara/runtime.h"
#include "com/testing/bt/iam/testdummyinterface_skeleton.h"
#include "com/testing/bt/iam/testevent_skeleton.h"
#include "com/testing/bt/iam/testeventmixed_skeleton.h"
#include "pipc/utils/Semaphore.hpp"

#include <signal.h>
#include <stdlib.h>

#define MQ_APP_NAME "/app2" /* unique identifier */
using namespace com::testing::bt::iam::skeleton;
using namespace com::testing::bt::iam;

pipc::utils::Semaphore sem{0, false};
using namespace com::testing::bt::iam::skeleton;
using namespace com::testing::bt::iam;

static void sigHandler(int)
{
    // caught SIGINT or SIGTERM, now exit gracefully
    sem.post();
}

int main(int, char*[])
{
    // Change UID according to the process configuration
    SwitchToNonRoot(102);

    // register sigHandler for SIGINT and SIGTERMd
    ara::core::Initialize();
    ara::Runtime::GetInstance(MQ_APP_NAME);

    // register sigHandler for SIGINT and SIGTERM
    if (signal(SIGINT, &sigHandler) == SIG_ERR)
    {
        LOG_ERR("Calling signal() failed");
        exit(EXIT_FAILURE);
    }
    if (signal(SIGTERM, &sigHandler) == SIG_ERR)
    {
        LOG_ERR("Calling signal() failed");
        exit(EXIT_FAILURE);
    }

    TestEventMixedSkeleton skeletonEventMixed(testEventMixedInstance);
    TestMethodsMixedSkeletonImpl skeletonMethodsMixed(testMethodsMixedInstance);
    TestFieldsMixedSkeletonImpl skeletonFieldsMixed(testFieldsMixedInstance);
    TestEventSkeleton skeletonNotGrantedInstance(testEventNotFindGrantedInstance);
    TestEventSkeleton skeletonGrantedInstance_01(testEventFindGrantedInstance_01);
    TestEventSkeleton skeletonGrantedInstance_02(testEventFindGrantedInstance_02);
    TestEventSkeleton skeletonGrantedInstance_03(testEventFindGrantedInstance_03);
    TestDummyInterfaceSkeleton skeletonDummy(testDummyInterfaceInstance);

    skeletonEventMixed.OfferService();
    skeletonMethodsMixed.OfferService();
    skeletonFieldsMixed.OfferService();
    skeletonNotGrantedInstance.OfferService();
    skeletonGrantedInstance_01.OfferService();
    skeletonGrantedInstance_02.OfferService();
    skeletonGrantedInstance_03.OfferService();

    FakeProvider provider{fakeProviderId};
    auto retCode = ::pipc::sd::Runtime::GetInstance().registerProvider(provider);
    if (retCode == pipc::ReturnCode::kOk && !provider.isGrantDenied())
    {
        skeletonDummy.OfferService();
    }

    sem.wait();

    skeletonEventMixed.StopOfferService();
    skeletonMethodsMixed.StopOfferService();
    skeletonFieldsMixed.StopOfferService();
    skeletonNotGrantedInstance.StopOfferService();
    skeletonGrantedInstance_01.StopOfferService();
    skeletonGrantedInstance_02.StopOfferService();
    skeletonGrantedInstance_03.StopOfferService();

    if (retCode == pipc::ReturnCode::kOk && !provider.isGrantDenied())
    {
        skeletonDummy.StopOfferService();
        ::pipc::sd::Runtime::GetInstance().unregisterProvider(provider);
    }

    // Switch back to root execution
    SwitchToRootUser();

    return (EXIT_SUCCESS);
}
