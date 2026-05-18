#ifndef ARA_CORE_SPAN_H_
#define ARA_CORE_SPAN_H_

#include <cstddef>

namespace ara {
namespace core {

template <typename T>
class Span {
public:
    Span() : m_data(nullptr), m_size(0U) {}
    Span(T* data, std::size_t size) : m_data(data), m_size(size) {}

    T* data() const { return m_data; }
    std::size_t size() const { return m_size; }

private:
    T* m_data;
    std::size_t m_size;
};

} // namespace core
} // namespace ara

#endif // ARA_CORE_SPAN_H_
