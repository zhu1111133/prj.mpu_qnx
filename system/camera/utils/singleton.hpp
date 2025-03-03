/**
* @swcomponent Driver Assistance Component
* @{
* @file Singleton.h
* @brief This header file defines a common singleton template class,
* which provide a function to get instance.
* @copyright (C) 2021 Robert Bosch GmbH.
*                The reproduction, distribution and utilization of this file as
*                well as the communication of its contents to others without express
*                authorization is prohibited. Offenders will be held liable for the
*                payment of damages. All rights reserved in the event of the grant
*                of a patent, utility model or design.
* @}
*/

#ifndef __SINGLETON_H__
#define __SINGLETON_H__


template <typename T>
class Singleton
{
public:
    static T* getInstance(void) {
        if (0 == inst) inst = new T();
        return inst;
    };
    static void delInstance(void) {
        if (0 != inst) delete inst;
        inst = 0;
    };
protected:
    Singleton(void) { };
    virtual ~Singleton(void) {
    };

private:
    static T *inst;
    Singleton(const Singleton&) { };
    Singleton& operator = (const Singleton &) { };

};

template <typename T>
T* Singleton<T>::inst = 0;


#endif /* __H_INTERFACE_SINGLETON_H__ */
