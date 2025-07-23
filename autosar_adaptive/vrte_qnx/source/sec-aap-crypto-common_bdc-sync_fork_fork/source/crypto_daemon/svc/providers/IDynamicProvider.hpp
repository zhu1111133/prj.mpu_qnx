/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#ifndef IDYNAMICPROVIDER_HPP
#define IDYNAMICPROVIDER_HPP

#include "providers/Factory.hpp"

/// @brief Interface class for dynamically loadable crypto provider
/// @details APIs are exposed to the user via the IDynamicProvider interface.
class IDynamicProvider
{
public:
    IDynamicProvider() = default;
    virtual ~IDynamicProvider() = default;

    ///	@brief Returns the name of Dynamically loaded provider
    ///
    ///	@details
    ///	@return  Provider name as string
    virtual std::string GetProviderName() const = 0;

    ///	@brief Returns the factory class instance pointer of the provider
    ///
    ///	@details
    ///	@return  Provider factory pointer
    virtual svc::crypto::providers::Factory* GetFactory() const = 0;

    ///	@brief Set an id for the provider
    /// @param providerId ID of the provider
    ///	@details
    ///
    virtual void SetProviderId(const std::uint16_t providerId) = 0;
};

// the types of the class factories
// coverity[autosar_cpp14_m3_4_1_violation] Because of better readability and maintenance.
typedef IDynamicProvider* create_t();
typedef void destroy_t(IDynamicProvider*);

#endif
