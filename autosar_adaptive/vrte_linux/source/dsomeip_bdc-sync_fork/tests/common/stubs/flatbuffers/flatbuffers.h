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

    std::shared_ptr<T> obj;
};

template<typename T>
using Vector = std::vector<T>;
} // namespace flatbuffers

#endif // FLATBUFFERS_H_
