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
 * \\file  shadowmodelogtransfer_skeleton.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator
 *
 * \\brief  Function block model for shadowmodelogtransfer
 *
 */
#ifndef SHADOW_MODE_LOG_SHADOWMODELOGTRANSFER_SKELETON_H_INCLUDED
#define SHADOW_MODE_LOG_SHADOWMODELOGTRANSFER_SKELETON_H_INCLUDED

#include <vector>
#include <string>
#include <stdint.h>
#include <functional>
#include <memory>
#include <thread>
#include <future>

#include "runtime.h"
#include "ara/com/types.h"

/** Output structure for getShadowLogInfo. **/
using OutputgetShadowLogInfo = struct OutputgetShadowLogInfo {
    std::string data;
};

/**
 * Definition of output structures for methods.
 */

namespace com
{
class ServiceHandle {
};
} // namespace com

// namespace ara
// {
// namespace com
// {
// template<typename MethodOutput_T, typename... TArgs>
// class SkeletonMethod
// {
// public:
//     /** \brief Default constructor */
//     SkeletonMethod() = default;
// };

// class InstanceIdentifier final {
// public:
// InstanceIdentifier(const std::string &str)
// {
// }
// };

// } // namespace com
// } // namespace ara

namespace ara {
namespace core {
template <typename T>
class Result {
public:

private:
};

template <typename T>
class Future {
public:

private:
};

template <typename T>
class Promise {
public:
    void set_value(T const& value) {
    }
    Future<T> get_future() {
        return Future<T>();
    }
private:
};

class InstanceIdentifier {
public:
InstanceIdentifier(const std::string &str)
{
}
};
}   // namespace core
}   // namespace ara

namespace shadow
{
namespace mode
{
namespace log
{
namespace skeleton {

/**
 * \brief  To separate all the methods they are encapsulated in a namespace
 * called Methods.
 */
namespace methods {
     using ExecuterClassgetShadowLogInfo = ara::com::SkeletonMethod<OutputgetShadowLogInfo>;
} // namespace methods




class ShadowmodelogtransferSkeleton
{
public:
    /**
     * @brief Ctor taking instance identifier as parameter.
     */
    ShadowmodelogtransferSkeleton(const ara::com::InstanceIdentifier& instanceID, const ara::com::MethodCallProcessingMode& mode = ara::com::MethodCallProcessingMode::kEvent)
    {

    }

    /**
     * @brief Destructor.
     */
    ~ShadowmodelogtransferSkeleton()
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
      virtual ara::core::Future<OutputgetShadowLogInfo> getShadowLogInfo(const std::string input0) = 0;


private:
    /**
     * @brief Function that handles the members intialization after InstanceIdentifierContainer and MethodCallProcessingMode are set.
     */
    void init();

    /* Method executers */
    methods::ExecuterClassgetShadowLogInfo executerInstancegetShadowLogInfo{};
};

} // namespace skeleton
} // namespace log
} // namespace mode
} // namespace shadow
#endif
