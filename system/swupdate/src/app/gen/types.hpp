/// @file types.hpp
/// @copyright 2022 DENSO Corporation. All rights reserved.

#ifndef ARA_COM_TYPES_HPP_
#define ARA_COM_TYPES_HPP_

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wuninitialized"
/*
#include "../../src/inc/impl_types/impl_type_transferidtype.h"
#include "../../src/inc/impl_types/impl_type_swnameversionvectortype.h"
#include "../../src/inc/impl_types/impl_type_swclusterinfovectortype.h"
#include "../../src/inc/impl_types/impl_type_swpackageinfovectortype.h"
#include "../../src/inc/impl_types/impl_type_gethistoryvectortype.h"
#include "../../src/inc/impl_types/impl_type_safetyconditionsvectortype.h"
#include "../../src/inc/impl_types/impl_type_actiontype.h"
#include "../../src/inc/impl_types/impl_type_resulttype.h"
#include "../../src/inc/impl_types/impl_type_applicationerrortype.h"
#include "../../src/inc/impl_types/impl_type_bytevectortype.h"
#include "../../src/inc/impl_types/impl_type_ucmidentifiertype.h"
#include "../../src/inc/impl_types/impl_type_applicationerrorstype.h"
#include "../../src/inc/impl_types/impl_type_campaignhistorytype.h"
#include "../../src/inc/impl_types/impl_type_swdescvectortype.h"
#include "../../src/inc/impl_types/impl_type_safetystatesvectortype.h"
#include "../../src/inc/impl_types/impl_type_campaignstatetype.h"
#include "../../src/inc/impl_types/impl_type_transferstatetype.h"
#include "../../src/inc/impl_types/impl_type_packagemanagerstatustype.h"
*/

#include "src/app/gen/impl_type_transferidtype.h"
#include "src/app/gen/impl_type_swnameversionvectortype.h"
#include "src/app/gen/impl_type_swclusterinfovectortype.h"
#include "src/app/gen/impl_type_swpackageinfovectortype.h"
#include "src/app/gen/impl_type_gethistoryvectortype.h"
#include "src/app/gen/impl_type_safetyconditionsvectortype.h"
#include "src/app/gen/impl_type_actiontype.h"
#include "src/app/gen/impl_type_resulttype.h"
#include "src/app/gen/impl_type_applicationerrortype.h"
#include "src/app/gen/impl_type_bytevectortype.h"
#include "src/app/gen/impl_type_ucmidentifiertype.h"
#include "src/app/gen/impl_type_applicationerrorstype.h"
#include "src/app/gen/impl_type_campaignhistorytype.h"
#include "src/app/gen/impl_type_swdescvectortype.h"
#include "src/app/gen/impl_type_safetystatesvectortype.h"
#include "src/app/gen/impl_type_campaignstatetype.h"
#include "src/app/gen/impl_type_transferstatetype.h"
#include "src/app/gen/impl_type_packagemanagerstatustype.h"

#include "ara/ucm/pkgmgr/vdi/vehicledriverapplication_api.h"
#include "ara/ucm/pkgmgr/vehiclestatemanager_api.h"
#include "ara/ucm/pkgmgr/packagemanagement_api.h"
#pragma GCC diagnostic pop

//#include "SWUP_UT/mocks/ara/com/mockinstanceidentifier.hpp"


#include "SWUP_UT/mocks/ara/com/mock_instanceidentifier.h"
#include "SWUP_UT/mocks/ara/com/mocktypes.h"

#include <chrono>
#include <functional>
#include <thread>

#include "../ara/core/future.h"
#include "../ara/core/promise.h"

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"

struct PackageManagementStatusType
{
    PackageManagementStatusType() = default;

    template <class T>
    PackageManagementStatusType(T&&)
    {
    }
};

namespace ara
{
struct Runtime
{
    static Runtime& GetInstance(const std::string& f_name = "dummy", const std::string& f_manifestFile = "")
    {
        static Runtime rt_;
        return rt_;
    }
};

namespace com
{
enum class MethodCallProcessingMode : std::uint8_t
{
    kPoll,
    kEvent,
    kEventSingleThread
};

template <typename T>
struct Decorator
{
    Decorator() = default;

    template <class U>
    Decorator(U&&)
    {
    }

    ara::com::SubscriptionState GetSubscriptionState()
    {
        return ara::com::SubscriptionState::kSubscribed;
    }
    void Subscribe(Int32)
    {
    }

    ara::core::Result<void> SetReceiveHandler(ara::com::EventReceiveHandler)
    {
        return ara::core::Result<void>();
    }

    void RegisterGetHandler(std::function<ara::core::Future<T>()>)
    {
    }

    void RegisterSetHandler(std::function<ara::core::Future<T>(const T&)>)
    {
    }

    void Unsubscribe()
    {
        if (update_throw_)
            throw std::runtime_error("Update throw flag");
        if (update_custom_throw_)
            throw "Custom update throw flag";
    }

    template <typename F>
    ara::core::Result<std::size_t> GetNewSamples(F&&, std::size_t)
    {
        return ara::core::Result<std::size_t>::FromValue();
    }

    void Update(const T&)
    {
        if (update_throw_)
            throw std::runtime_error("Update throw flag");
        if (update_custom_throw_)
            throw "Custom update throw flag";
    }

    ara::core::Future<T> Set(const T&)
    {
        return ara::core::Future<T>();
    }

    static bool update_throw_;
    static bool update_custom_throw_;
};

template <class T>
bool Decorator<T>::update_throw_{false};

template <class T>
bool Decorator<T>::update_custom_throw_{false};

template <typename... T>
struct ProxyMethodFireForget
{
public:
    /** \brief Default constructor */
    ProxyMethodFireForget() = default;

    template <class U>
    ProxyMethodFireForget(U&&)
    {
    }

    /* Method call operator */
    void operator()(const T...) override
    {
    }
};

template <typename MethodOutput_T, typename... T>
struct ProxyMethod
{
public:
    /** \brief Default constructor */
    ProxyMethod() = default;

    template <class U>
    ProxyMethod(U&&)
    {
    }

    /* Method call operator */
    ara::core::Future<MethodOutput_T> operator()(const T...)
    {
        return ara::core::Future<MethodOutput_T>();
    }

    // ara::com::e2e::SMState GetSMState() const noexcept override
    // {
    //     return ara::com::e2e::SMState();
    // }
};

}  // namespace com
namespace ucm
{
namespace pkgmgr
{
/**
 * Definition of output structures for methods
 */
/** Output structure for GetId **/
using OutputGetId = struct OutputGetId
{
    UCMIdentifierType get_id{};
};

/** Output structure for Finish **/
using OutputFinish = struct OutputFinish
{
    ApplicationErrorsType error_code{};
};

/** Output structure for Cancel **/
using OutputCancel = struct OutputCancel
{
    ApplicationErrorsType error_code{};
};

/** Output structure for Rollback **/
using OutputRollback = struct OutputRollback
{
    ApplicationErrorsType error_code{};
};

/** Output structure for Activate **/
using OutputActivate = struct OutputActivate
{
    ApplicationErrorsType error_code{};
};

/** Output structure for TransferStart **/
using OutputTransferStart = struct OutputTransferStart
{
    TransferIdType transfer_id{};
};

/** Output structure for TransferData **/
using OutputTransferData = struct OutputTransferData
{
    ApplicationErrorsType error_code{};
};

/** Output structure for TransferExit **/
using OutputTransferExit = struct OutputTransferExit
{
    ApplicationErrorsType error_code{};
};

/** Output structure for ProcessSwPackage **/
using OutputProcessSwPackage = struct OutputProcessSwPackage
{
    ApplicationErrorsType error_code{};
};

/** Output structure for GetSwProcessProgress **/
using OutputGetSwProcessProgress = struct OutputGetSwProcessProgress
{
    std::uint8_t progress{};
};

/** Output structure for GetSwClusterChangeInfo **/
using OutputGetSwClusterChangeInfo = struct OutputGetSwClusterChangeInfo
{
    SwClusterInfoVectorType swcluster_info{};
};

/** Output structure for DeleteTransfer **/
using OutputDeleteTransfer = struct OutputDeleteTransfer
{
    ApplicationErrorsType error_code{};
};

/** Output structure for GetSwClusterInfo **/
using OutputGetSwClusterInfo = struct OutputGetSwClusterInfo
{
    SwClusterInfoVectorType swcluster_info{};
};

/** Output structure for GetSwPackages **/
using OutputGetSwPackages = struct OutputGetSwPackages
{
    SwPackageInfoVectorType swpackage_info{};
};

/** Output structure for RevertProcessedSwPackages **/
using OutputRevertProcessedSwPackages = struct OutputRevertProcessedSwPackages
{
    ApplicationErrorsType error_code{};
};
}  // namespace pkgmgr
}  // namespace ucm
}  // namespace ara

#pragma GCC diagnostic pop

#endif /* ARA_COM_TYPES_HPP_ */
