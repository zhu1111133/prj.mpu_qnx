#ifndef MOCKDL_HPP
#define MOCKDL_HPP

#include <gmock/gmock.h>

#include "provider-sample/provider-sample.hpp"

using namespace ::testing;

class MockDl
{
public:
    static MockDl* mPtr;

    MockDl();
    virtual ~MockDl();
    
    MOCK_METHOD(uint8_t* , dlopen, (const char *__file, int __mode), ());
    MOCK_METHOD(int, dlclose, (void *__handle), ());
    MOCK_METHOD(void*, dlsym, (void *__restrict __handle,
		                       const char *__restrict __name), ());
    MOCK_METHOD(char*, dlerror, (), ());
    MOCK_METHOD(int, providerSelect, (), ());
};

#endif  // MOCKDL_HPP
