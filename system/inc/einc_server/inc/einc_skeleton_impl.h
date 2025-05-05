/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

#ifndef EINC_SKELETON_IMPL_H
#define EINC_SKELETON_IMPL_H

#include <memory>
#include "ara/core/future.h"
#include "ara/core/map.h"

#include "com/bosch/wave3/einc/eincinterface_common.h"
#include "com/bosch/wave3/einc/eincinterface_skeleton.h"

namespace wave3 {
namespace einc {

/**
 * @brief Implemetation of EINC Skeleton
 * 
 * This class is a realization of EINC aracom Skeletion. It provides interfaces to aracom clients
 * via methods and events.
 */
class EincSkeletonImpl : public com::bosch::wave3::einc::skeleton::EincInterfaceSkeleton
{
public:
    explicit EincSkeletonImpl( const ara::com::InstanceIdentifier& f_instance) 
                : com::bosch::wave3::einc::skeleton::EincInterfaceSkeleton(f_instance)
    {

    }

    EincSkeletonImpl( const ara::com::InstanceIdentifier& f_instance, const ara::com::MethodCallProcessingMode& mode) 
        : com::bosch::wave3::einc::skeleton::EincInterfaceSkeleton(f_instance, mode)
    {

    }

    ~EincSkeletonImpl() override = default;

    #ifdef VRTE_R2408
    ara::core::Future<com::bosch::wave3::einc::OutputMethodSendIncDataAsync> MethodSendIncDataAsync(const uint8_t dest, const string channel, const uint8_t msg_id, const vector_uint8_t msg_data) override;
    #else
    void MethodSendIncDataAsync(const uint8_t dest, const string channel, const uint8_t msg_id, const vector_uint8_t msg_data) override;
    #endif 

    ara::core::Future<com::bosch::wave3::einc::OutputMethodSendIncDataSync> MethodSendIncDataSync(const uint8_t dest, const string channel, const uint8_t msg_id, const vector_uint8_t msg_data) override;
 
private:
    EincSkeletonImpl(const EincSkeletonImpl&);
    /*Modify for qacpp-6.2.0:2051*/
    EincSkeletonImpl& operator=(const EincSkeletonImpl&)&;
};

}
}

#endif
