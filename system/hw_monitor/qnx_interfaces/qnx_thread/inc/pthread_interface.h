#ifndef PTHREAD_INTERFACE_H_
#define PTHREAD_INTERFACE_H_ /*PRQA S 5003, 0204 EOF*/

#include <pthread.h>
#include <thread>
namespace bosch {
namespace hwmonitor {
namespace pthread {

class IPthread
{
public:
    virtual ~IPthread() = default;

    virtual int32_t w_pthread_attr_init(pthread_attr_t *) = 0;
    virtual int32_t w_pthread_attr_setdetachstate(pthread_attr_t *attr, int32_t detachstate) = 0;
    virtual int32_t w_pthread_create(pthread_t *, const pthread_attr_t *, void *(*) (void *), void *) = 0;
    virtual int32_t w_pthread_join(pthread_t __th, void **__thread_return) = 0;
    virtual int32_t w_pthread_setcancelstate (int32_t __state, int32_t *__oldstate) = 0;
    virtual int32_t w_pthread_setcanceltype (int32_t __type, int32_t *__oldtype) = 0;
    virtual int32_t w_pthread_cancel (pthread_t __th) = 0;
    virtual void w_pthread_testcancel (void) = 0;

    virtual int32_t w_ThreadCtl(int32_t cmd, void * data) = 0;
};

class PThread: public IPthread
{
public:
    ~PThread() override = default;

    int32_t w_pthread_attr_init(pthread_attr_t *) override;
    int32_t w_pthread_attr_setdetachstate(pthread_attr_t *attr, int32_t detachstate) override;

    int32_t w_pthread_create(pthread_t *, const pthread_attr_t *, void *(*) (void *), void *) override;
    int32_t w_pthread_join(pthread_t __th, void **__thread_return) override;
    int32_t w_pthread_setcancelstate (int32_t __state, int32_t *__oldstate) override;
    int32_t w_pthread_setcanceltype (int32_t __type, int32_t *__oldtype) override;
    int32_t w_pthread_cancel (pthread_t __th) override;
    void w_pthread_testcancel (void) override;

    int32_t w_ThreadCtl(int32_t cmd, void * data) override;

};
}
}
}
#endif // PTHREAD_INTERFACE_H_
