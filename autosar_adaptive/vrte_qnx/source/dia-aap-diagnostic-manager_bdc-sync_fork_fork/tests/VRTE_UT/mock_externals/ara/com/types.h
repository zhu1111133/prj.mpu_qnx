//! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_MOCK_EXTERNALS_ARA_COM_TYPES_H_INCLUDED
#define TESTS_VRTE_UT_MOCK_EXTERNALS_ARA_COM_TYPES_H_INCLUDED

#include <functional>
#include <memory>
#include <string>
#include <vector>

#include <ara/core/string.h>
#include <ara/core/result.h>
#include <ara/core/string_view.h>

#include <gmock/gmock.h>
#include <mock_delegatee.h>
namespace ara {

namespace com {

/** @brief Forward declaration of InstanceIdentifier. */
class InstanceIdentifier;

static constexpr char AnyStringID[] = "65535";

enum class SerializationTechnologyEnum
{
   SIGNAL_BASED = 0,
   SOME_IP
};


enum class TransportLayerProtocolEnum
{
   TCP = 0,
   UDP
};
enum class NetworkBindingEnum : uint8_t
{
   RESERVED = 0,
   IMPLICIT,
   IPC,
   SOME_IP,
   UNKNOWN
};

/**
 * @brief Specification of a deployment type.
 *
 * Deployment type is the definition from the configuration point of view,
 * while network binding is used in the COM spec.
 * Not sure which term is more universal...
 */
using DeploymentType = NetworkBindingEnum;

}

}

namespace com {

class ComMockDelegatee
   : public MockDelegatee<ComMockDelegatee>
{
public:
   static inline const char* GetMockName()
   {
      return "ComMockDelegatee";
   }

   static ComMockDelegatee& GetDelegatee()
   {
      return MockDelegatee<ComMockDelegatee>::GetDelegatee();
   }

   MOCK_METHOD( void, SetDeploymentType, ( ara::com::InstanceIdentifier& instanceIdentifier, ara::com::DeploymentType deploymentType ) );
};

/**
 * @brief Set the deployment type of an InstanceIdentifier.
 *
 * Currently called internally by generated Proxy & Skeleton code, because only they know
 * if the instanceIdentifier is meant for Ipc or SomeIp deployment.
 *
 * @remark
 * Defined outside of ara::com as it shall not be perceived as a public interface.
 */
void inline SetDeploymentType( ara::com::InstanceIdentifier& instanceIdentifier, ara::com::DeploymentType deploymentType )
{
   ComMockDelegatee::GetDelegatee().SetDeploymentType( instanceIdentifier, deploymentType );
}

} // namespace com

namespace ara {

namespace com {

class InstanceIdentifier
{
public:
   InstanceIdentifier()
   {
   }

   InstanceIdentifier( const ara::core::StringView str )
      : m_instance( str )
   {
   }

   ara::core::StringView ToString() const
   {
      return m_instance;
   }

   inline bool operator==( const InstanceIdentifier& other ) const
   {
      return( m_instance == other.m_instance );
   }

   /** @brief Copy assignment. */
   InstanceIdentifier& operator=( const InstanceIdentifier& other ) = default;

   /** @brief Copy constructor. */
   InstanceIdentifier( const InstanceIdentifier& other ) = default;

   bool operator<( const InstanceIdentifier& other ) const
   {
      return( m_instance < other.ToString() );
   }

   /** \brief Static instance providing instance wildcard semantics. */
   static const InstanceIdentifier Any;


   operator std::string() const {
      return m_instance.c_str();
   }

   /** @brief Get the configured deployment type. */
   DeploymentType getDeploymentType() const
   {
      return deploymentType_;
   }

   /** @brief Get the configured instance id. */
   uint32_t getInstanceId() const
   {
      return id_;
   }

   /** @brief Get the configured service id. */
   uint16_t getServiceId() const
   {
      return serviceId_;
   }

   /**
    * @brief Get the underlying id_ value.
    *
    * @remark
    * Used internally by the middleware.
    */
   constexpr operator uint32_t() const
   {
      return id_;
   }

   InstanceIdentifier( uint32_t id, uint16_t serviceId, DeploymentType deploymentType = NetworkBindingEnum::IMPLICIT )
      : m_instance(),
        id_( id ),
        serviceId_( serviceId ),
        deploymentType_( deploymentType )
   {
   }

   static ara::core::Result<InstanceIdentifier> Create( ara::core::StringView serializedFormat ) noexcept;


   ara::core::String m_instance;

   /** @brief The instance id. */
   uint32_t id_ { 0 };
   /** @brief The service id. */
   uint16_t serviceId_ { 0 };
   /** @brief The deployment type of the instance. */
   DeploymentType deploymentType_ { DeploymentType::UNKNOWN };
};


class InstanceIdentifierMock
   : public MockDelegatee<InstanceIdentifierMock>
{
public:
   static inline const char* GetMockName()
   {
      return "InstanceIdentifierMock";
   }

   static InstanceIdentifierMock& GetDelegatee()
   {
      return MockDelegatee<InstanceIdentifierMock>::GetDelegatee();
   }

   MOCK_METHOD( ara::core::Result<InstanceIdentifier>, Create, ( ara::core::StringView ) );
};


using InstanceIdentifierContainer = std::vector<InstanceIdentifier>;
using ServiceIdentifier           = std::string;
using ServiceVersion              = std::string;
using FindServiceHandle           = uint32_t;
template<typename HandleType>
using ServiceHandleContainer = std::vector<HandleType>;
template<typename HandleType>
using FindServiceHandler = std::function<void ( ServiceHandleContainer<HandleType>, FindServiceHandle )>;


//-------------------------Events---------------------------------------------

enum class EventCacheUpdatePolicy : uint8_t
{
   kLastN,
   kNewestN
};

using EventReceiveHandler = std::function<void ( void )>;

enum class SubscriptionState
{
   kSubscribed,
   kNotSubscribed,
   kSubscriptionPending
};

using SubscriptionStateChangeHandler = std::function<void ( SubscriptionState )>;

template<typename T>
using UniquePtr = std::unique_ptr<T>;

using EventIdentifier = std::string;

//-------------Samples--------------------------------------------------

template<typename SampleType>
using SampleAllocateePtr = std::unique_ptr<SampleType>;

template<typename SampleType>
using SamplePtr = std::unique_ptr<const SampleType>;

template<typename T>
using UniquePtr = std::unique_ptr<T>;
//-------------Methods--------------------------------------------------
enum class MethodCallProcessingMode : uint8_t
{
   kPoll,
   kEvent,
   kEventSingleThread
};

} // namespace com

} // namespace ara


#endif // TESTS_VRTE_UT_MOCK_EXTERNALS_ARA_COM_TYPES_H_INCLUDED
