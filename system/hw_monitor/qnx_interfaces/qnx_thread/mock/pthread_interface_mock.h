#ifndef __PTHREAD_INTERFACE_MOCK_H__
#define __PTHREAD_INTERFACE_MOCK_H__

#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include "pthread_interface.h"
namespace bosch {
namespace hwmonitor {
namespace pthread{

class PthreadMock : public IPthread
{
public:
    virtual ~PthreadMock() = default;

    MOCK_METHOD1(w_pthread_attr_init, int (pthread_attr_t *));
    MOCK_METHOD2(w_pthread_attr_setdetachstate, int(pthread_attr_t *,int));
    MOCK_METHOD4(w_pthread_create, int (pthread_t *, const pthread_attr_t *, void *(*) (void *), void *));
    MOCK_METHOD2(w_pthread_join, int(pthread_t, void **));
    MOCK_METHOD2(w_pthread_setcancelstate, int(int, int *));
    MOCK_METHOD2(w_pthread_setcanceltype, int(int, int *));
    MOCK_METHOD1(w_pthread_cancel, int (pthread_t));
    MOCK_METHOD0(w_pthread_testcancel, void (void));

    MOCK_METHOD2(w_ThreadCtl, int(int, void *));

};
}
}
}
#endif // __PTHREAD_INTERFACE_MOCK_H__
