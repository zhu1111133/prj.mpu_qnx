#ifndef ARA_CORE_SPAN_H_
#define ARA_CORE_SPAN_H_

#include <cstddef>
#include <vector>

namespace ara {
namespace core {

template<typename T>
class Span {
public:
    Span() : data_(nullptr), size_(0) {}
    Span(T* data, std::size_t size) : data_(data), size_(size) {}
    
    template<typename U>
    Span(const std::vector<U>& vec) : data_(const_cast<T*>(reinterpret_cast<const T*>(vec.data()))), size_(vec.size()) {}
    
    T* data() { return data_; }
    const T* data() const { return data_; }
    
    std::size_t size() const { return size_; }
    
    bool empty() const { return size_ == 0; }
    
    T& operator[](std::size_t idx) { return data_[idx]; }
    const T& operator[](std::size_t idx) const { return data_[idx]; }
    
private:
    T* data_;
    std::size_t size_;
};

} // namespace core
} // namespace ara

#endif // ARA_CORE_SPAN_H_
