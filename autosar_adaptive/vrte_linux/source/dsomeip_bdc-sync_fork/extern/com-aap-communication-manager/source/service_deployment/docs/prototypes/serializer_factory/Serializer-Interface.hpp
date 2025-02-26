#ifndef SERIALIZER_INTERFACE_INCLUDED
#define SERIALIZER_INTERFACE_INCLUDED

//this code is NOT generated

template<typename ST>
class serializer{
public:
    virtual void serialize(const ST* sample) const = 0;
    virtual ~serializer() = default;
};

#endif
