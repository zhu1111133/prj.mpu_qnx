#include "MockDl.hpp"

#include "util/CryptoLog.hpp"

MockDl::MockDl()
{
    mPtr = this;
}

MockDl::~MockDl()
{
    mPtr = nullptr;
}

MockDl* MockDl::mPtr = nullptr;

extern "C" void *dlopen(const char *__file, int __mode)
{
    return MockDl::mPtr->dlopen(__file, __mode);
}

extern "C" int dlclose(void *__handle)
{
    return MockDl::mPtr->dlclose(__handle);
}

extern "C" void *dlsym(void *__restrict __handle, const char *__restrict __name)
{
    if(__name == static_cast<const char*>("create_provider"))
    {
        if(MockDl::mPtr->providerSelect() == 0U)
        {
            return (void*)&create_provider_not_configured;
        }
        else if (MockDl::mPtr->providerSelect() == 1U)
        {
            return (void*)&create_provider_configured;
        }
        else if (MockDl::mPtr->providerSelect() == 2U)
        {
            return (void*)create_provider_noname;
        }
        else if (MockDl::mPtr->providerSelect() == 3U)
        {
            return (void*)create_provider_nullptr;
        }
        else
        {
            return MockDl::mPtr->dlsym(__handle, __name);
        }
    }
    else if(__name == static_cast<const char*>("release_provider"))
    {
        return (void*)&release_provider;
    }
    else
    {
        return MockDl::mPtr->dlsym(__handle, __name);
    }
}

extern "C" char *dlerror (void)
{
    return MockDl::mPtr->dlerror();
}
