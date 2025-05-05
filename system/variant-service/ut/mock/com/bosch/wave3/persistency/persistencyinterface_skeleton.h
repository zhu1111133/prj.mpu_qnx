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
 * \\file  persistencyinterface_skeleton.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator
 *
 * \\brief  Function block model for PersistencyInterface
 *
 */
#ifndef COM_BOSCH_WAVE3_PERSISTENCY_PERSISTENCYINTERFACE_SKELETON_H_INCLUDED
#define COM_BOSCH_WAVE3_PERSISTENCY_PERSISTENCYINTERFACE_SKELETON_H_INCLUDED

#include <vector>
#include <string>
#include <stdint.h>
#include <functional>
#include <memory>
#include <thread>
#include <future>
#include <map>

#include "ara/core/result.h"
#include "runtime.h"
#include "ara/core/future.hpp"
#include "ara/core/promise.hpp"
#include "ara/com/types.h"
#include "impl_type_opresult.h"

#include "impl_type_datareadres.h"


namespace com{
namespace bosch{
namespace wave3{
namespace persistency{


     /** Output structure for persistencyOperation. **/
  using OutputpersistencyOperation = struct OutputpersistencyOperation {
      std::string res;
  };
  using OutputpsisSetVal = struct OutputpsisSetVal {
      opresult res;
  };
  using OutputpsisGetVal = struct OutputpsisGetVal {
      std::string val;
  };

    /** Output structure for psisSetByteArray. **/
    using OutputpsisSetByteArray = struct OutputpsisSetByteArray {
        opresult res;
        };
    /** Output structure for psisGetByteArray. **/
    using OutputpsisGetByteArray = struct OutputpsisGetByteArray {
        dataReadRes ret;
        };


}
}
}
}



namespace ara
{
namespace core
{

class InstanceIdentifier {
public:
InstanceIdentifier(const std::string &str)
{
}
};
}   // namespace core
}   // namespace ara

namespace com
{
namespace bosch
{
namespace wave3
{
namespace persistency
{
namespace skeleton {

/**
 * \brief  To separate all the methods they are encapsulated in a namespace
 * called Methods.
 */
namespace methods {
     using ExecuterClasspersistencyOperation = ara::com::SkeletonMethod<OutputpersistencyOperation,std::string>;
     using ExecuterClasspsisSetVal = ara::com::SkeletonMethod<OutputpsisSetVal,string,string>;
     using ExecuterClasspsisGetVal = ara::com::SkeletonMethod<OutputpsisGetVal,string>;
} // namespace methods


class PersistencyInterfaceSkeleton
{
public:
    /**
     * @brief Ctor taking instance identifier as parameter.
     */
    PersistencyInterfaceSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent)
    {

    }

   /**
     * @brief Destructor.
     */
    virtual ~PersistencyInterfaceSkeleton()
    {

    }

    /**
     * @brief Offer the service instance.
     *
     * Method is idempotent - could be called repeatedly.
     */
    ara::core::Result<void> OfferService()
    {
        return ara::core::Result<void>();
    }

     /**
      * @brief Stop Offering the service instance.
      *
      * Method is idempotent - could be called repeatedly.
      */
    void StopOfferService()
    {

    }

    /**
     * @brief Method functions.
     *
     * @remark
     * @ID{[SWS_CM_00191]}
     */
      virtual ara::core::Future<OutputpersistencyOperation> persistencyOperation(const string input0) = 0;
      virtual ara::core::Future<OutputpsisSetVal> psisSetVal(const string input0, const string input1) = 0;
      virtual ara::core::Future<OutputpsisGetVal> psisGetVal(const string input0) = 0;
      virtual ara::core::Future<OutputpsisSetByteArray> psisSetByteArray(const string key,  const vector_uint8_t val) = 0;
      virtual ara::core::Future<OutputpsisGetByteArray> psisGetByteArray(const string key) = 0;


private:
    /**
     * @brief Function that handles the members intialization after InstanceIdentifierContainer and MethodCallProcessingMode are set.
     */
    void init();

    /* Method executers */
    methods::ExecuterClasspersistencyOperation executerInstancepersistencyOperation{};
    methods::ExecuterClasspsisSetVal executerInstancepsisSetVal{};
    methods::ExecuterClasspsisGetVal executerInstancepsisGetVal{};
};

} // namespace skeleton
} // namespace persistency
} // namespace wave3
} // namespace bosch
} // namespace com
#endif
