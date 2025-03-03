#ifndef SAMPLE_PROVIDER_HPP_
#define SAMPLE_PROVIDER_HPP_

#include "providers/IDynamicProvider.hpp"

class SampleProvider: public IDynamicProvider
{
    public:
    SampleProvider(std::string name);
    ~SampleProvider();

    std::string GetProviderName() const;
    svc::crypto::providers::Factory* GetFactory() const;
    void SetProviderId(const std::uint16_t providerId);

    private:
    const std::string mProviderName;
    std::uint16_t mProviderId;
};

IDynamicProvider* create_provider_not_configured();
void release_provider(IDynamicProvider* p);
IDynamicProvider* create_provider_configured();
IDynamicProvider* create_provider_noname();
IDynamicProvider* create_provider_nullptr();

#endif
