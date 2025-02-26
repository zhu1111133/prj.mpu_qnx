//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================
#ifndef STUBTHREAD_H_INCLUDED
#define STUBTHREAD_H_INCLUDED

namespace std
{

class Stub_thread
{
public:
    template<typename _Tp>
        using __remove_cvref_t
        = typename remove_cv<typename remove_reference<_Tp>::type>::type;
    template<typename... _Cond>
        using _Require = typename enable_if<__and_<_Cond...>::value>::type;
    template<typename _Tp>
    using __not_same = __not_<is_same<__remove_cvref_t<_Tp>, Stub_thread>>;
    template<typename _Callable, typename... _Args,
        typename = _Require<__not_same<_Callable>>>
    explicit
    Stub_thread(_Callable&& , _Args&&...)
    {
        m_joinableCnt = 0;
    }

    bool joinable()
    {
        if(m_joinableCnt > 1)
        {
            return true;
        }
        m_joinableCnt++;
        return false;
    }
    void join(){}

    uint32_t m_joinableCnt;
};

} // namespace std

#endif // STUBTHREAD_H_INCLUDED