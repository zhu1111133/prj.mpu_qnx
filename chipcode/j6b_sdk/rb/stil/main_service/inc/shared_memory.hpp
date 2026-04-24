#ifndef SHARED_MEMORY_HPP
#define SHARED_MEMORY_HPP

#include <string>
#include <cstddef>

class SharedMemory {
public:
    SharedMemory(const std::string& name, size_t size);
    ~SharedMemory();

    bool open();
    void* get_address() const;
    bool write(const void* data, size_t data_size);
    bool read(void* buffer, size_t buffer_size);
    void close();
    bool is_open() const;

private:
    std::string name_;
    size_t size_;
    int fd_;
    void* addr_;
};

#endif // SHARED_MEMORY_HPP