#ifndef SERIALIZER_INCLUDED
#define SERIALIZER_INCLUDED

//this code is NOT generated
#include <string>

template<typename ST>
class serializer{
public:
    virtual void serialize(const ST* sample) const = 0;
    virtual ~serializer() = default;
};

#endif
