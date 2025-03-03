/*
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2020. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
*/
/**
 * \\file  svi_soceventdata_skeleton.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator
 *
 * \\brief  Function block model for Svi_SocEventData
 *
 */
#ifndef RB_DIAG_SVI_SOCEVENTDATA_SKELETON_H_INCLUDED
#define RB_DIAG_SVI_SOCEVENTDATA_SKELETON_H_INCLUDED


#include "ara/com/types.h"
#include "ara/core/future.h"
#include "ara/core/promise.h"
#include "rb/diag/svi_soceventdata_common.h"

namespace rb
{
namespace diag
{
namespace skeleton {



class Svi_SocEventDataSkeleton {
public:

    /**
     * @brief Ctor taking instance identifier as parameter.
     */
    Svi_SocEventDataSkeleton(const ara::com::InstanceIdentifier& instanceID){};
    /**
     * @brief Destructor.
     */
    virtual ~Svi_SocEventDataSkeleton(){};

    /**
     * @brief Offer the service instance.
     *
     * Method is idempotent - could be called repeatedly.
     */
    void OfferService(){};

     /**
      * @brief Stop Offering the service instance.
      *
      * Method is idempotent - could be called repeatedly.
      */
    void StopOfferService(){};


    /**
     * @brief Method functions.
     *
     * @remark
     * @ID{[SWS_CM_00191]}
     */
    virtual ara::core::Future<OutputsetEventStatus> setEventStatus(const EventID_type input0, const EventStatus_type input1) = 0;
    virtual ara::core::Future<OutputsetEventStatusVector> setEventStatusVector(const Vector_EventListItem input0) = 0;
};

} // namespace skeleton
} // namespace diag
} // namespace rb
#endif
