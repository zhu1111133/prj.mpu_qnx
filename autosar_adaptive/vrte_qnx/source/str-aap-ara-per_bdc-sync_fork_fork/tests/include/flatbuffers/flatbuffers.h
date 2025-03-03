#ifndef TESTS_FLATC_FLATBUFFERS_FLATBUFFERS_H
#define TESTS_FLATC_FLATBUFFERS_FLATBUFFERS_H

#include <cstdint>
#include <memory>
#include <string>
#include <type_traits>
#include <vector>

namespace flatbuffers
{

using String = std::string;

template <class T>
using Vector = std::vector<T>;

template <class T>
class Offset
{
public:
    using element_type = T;

    Offset() noexcept = default;

    Offset(std::nullptr_t) noexcept
        : m_ptr(nullptr)
    { }

    Offset(T* ptr) noexcept
        : m_ptr(ptr)
    { }

    Offset(std::unique_ptr<T>&& ptr) noexcept
        : m_ptr(std::move(ptr))
    { }

    Offset(Offset&&) noexcept = default;

    Offset&
    operator=(Offset&&) noexcept = default;

    T*
    operator->() noexcept
    {
        return m_ptr.operator->();
    }

    const T*
    operator->() const noexcept
    {
        return m_ptr.operator->();
    }

    T&
    operator*() noexcept
    {
        return m_ptr.operator*();
    }

    const T&
    operator*() const noexcept
    {
        return m_ptr.operator*();
    }

    operator T*() noexcept
    {
        return m_ptr.get();
    }

    operator const T*() const noexcept
    {
        return m_ptr.get();
    }

    operator bool() const noexcept
    {
        return static_cast<bool>(m_ptr);
    }

private:
    std::unique_ptr<T> m_ptr;
};

template <class T>
using OffsetVector = Vector<Offset<T>>;

}  // namespace flatbuffers

#define USING_FLATBUFFERS_TYPES                                 \
    using String = ::flatbuffers::String;                       \
    template <class T> using Vector = ::flatbuffers::Vector<T>; \
    template <class T> using Offset = ::flatbuffers::Offset<T>; \
    template <class T> using OffsetVector = ::flatbuffers::OffsetVector<T>

#endif  // TESTS_FLATC_FLATBUFFERS_FLATBUFFERS_H
