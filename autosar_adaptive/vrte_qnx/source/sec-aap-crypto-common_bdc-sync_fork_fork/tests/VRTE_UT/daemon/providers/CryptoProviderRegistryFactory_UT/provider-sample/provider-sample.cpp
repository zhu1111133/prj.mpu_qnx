#include "provider-sample.hpp"
#include "providers/dummy_lcp/Factory.hpp"


using namespace svc::crypto::providers;

SampleProvider::SampleProvider(std::string name): mProviderName{name}
{
}

SampleProvider::~SampleProvider() {}

std::string SampleProvider::GetProviderName() const
{
    return mProviderName;
}

void SampleProvider::SetProviderId(const std::uint16_t providerId)
{
    mProviderId = providerId;
}

Factory* SampleProvider::GetFactory() const
{
    static svc::crypto::providers::dummy_lcp::Factory f;
    return &f;
}

IDynamicProvider* create_provider_not_configured()
{
    return new SampleProvider("UT_SAMPLE_PROVIDER_NOT_CONFIGURED");
}

void release_provider(IDynamicProvider* p)
{
    delete p;
}

IDynamicProvider* create_provider_configured()
{
    return new SampleProvider("SAMPLE_PROVIDER_1");
}

IDynamicProvider* create_provider_noname()
{
    const std::string emptyName;
    return new SampleProvider(emptyName);
}

IDynamicProvider* create_provider_nullptr()
{
    return nullptr;
}
