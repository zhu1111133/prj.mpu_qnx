#ifndef TESTS_VRTE_UT_DAEMON_STUBS_FLATBUFFERS_FLATBUFFERS
#define TESTS_VRTE_UT_DAEMON_STUBS_FLATBUFFERS_FLATBUFFERS

#include <iostream>
#include <memory>
#include <string>
#include <vector>

namespace flatbuffers
{
template<typename T>
struct Offset;

template<typename S>
bool operator==(Offset<S> op1, Offset<S> op2)
{
    return (op1->obj == op2->obj);
}
template<typename T>
struct Offset
{
    Offset()
    {
        obj = std::make_shared<T>();
    }

    T* operator->()
    {
        return obj.get();
    }

    bool operator!() const
    {
        return (nullptr == obj);
    }

    void SetObj(const std::shared_ptr<T> other)
    {
        obj = other;
    }

    std::shared_ptr<T> obj;
};

template<typename T>
using Vector = std::vector<T>;

using String = std::string;
} // namespace flatbuffers

#endif /* TESTS_VRTE_UT_DAEMON_STUBS_FLATBUFFERS_FLATBUFFERS */
