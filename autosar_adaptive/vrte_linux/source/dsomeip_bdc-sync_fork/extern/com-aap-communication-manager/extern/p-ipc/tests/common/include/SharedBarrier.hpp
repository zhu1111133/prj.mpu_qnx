#ifndef TESTS_COMMON_SHARED_BARRIER_HPP
#define TESTS_COMMON_SHARED_BARRIER_HPP

#include <assert.h>
#include <errno.h>
#include <fcntl.h>
#include <iostream>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <thread>
#include <unistd.h>

/**
 * @brief Inter-Process barrier with namespace mapping.
 *
 * @todo
 * The SharedBarrier is unstable if a test was not properly
 * terminated. Make only one proc in tests create it and others
 * only open it.
 * Or clean up all barriers in a test clean_up function...
 *
 *
 */
class SharedBarrier
{
public:
    SharedBarrier(const char* name, unsigned int count) : name_(name)
    {
        std::string path = "/";
        path += name;
        fd_ = shm_open(path.c_str(), O_RDWR | O_CREAT | O_EXCL, 0666);
        if (fd_ > 0)
        {
            int ret = ftruncate64(fd_, sizeof(pthread_barrier_t));
            static_cast<void>(ret);
            barrier_ = static_cast<pthread_barrier_t*>(
                mmap64(0, sizeof(pthread_barrier_t), PROT_READ | PROT_WRITE, MAP_SHARED, fd_, 0));
            pthread_barrierattr_t attr;
            pthread_barrierattr_init(&attr);
            pthread_barrierattr_setpshared(&attr, PTHREAD_PROCESS_SHARED);
            int result = pthread_barrier_init(barrier_, &attr, count);
            static_cast<void>(result);
            std::cout << "Created new shared barrier (" << name << ")" << std::endl;
        }
        else
        {
            assert(errno == EEXIST);
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
            fd_      = shm_open(path.c_str(), O_RDWR, 0666);
            barrier_ = static_cast<pthread_barrier_t*>(
                mmap64(0, sizeof(pthread_barrier_t), PROT_READ | PROT_WRITE, MAP_SHARED, fd_, 0));
            std::cout << "Attached to existing shared barrier (" << name << ")" << std::endl;
        }
    }

    ~SharedBarrier()
    {
        shm_unlink(name_);
    }

    void wait()
    {
        int result = pthread_barrier_wait(barrier_);
        static_cast<void>(result);
    }

private:
    const char* name_;
    pthread_barrier_t* barrier_;
    int fd_;
};

#endif // TESTS_COMMON_BARRIER_HPP
