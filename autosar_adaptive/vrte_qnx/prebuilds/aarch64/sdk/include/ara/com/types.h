//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// Copyright © 2020-2024, Robert Bosch GmbH and ETAS GmbH and DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef ARA_COM_TYPES_H
#define ARA_COM_TYPES_H

// #include "ara/core/string_view.h"

#include "ara/com/SamplePtr.hpp"
#include "ara/com/com_error_domain.h"
#include "ara/com/runtime/runtime.h"
#include "ara/core/future.h"
#include "ara/core/instance_specifier.h"
#include "ara/core/vector.h"
#include "pipc/loan/SamplePtr.hpp"

#include <cstdint>

#include <queue>

namespace ara
{
namespace com
{
enum class NetworkBindingEnum : uint8_t
{
    RESERVED = 0,
    IMPLICIT,
    IPC,
    SOME_IP,
    DDS
};

/**
 * @brief Specification of a deployment type.
 *
 * Deployment type is the definition from the configuration point of view,
 * while network binding is used in the COM spec.
 * Not sure which term is more universal...
 */
using DeploymentType = NetworkBindingEnum;

} // namespace com
} // namespace ara

namespace ara
{
namespace com
{
/** @brief Value of an invalid instance or service id. */
static constexpr uint32_t INVALID_INSTANCE_ID{0xFFFFFFFFU};
static constexpr uint16_t INVALID_SERVICE_ID{0U};

/**
 * @brief Identifier of a certain instance of a service.
 *
 * This is needed to distinguish between different instances of exactly the same
 * service in the system.
 * Only contains instance information. Does NOT contain a fully qualified
 * name, which also contains service type information.
 *
 * @note The implementation might be changed by product vendor.
 * Only the Autosar Adaptive API must be preserved.
 *
 * @remark
 * @ID{[SWS_CM_EXT_00302_1]}
 */
class InstanceIdentifier
{
public:
    /**
     * @brief User-side constructor with input string.
     *
     * It is recommended to use InstanceSpecifiers instead of InstanceIdentifiers because it allows configuration
     * without recompilation.
     *
     * The format of the InstanceIdentifier must be the following:
     *      ara::com::InstanceIdentifier("<deployment type>:<instance id>:<service id>")
     *
     * - <deployment type> should be one of the following strings: "implicit", "ipc" or "someip". This parameter is
     * optional. If its not mentioned then "implicit" will be used by default.
     * - <instance id> must be a valid uint16 number in case of "someip", a valid uint32 number in case of
     * "implicit" or "ipc", or strings "any" or "all" can be used. This is a mandatory parameter.
     * - <service id> should be a valid uint16 number (it cannot be 0 because its reserved). This is optional
     * parameter. If its not provided, then any found service will be used.
     *
     * Examples of valid InstanceIdentifier:
     *
     * - ara::com::InstanceIdentifier("someip:1234:11"): Creates a InstanceIdentifier with instance id 1234 and service
     * id 11 that will be used with SOMEIP binding.
     * - ara::com::InstanceIdentifier("someip:any:11"): Creates a InstanceIdentifier with instance id 0xFFFFFFFF and
     * service id 11 that will be used with SOMEIP binding.
     * - ara::com::InstanceIdentifier("ipc:1234:99"): Creates a InstanceIdentifier with instance id 1234 and service id
     * 99 that will be used with IPC binding.
     *
     * The <deployment type> and <instance id> strings are case insensitive. ara::com::InstanceIdentifier("someip:1234")
     * is the same as ara::com::InstanceIdentifier("SOMEIP:1234"), and ara::com::InstanceIdentifier("someip:any:111") is
     * the same as ara::com::InstanceIdentifier("SOMEIP:ANY:111")
     *
     * The difference between the implicit and ipc deployment is based on how the arxmls are configured. If the arxml
     * files contain only the ServiceInterface configured, then ara::com::InstanceIdentifier("implicit:1234") should be
     * used. If the arxml files have configured UserDefined elements (eg: UserDefinedProvidedInstance,
     * UserDefinedRequiredInstance, UserDefinedDeployment ...), then ara::com::InstanceIdentifier("ipc:1234") should be
     * used used.
     *
     * InstanceIdentifiers with words is no longer allowed(eg: ara::com::InstanceIdentifier("myIdentifier"))
     *
     * The optional <service id> is needed in case the same process has configured multiple Provided/Required Instances
     * that have the same instance IDs and the same ServiceInterface, but with different service ID. This will help
     * distinguish which Provided/Required Instance configuration shall be used.
     */
    InstanceIdentifier(ara::core::StringView serializedFormat)
        : instanceId_(INVALID_INSTANCE_ID), serviceId_(INVALID_SERVICE_ID), deploymentType_(DeploymentType::RESERVED)
    {
        if (!checkAndSetMembers(serializedFormat))
        {
            ComErrorDomain().ThrowAsException(MakeErrorCode(ComErrc::kInvalidInstanceIdentifierString));
        }
    }

    /**
     * @brief Constructor with input string as string literal.
     *
     * This constructor is needed, if a string literal is given indirectly as constructor arg for InstanceIdentifier.
     *
     * @todo
     * Discuss this, should be supported by ara core string view or not?
     *
     * @tparam N
     */
    // RULECHECKER_comment(2, 2, check_cheap_to_copy_in_parameter, "Must be passed by reference to enable C array conversion", true)
    template<size_t N>
    InstanceIdentifier(const char (&serializedFormat)[N]) : InstanceIdentifier(ara::core::StringView(serializedFormat))
    {
    }

    /**
     * @brief Create class as per ar21-11 specification.
     *
     * @param serializedFormat The input string as a serialized instance identifier format. See ctor for details.
     * @return ara::core::Result<InstanceIdentifier> The valid instanceId or ComErrc::kInvalidInstanceIdentifierString .
     */
    static ara::core::Result<InstanceIdentifier> Create(ara::core::StringView serializedFormat) noexcept;

protected:
    /**
     * @brief Direct initialization with an integer and a deployment type.
     *
     * @remark
     * Internal constructor used by the middleware.
     */
    InstanceIdentifier(uint32_t instanceId, uint16_t serviceId, DeploymentType deploymentType)
        : instanceId_(instanceId), serviceId_(serviceId), deploymentType_(deploymentType)
    {
        if (deploymentType == DeploymentType::SOME_IP)
        {
            static_cast<void>(idString_.append("SOMEIP:"));
        }
        else if (deploymentType == DeploymentType::IPC)
        {
            static_cast<void>(idString_.append("IPC:"));
        }
        else if (deploymentType == DeploymentType::DDS)
        {
            static_cast<void>(idString_.append("DDS:"));
        }
        else
        {
            serviceId_ = INVALID_SERVICE_ID;
            static_cast<void>(idString_.append("IMPLICIT:"));
        }

        static_cast<void>(idString_.append(std::to_string(instanceId_)));
        static_cast<void>(idString_.append(":"));
        static_cast<void>(idString_.append(std::to_string(static_cast<uint32_t>(serviceId_))));
    }

public:
    /** @brief Copy constructor. */
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "Members are default initialized.", false)
    InstanceIdentifier(const InstanceIdentifier&) = default;

    /** @brief Move constructor. */
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "Members are default initialized.", false)
    InstanceIdentifier(InstanceIdentifier&&) = default;

    /** @brief Explicit destructor to comply to rule of five. */
    virtual ~InstanceIdentifier() = default;

    /** @brief Copy assignment operator. */
    // RULECHECKER_comment(1, 1, check_member_function_missing_const, "is called an explicitly-defaulted definition", false)
    InstanceIdentifier& operator=(const InstanceIdentifier&) = default;

    /** @brief Move assignment operator. */
    InstanceIdentifier& operator=(InstanceIdentifier&&) = default;

    /**
     * @brief Equal operator
     *
     * @param other The value to compare with
     * @return true In case this and other are the same.
     * @return false If deployment type or IDs don't match.
     */
    bool operator==(const InstanceIdentifier& other) const;

    /** @brief Unequal operator. */
    bool operator!=(const InstanceIdentifier& other) const;

    /** @brief Smaller operator. */
    bool operator<(const InstanceIdentifier& other) const;

    /** @brief Return the string representation of the instanceId. */
    ara::core::StringView ToString() const;

    explicit operator std::string() const;

    /** @brief Get the configured deployment type. */
    DeploymentType getDeploymentType() const
    {
        return deploymentType_;
    }

    uint32_t getInstanceId() const
    {
        return instanceId_;
    }

    uint16_t getServiceId() const
    {
        return serviceId_;
    }

private:
    /**
     * @brief Check the instance identifier string's format for validity, and set the class members.
     *
     * @param instanceIdentifierString The string.
     * @return bool Whether the string's format is valid.
     */
    bool checkAndSetMembers(ara::core::StringView instanceIdentifierString);

protected:
    /**
     * @brief The (legacy) string value.
     *
     * @remark
     * We have to keep this as long as users don't directly deliver the right serialized string view in all cases.
     */
    std::string idString_{};

    /** @brief The instance id. */
    uint32_t instanceId_;
    /** @brief The service id. */
    uint16_t serviceId_;
    /** @brief The deployment type of the instance. */
    DeploymentType deploymentType_;
};

using InstanceIdentifierContainer = ara::core::Vector<InstanceIdentifier>;

/**
 * \brief Currently we take a simple string as Service identifier of
 * a given service.
 * Might be changed...
 */
using ServiceIdentifier = std::string;
/**
 * \brief Currently we take a simple string as Version identifier of
 * a given service.
 * Might be changed...
 */
using ServiceVersion = std::string;

/**
 * @brief Handle for a triggered FindService request.
 *
 * This handle is needed to later cancel the FindService request.
 */
class FindServiceHandle
{
public:
    /** @brief Default constructor. */
    FindServiceHandle() = default;

    /** @brief Constructor with a binding and an id. */
    FindServiceHandle(NetworkBindingEnum binding, uint16_t id)
    {
        switch (binding)
        {
        case NetworkBindingEnum::IMPLICIT:
            setImplicitBinding(id);
            break;
        case NetworkBindingEnum::IPC:
            setIpcBinding(id);
            break;
        case NetworkBindingEnum::SOME_IP:
            setSomeIpBinding(id);
            break;
        case NetworkBindingEnum::DDS:
            // will be added later
            break;
        case NetworkBindingEnum::RESERVED:
        default:
            // Should not happen.
            break;
        }
    }

    /** @brief Default const Copy Constructor.*/
    // RULECHECKER_comment(1, 1, check_cheap_to_copy_in_parameter, "Cannot copy by value in copy constructor", false)
    FindServiceHandle(const FindServiceHandle&) = default;
    /** @brief Default Move Constructor. */
    FindServiceHandle(FindServiceHandle&&) = default;
    /** @brief Default Destructor. */
    ~FindServiceHandle() = default;
    /** @brief Default Copy Assignment Operator. */
    // RULECHECKER_comment(1, 1, check_cheap_to_copy_in_parameter, "Cannot copy by value in copy assignment operator", false)
    FindServiceHandle& operator=(const FindServiceHandle&) = default;
    /** @brief Default Move Assignment Operator. */
    FindServiceHandle& operator=(FindServiceHandle&&) = default;

    /** @brief Comparison Operator */
    inline bool operator==(FindServiceHandle other) const
    {
        return (handle_.fullHandle_ == other.handle_.fullHandle_);
    }

    /** @brief Smaller than Operator
     *
     * With the current implementation the presedence is someip binding > ipc binding > implicit binding. A
     * FindServiceHandle with with a someip and ipc binding is > than a handle with just a someip binding.
     */
    inline bool operator<(FindServiceHandle other) const
    {
        return (handle_.fullHandle_ < other.handle_.fullHandle_);
    }

    /** @brief Conversion to uint64. */
    explicit operator uint64_t() const
    {
        return handle_.fullHandle_;
    }

    /**
     * @brief Return the id of the handle.
     *
     * @return uint16_t
     */
    uint16_t id(NetworkBindingEnum binding) const
    {
        uint16_t handleId{0U};
        switch (binding)
        {
        case NetworkBindingEnum::IMPLICIT:
            handleId = static_cast<uint16_t>(handle_.fields.implicitHandleId);
            break;
        case NetworkBindingEnum::IPC:
            handleId = static_cast<uint16_t>(handle_.fields.ipcHandleId);
            break;
        case NetworkBindingEnum::SOME_IP:
            handleId = static_cast<uint16_t>(handle_.fields.someipHandleId);
            break;
        case NetworkBindingEnum::DDS:
            // will be added later
            break;
        case NetworkBindingEnum::RESERVED:
        default:
            break;
        }
        return handleId;
    }

    /**
     * @brief Adds the binding SOMEIP and sets the handleId to id.
     */
    void setSomeIpBinding(uint16_t id)
    {
        handle_.fields.someipFlag     = 1U;
        handle_.fields.someipHandleId = id;
    }

    /**
     * @brief Adds the binding IPC and sets the handleId to id.
     */
    void setIpcBinding(uint16_t id)
    {
        handle_.fields.ipcFlag     = 1U;
        handle_.fields.ipcHandleId = id;
    }

    /**
     * @brief Adds the binding IMPLICIT and sets the handleId to id.
     */
    void setImplicitBinding(uint16_t id)
    {
        handle_.fields.implicitFlag     = 1U;
        handle_.fields.implicitHandleId = id;
    }

    /**
     * @brief Returns whether the handle includes a SOMEIP Binding.
     *
     * @return returns true if the SOMEIP binding is set.
     */
    bool hasSomeipBinding() const
    {
        return handle_.fields.someipFlag;
    }

    /**
     * @brief Returns whether the handle includes a IPC Binding.
     *
     * @return returns true if the IPC binding is set.
     */
    bool hasIpcBinding() const
    {
        return handle_.fields.ipcFlag;
    }

    /**
     * @brief Returns whether the handle includes a IMPLICIT Binding.
     *
     * @return returns true if the IMPLICIT binding is set.
     */
    bool hasImplicitBinding() const
    {
        return handle_.fields.implicitFlag;
    }

private:
    // RULECHECKER_comment(2, 1, check_incomplete_data_member_construction, "After discussions, It was decided that a rule checker is sufficient for this rule when it applies to structs/unions.", true);
    // RULECHECKER_comment(1, 1, check_union, "There is no misleading by developers in this union's usage.", true);
    union Handle
    {
        // The ordering of this struct is important for the less than operator. someipFlag is the MSB.
        // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "After discussions, It was decided that a rule checker is sufficient for this rule when it applies to structs/unions.", true);
        struct Fields
        {
            uint64_t implicitHandleId : 16;
            uint64_t ipcHandleId : 16;
            uint64_t someipHandleId : 16;
            uint64_t reserved : 13;
            uint64_t implicitFlag : 1;
            uint64_t ipcFlag : 1;
            uint64_t someipFlag : 1;
        } fields;
        uint64_t fullHandle_{0U};
    };
    /** @brief 64-bit variable combining all possible bindings with its IDs. */
    // RULECHECKER_comment(1, 1, check_union_object, "There is no misleading by developers in this union's usage.", true);
    Handle handle_{};
};

/**
 * Container for a list of service handles.
 *
 * \see ara::com::FindService
 *
 * \note This implementation might be changed by product vendor.
 * At least the container implementation must be compliant to C++11
 * containers according to: http://en.cppreference.com/w/cpp/concept/Container
 *
 * * \remark
 * @ID{[SWS_CM_EXT_00383_1]}
 */
template<typename HandleType>
using ServiceHandleContainer = ara::core::Vector<HandleType>;

/**
 * \brief Function wrapper for handler, that gets called in case service availability
 * for services, which have been searched for via FindService() has changed.
 *
 * \remark
 * @ID{[SWS_CM_EXT_00383_1]}
 */
template<typename HandleType>
using FindServiceHandler = std::function<void(ServiceHandleContainer<HandleType>, FindServiceHandle)>;

//-------------------------Events---------------------------------------------

/**
 * \brief Definition of update policy for Events.
 *
 * \note Should be provided by platform vendor exactly like this.
 */
enum class EventCacheUpdatePolicy
{
    /**
     * With this policy new available events are
     * put in the cache by each call of Update. If they do not fit in the cache,
     * older entries (oldest first) are displaced. With this policy the
     * following applies: If the cache has been filled with a certain amount of
     * events, the amount can only remain constant (if no new event has arrived)
     * or get bigger with upcoming Update calls (if new events have been
     * arrived).
     */
    kLastN,
    /**
     * With this policy in each update the
     * cache gets cleared and then filled with the newest arrived events. Even
     * if NO event has arrived since the last call to Update, the cache gets
     * cleared/emptied.
     */
    kNewestN
};

/**
 * \brief Receive handler method, which is semantically a void(void) function.
 *
 * \note This implementation might be changed by product vendor.
 *
 * \remark
 * @ID{[SWS_CM_EXT_00309_1]}
 */
using EventReceiveHandler = std::function<void(void)>;

/**
 * \brief Function representing a Filter Function provided by the programmer.
 *
 * \return true if to accept/keep the sample in the Update() call.
 */
template<typename SampleType>
using FilterFunction = std::function<bool(const SampleType&)>;

/**
 * \brief Definition of the subscription state of an Event.
 *
 * \remark
 * @ID{[SWS_CM_EXT_00310_1]}
 */
enum class SubscriptionState : std::uint8_t
{
    kSubscribed,
    kNotSubscribed,
    kSubscriptionPending
};

/**
 * @brief Definition of SubscriptionStateChangeHandler.
 *
 * @remark
 * @ID{[SWS_CM_EXT_00311]}
 */
using SubscriptionStateChangeHandler = std::function<void(SubscriptionState)>;

// TODO: Not part of the public interface, remove later
template<typename T>
using UniquePtr = std::unique_ptr<T>;

using EventIdentifier = std::string;

//-------------Samples--------------------------------------------------

/**
 * \brief Sample allocatee pointer definition.
 *
 * \remark
 * @ID{[SWS_CM_EXT_00308_1]}
 */
template<typename SampleType>
using SampleAllocateePtr = pipc::loan::SamplePtr<SampleType>;

/**
 * Pointer to a sample
 *
 * \note This implementation might be changed by product vendor.
 */
template<typename SampleType>
using SamplePtr = ara::com::internal::SamplePtr<const SampleType>;

/**
 * \brief Container for a list of sample-pointers received via event communication.
 *
 *
 * \note This implementation might be changed by product vendor.
 * At least the container implementation must be compliant to C++11
 * containers according to: http://en.cppreference.com/w/cpp/concept/Container
 *
 */
template<typename SamplePtrType>
using SampleContainer = std::deque<SamplePtrType>;

/**
 * Converter function from an ARA sample to a custom transport
 * \note the template arguments are in the order of first the inputs and then outputs, similar to
 * EventGatewayTransportSender/-Receiver
 */
template<typename SampleMetaData, typename SampleType, typename TransportType>
using SampleToTransportConverter = std::function<void(const SampleMetaData&, const SampleType&, TransportType&)>;

/**
 * Converter function from a custom transport to an ARA sample
 * \note the template arguments are in the order of first the inputs and then outputs, similar to
 * EventGatewayTransportSender/-Receiver
 */
template<typename TransportType, typename SampleMetaData, typename SampleType>
using TransportToSampleConverter = std::function<void(const TransportType&, SampleMetaData&, SampleType&)>;

//-------------Methods--------------------------------------------------

/**
 * \brief Request processing modes for the service implementation side
 * (skeleton).
 * \attention kInvalidEvent was added as state, however, to address the cases when astree warnings occur due to
 * incomplete data initialization, just throwing an exception at runtime is not sufficient
 * \remark
 * @ID{[SWS_CM_EXT_00301_1]}
 */
enum class MethodCallProcessingMode : std::uint8_t
{
    kPoll,
    kEvent,
    kEventSingleThread,
    kInvalidEvent
};

} // namespace com
} // namespace ara

#endif // COM_COM_TYPES_HPP
