#ifndef MY_FACTORY_HPP
#define MY_FACTORY_HPP

class MySkeleton;

class MyFactory
{
public:
    static void createBindingFor(MySkeleton &skeleton);
};

#endif // MY_FACTORY