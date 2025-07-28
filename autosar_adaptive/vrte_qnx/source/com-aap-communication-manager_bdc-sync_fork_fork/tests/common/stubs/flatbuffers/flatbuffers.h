#ifndef FLATBUFFERS_H_
#define FLATBUFFERS_H_

#include <iostream>
#include <memory>
#include <string>
#include <vector>

namespace flatbuffers
{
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

    const T* operator->() const
    {
        return obj.get();
    }

    operator T*()
    {
        return obj.get();
    }

    operator const T*() const
    {
        return obj.get();
    }

    std::shared_ptr<T> obj;
};

struct String : std::string
{
    using std::string::string;
    std::string str() const
    {
        return std::string(c_str(), size());
    }
};

template<typename T>
using Vector = std::vector<T>;
} // namespace flatbuffers

#endif // FLATBUFFERS_H_
