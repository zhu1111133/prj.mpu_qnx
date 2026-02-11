#include "shared_memory.hpp"
#include <sys/mman.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <stdexcept>

SharedMemory::SharedMemory(const std::string& name, size_t size)
    : name_(name), size_(size), fd_(-1), addr_(nullptr) {}

SharedMemory::~SharedMemory() {
    //close();
}

bool SharedMemory::open() {
    // Create or open a shared memory object
    fd_ = shm_open(name_.c_str(), O_CREAT | O_RDWR, 0666);
    if (fd_ == -1) {
        return false;
    }

    // Set the size of the shared memory object
    if (ftruncate(fd_, size_) == -1) {
        ::close(fd_);
        shm_unlink(name_.c_str());
        return false;
    }

    // Map the shared memory object into the process's address space
    addr_ = mmap(NULL, size_, PROT_READ | PROT_WRITE, MAP_SHARED, fd_, 0);
    if (addr_ == MAP_FAILED) {
        ::close(fd_);
        shm_unlink(name_.c_str());
        return false;
    }

    return true;
}

void* SharedMemory::get_address() const {
    return addr_;
}   

bool SharedMemory::write(const void* data, size_t data_size) {
    if (!is_open() || data_size > size_) {
        return false;
    }
    memcpy(addr_, data, data_size);
    return true;
}

bool SharedMemory::read(void* buffer, size_t buffer_size) {
    if (!is_open() || buffer_size > size_) {
        return false;
    }
    memcpy(buffer, addr_, buffer_size);
    return true;
}

void SharedMemory::close() {
    if (addr_ != nullptr && addr_ != MAP_FAILED) {
        munmap(addr_, size_);
        addr_ = nullptr;
    }
    if (fd_ != -1) {
        ::close(fd_);
        fd_ = -1;
    }
    // The creator of the shared memory should be responsible for unlinking.
    // For simplicity in this example, we unlink on close.
    shm_unlink(name_.c_str());
}

bool SharedMemory::is_open() const {
    return fd_ != -1 && addr_ != nullptr && addr_ != MAP_FAILED;
}
