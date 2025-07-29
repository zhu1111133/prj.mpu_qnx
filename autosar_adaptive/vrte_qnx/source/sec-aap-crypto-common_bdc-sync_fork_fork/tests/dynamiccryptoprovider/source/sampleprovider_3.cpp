#include "provider-sample.hpp"
#include "Factory.hpp"
#include "Globals.hpp"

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
    svc::crypto::providers::plugin_brnd::Globals::Get().SetMyProviderId(providerId);
}

Factory* SampleProvider::GetFactory() const
{
    static plugin_brnd::Factory f;
    return &f;
}

extern "C" IDynamicProvider* create_provider()
{
    return new SampleProvider("SAMPLE_PROVIDER_NOT_CONFIGURED");
}

extern "C" void release_provider(IDynamicProvider* p)
{
    delete p;
}
