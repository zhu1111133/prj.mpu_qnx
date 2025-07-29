#pragma once

//Code NOT generated

template <typename ST>
class IEventSender
{
public:
    virtual ~IEventSender() {}
    virtual void do_work(ST& myValue) = 0;
};
