/// @copyright Copyright (C) 2022 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
///
/// @brief utilities for moving average calculations

#ifndef RB_VFC_AVERAGE_INL_INCLUDED
#define RB_VFC_AVERAGE_INL_INCLUDED

#include <iterator>                 // used for iterator_traits

namespace vfc
{

template <typename ValueType, vfc::int32_t WindowSize, typename SummationStrategy, typename ResultValueType, typename SumValueType>
inline
void vfc::TMovingAverage<ValueType, WindowSize, SummationStrategy, ResultValueType, SumValueType>::add(const ValueType& f_val)
{
    addInternal(f_val, SummationStrategy{});
}

template <typename ValueType, vfc::int32_t WindowSize, typename SummationStrategy, typename ResultValueType, typename SumValueType>
inline
void vfc::TMovingAverage<ValueType, WindowSize, SummationStrategy, ResultValueType, SumValueType>::reset()
{
    m_average = ValueType{0};
    m_averageComputed = false;
    m_buffer.clear();
    m_currentSum = ValueType{0};
}

template <typename ValueType, vfc::int32_t WindowSize, typename SummationStrategy, typename ResultValueType, typename SumValueType>
template<typename Iterator>
inline
vfc::TMovingAverage<ValueType, WindowSize, SummationStrategy, ResultValueType, SumValueType>::TMovingAverage(Iterator f_first, Iterator f_second)
: m_average{}
, m_averageComputed{false}
, m_buffer{}
{
    static_assert(vfc::TIsSameType<ValueType, typename stlalias::iterator_traits<Iterator>::value_type>::value,"Iterator needs to provide same type as ValueType");
    fill(f_first, f_second, SummationStrategy{});
}

template <typename ValueType, vfc::int32_t WindowSize, typename SummationStrategy, typename ResultValueType, typename SumValueType>
template<typename Iterator>
inline
void vfc::TMovingAverage<ValueType, WindowSize, SummationStrategy, ResultValueType, SumValueType>::fill(Iterator f_first, Iterator f_second, vfc::intern::CPreCalculationUpdateStrategy&&)
{
    for (; f_first != f_second; ++f_first)
    {
        m_buffer.push(*f_first);
    }
    m_currentSum = SummationStrategy::calc(m_buffer, m_currentSum, ValueType{});
    m_average = SummationStrategy::template getResult<ResultValueType, SumValueType>(m_currentSum, m_buffer.size());
    m_averageComputed = true;
}

template <typename ValueType, vfc::int32_t WindowSize, typename SummationStrategy, typename ResultValueType, typename SumValueType>
template<typename Iterator>
inline
void vfc::TMovingAverage<ValueType, WindowSize, SummationStrategy, ResultValueType, SumValueType>::fill(Iterator f_first, Iterator f_second, vfc::intern::CPostCalculationUpdateStrategy&&)
{
    for (; f_first != f_second; ++f_first)
    {
        addInternal(*f_first, SummationStrategy{});
    }
}


template <typename ValueType, vfc::int32_t WindowSize, typename SummationStrategy, typename ResultValueType, typename SumValueType>
inline
void vfc::TMovingAverage<ValueType, WindowSize, SummationStrategy, ResultValueType, SumValueType>::addInternal(const ValueType& f_val, vfc::intern::CPreCalculationUpdateStrategy&&)
{
    m_buffer.push(f_val);
    m_averageComputed = false;
}

template <typename ValueType, vfc::int32_t WindowSize, typename SummationStrategy, typename ResultValueType, typename SumValueType>
inline
void vfc::TMovingAverage<ValueType, WindowSize, SummationStrategy, ResultValueType, SumValueType>::addInternal(const ValueType& f_val, vfc::intern::CPostCalculationUpdateStrategy&&)
{
    m_currentSum = SummationStrategy::calc(m_buffer, m_currentSum, f_val);
    m_buffer.push(f_val);
    m_average = vfc::intern::convert<SumValueType, ResultValueType>(m_currentSum);
    m_averageComputed = true;
}

template <typename ValueType, vfc::int32_t WindowSize, typename SummationStrategy, typename ResultValueType, typename SumValueType>
inline
const ValueType vfc::TMovingAverage<ValueType, WindowSize, SummationStrategy, ResultValueType, SumValueType>::get()
{
    return vfc::intern::convert<ResultValueType, ValueType>(getAsResultType());
}

template <typename ValueType, vfc::int32_t WindowSize, typename SummationStrategy, typename ResultValueType, typename SumValueType>
inline
ResultValueType vfc::TMovingAverage<ValueType, WindowSize, SummationStrategy, ResultValueType, SumValueType>::getAsResultType()
{
    if (!m_averageComputed)
    {
        m_currentSum = SummationStrategy::calc(m_buffer, m_currentSum, ValueType{});
        m_average = SummationStrategy::template getResult<ResultValueType, SumValueType>(m_currentSum, m_buffer.size());
        m_averageComputed = true;
    }
    return m_average;
}

} // namespace vfc



#endif // RB_VFC_AVERAGE_INL_INCLUDED
