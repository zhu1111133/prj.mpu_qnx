/// @copyright Copyright (C) 2022 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
///
/// @brief utilities for moving average calculations

#ifndef RB_VFC_AVERAGE_HPP_INCLUDED
#define RB_VFC_AVERAGE_HPP_INCLUDED


#include "vfc/container/vfc_carray.hpp"
#include "vfc/container/vfc_fixedcircularbuffer.hpp"
#include "vfc/core/vfc_algorithm.hpp"
#include "vfc/core/vfc_siunits.hpp"
#include "vfc/core/vfc_type_traits.hpp" // for TIsValidFloating, etc
#include "vfc/core/vfc_types.hpp"

#include <iterator>                 // used for iterator_traits
#include <type_traits>              // used for underlaying_type

namespace vfc
{

namespace intern
{
    template<typename ValueType >
    struct ScalarTypeOfHelper
    {
        using type = ValueType;
    };

    template<class ValueType,
        class UnitInfoType,
        class RBInfoType,
        class UserType,
        template<class, class, class> class ConvertPolicyType>
    struct ScalarTypeOfHelper<vfc::TSIUnits<ValueType, UnitInfoType, RBInfoType, UserType, ConvertPolicyType>>
    {
        using type = ValueType;
    };

    template<typename ValueType>
    using ScalarValueTypeOf = typename ScalarTypeOfHelper<ValueType>::type;

    template<typename From, typename To>
    struct TIntToFloat
        : vfc::bool_constant_t<vfc::TIsIntegral<From>::value && vfc::TIsValidFloating<To>::value>
    {};

    template<typename From, typename To>
    vfc::enable_if_t<TIntToFloat<From, To>::value, To> convert(From f_val)
    {
        return static_cast<To>(f_val);
    }

    template<typename From, typename To>
    struct TFloatToInt
        : vfc::bool_constant_t<vfc::TIsValidFloating<From>::value && vfc::TIsIntegral<To>::value>
    {};

    template<typename From, typename To>
    vfc::enable_if_t<TFloatToInt<From, To>::value, To> convert(From f_val)
    {
        return static_cast<To>(vfc::lround(static_cast<vfc::float32_t>(f_val)));
    }

    template<typename From, typename To>
    struct ConverterHelper
    {
        static To convert(From f_val)
        {
            return static_cast<To>(f_val);
        }
    };

    template<typename To>
    struct ConverterHelper<To, To>
    {
        static To convert(To f_val)
        {
            return f_val;
        }
    };

    template<typename From, typename To>
    struct TIsSimilarType
        : vfc::bool_constant_t< (vfc::TIsValidFloating<From>::value && vfc::TIsValidFloating<To>::value)
                                ||
                                (vfc::TIsIntegral<From>::value && vfc::TIsIntegral<To>::value)
                            >::type
    {};

    template<typename From, typename To>
    vfc::enable_if_t<TIsSimilarType<From, To>::value, To> convert(From f_val)
    {
        return ConverterHelper<From, To>::convert(f_val);
    }


    // qacpp-2008-R3: Size of argument unknown in template context.
    // qacpp-2009-R2: Size of argument unknown in template context.
    template <typename Iterator, typename ValueType = typename std::iterator_traits<Iterator>::value_type>
    ValueType calculateKahanSum(Iterator f_first, Iterator f_second) // PRQA S 2008 # R3 // PRQA S 2009 # R2
    {
        ValueType sum{};
        ValueType remainder{}; // compensation for lost bits

        for (;f_first != f_second; ++f_first)
        {
            const ValueType elem =  (*f_first);
            const ValueType y = elem - remainder;
            const ValueType t = sum + y;
            const ValueType z = t - sum;
            remainder = z - y;
            sum = t;
        }
        return ValueType{sum};
    }

    // qacpp-2008-R3: Size of argument unknown in template context.
    // qacpp-2009-R2: Size of argument unknown in template context.
    template <typename Iterator, typename ValueType = typename std::iterator_traits<Iterator>::value_type>
    ValueType calculateKahanBabushkaNeumaierSum(Iterator f_first, Iterator f_second) // PRQA S 2008 # R3 // PRQA S 2009 # R2
    {
        ValueType sum{};
        ValueType remainder{}; // compensation for lost bits

        for (;f_first != f_second; ++f_first)
        {
            const ValueType elem = (*f_first);
            const ValueType t = sum + elem;
            if (vfc::abs(sum) >= vfc::abs(elem))
            {
                remainder += (sum - t) + elem;
            }
            else
            {
                remainder += (elem - t) + sum;
            }
            sum = t;
        }
        return sum + remainder;
    }

template <typename ResultType, typename ValueType>
struct ResultGetterHelper
{
    static ResultType getResult(const ValueType& f_currSum, vfc::int32_t f_size)
    {
        VFC_ASSERT(f_size > 0);
        // qacpp-3000-R1: Signed value is guaranteed to be not negative.
        return intern::convert<ValueType, ResultType>(f_currSum / intern::convert<vfc::int32_t, ScalarValueTypeOf<ValueType>>(f_size)); // PRQA S 3000 # R1
    }
};

template <typename ResultType>
struct ResultGetterHelper<ResultType, ResultType>
{
    static ResultType getResult(const ResultType& f_currSum, vfc::int32_t f_size)
    {
        VFC_ASSERT(f_size > 0);
        // qacpp-3000-R1: Signed value is guaranteed to be not negative.
        return (f_currSum / intern::convert<vfc::int32_t, ScalarValueTypeOf<ResultType>>(f_size)); // PRQA S 3000 # R1
    }
};
    // structs for overload resolution
    struct CPreCalculationUpdateStrategy
    {
        template<typename ResultType, typename ValueType>
        static ResultType getResult(const ValueType& f_currSum, vfc::int32_t f_size)
        {
            return ResultGetterHelper<ResultType, ValueType>::getResult(f_currSum, f_size);
        }
    };

    struct CPostCalculationUpdateStrategy
    {
        template<typename ResultType, typename ValueType>
        static ResultType getResult(const ValueType& f_currSum, vfc::int32_t)
        {
            return intern::convert<ValueType, ResultType>(f_currSum);
        }
    };

    template<typename ValueType>
    using EnhancedValueType = typename vfc::TIf<
                                                    vfc::TContainsType<ValueType, vfc::int8_t, vfc::int16_t>::value,
                                                    vfc::int32_t,
                                                    typename vfc::TIf<
                                                            vfc::TContainsType<ValueType, vfc::uint8_t, vfc::uint16_t>::value,
                                                            vfc::uint32_t,
                                                            ValueType
                                                            >::type
                                                    >::type;
} // namespace intern

    //=============================================================================
    //  TMovingAverage
    //-----------------------------------------------------------------------------
    /// TMovingAverage provides an object which can be used to calculate averages.
    /// Several elements can be added to the object from which the average will be
    /// calculated. If more elements are added than the object can hold the oldest
    /// object will be discarded, this enabling a moving average functionality.
    /// The user can choose the summation strategy for increased precision as well
    /// as the data type for the internal calculations.
    /// The TMovingAverage has a fixed static memory footprint.
    /// @tparam ValueType           DataType for the data values
    /// @tparam WindowSize          Number of elements used for average calculations
    /// @tparam SummationStrategy   defines the summation used for the calculations
    /// @tparam ResultValueType     defines the data type for the average
    /// @tparam SumValueType        defines the data type for the internal sum
    //=============================================================================
    template <typename ValueType,
        vfc::int32_t WindowSize,
        typename SummationStrategy,
        typename ResultValueType = ValueType,
        typename SumValueType = intern::EnhancedValueType<ResultValueType>>
    class TMovingAverage
    {
        static_assert(vfc::TIsArithmetic<ValueType>::value, "ValueType has to be an arithmetic type.");
        static_assert(WindowSize > 0, "Average calculation shall be done with at least one element.");

        static_assert(sizeof(ResultValueType) >= sizeof(ValueType) || vfc::TIsValidFloating<ResultValueType>::value,
            "ResultValueType has to be a larger or equal type than ValueType, vfc::float32_t or vfc::float64_t.");
        static_assert(sizeof(SumValueType) >= sizeof(ValueType) || vfc::TIsValidFloating<SumValueType>::value,
            "SumValueType has to be a larger or equal type than ValueType, vfc::float32_t or vfc::float64_t.");

    public:

        using BufferSize = vfc::TIntegralConstant<vfc::int32_t, WindowSize>;

        /// type alias declarations

        /// A type that represents the MovingAverage Type
        using self_type = TMovingAverage;

        /// A type that represents the data type passed to this class
        using value_type = ValueType;

        /// A type that represents the summation strategy used for this class
        using strategy = SummationStrategy;


        //---------------------------------------------------------------------
        /// Default constructor, takes no arguments
        /// @dspec{3118}    The SW component "vfc" shall be able to initialize
        ///                 a new empty moving average instance
        /// @dsphinx{TMovingAverage - default constructor, FUNC_SW_VFC_AVERAGE_DEFAULT_CONSTRUCTOR, closed, REQ_SW_VFC_AVERAGE}
        //---------------------------------------------------------------------
        TMovingAverage() = default;

        //---------------------------------------------------------------------
        /// Constructor taking a two iterators for creating a pre initialized
        /// TMovingAverage instance
        /// @dspec{3119}    The SW component "vfc" shall be able to initialize
        ///                 a new moving average instance from two given
        ///                 iterators defining a range of values.
        /// @dsphinx{TMovingAverage - iterator constructor, FUNC_SW_VFC_AVERAGE_ITERATOR_CONSTRUCTOR, closed, REQ_SW_VFC_AVERAGE}
        /// @param f_first  iterator for begin of range
        /// @param f_second iterator for end of range
        //---------------------------------------------------------------------
        template<typename Iterator>
        TMovingAverage(Iterator f_first, Iterator f_second);

        //---------------------------------------------------------------------
        /// Returns the average value of the previously added values
        /// @dspec{3120}    The SW component "vfc" shall return the calculated
        ///                 average of a given TMovingAverage instance
        /// @dsphinx{TMovingAverage - get(), FUNC_SW_VFC_AVERAGE_GET, closed, REQ_SW_VFC_AVERAGE}
        //---------------------------------------------------------------------
        const ValueType get();

        //---------------------------------------------------------------------
        /// Returns the average value of the previously added values as the
        /// ResultValueType
        /// @dspecref{3120}
        //---------------------------------------------------------------------
        ResultValueType getAsResultType();

        //---------------------------------------------------------------------
        /// Returns the buffer containing all previously added values
        /// @dspec{3121}    The SW component "vfc" shall return the buffer
        ///                 of all n last added values, with n = WindowSize
        /// @dsphinx{TMovingAverage - getValueBuffer(), FUNC_SW_VFC_AVERAGE_GET_VALUE_BUFFER, closed, REQ_SW_VFC_AVERAGE}
        //---------------------------------------------------------------------
        const vfc::TFixedCircularBuffer<ValueType, WindowSize>& getValueBuffer() const { return m_buffer; }

        //---------------------------------------------------------------------
        /// Adds a element to the TMovingAverage instance.
        /// If the internal buffer is already full the oldest value is
        /// discarded
        /// @dspec{3122}    The SW component "vfc" shall add a given value to
        ///                 the TMovingAverage instance and update the average
        ///                 value
        /// @dsphinx{TMovingAverage - add(), FUNC_SW_VFC_AVERAGE_ADD, closed, REQ_SW_VFC_AVERAGE}
        //---------------------------------------------------------------------
        void add(const ValueType& f_val);

        //---------------------------------------------------------------------
        /// Resets the TMovingAverage instance to the state of a newly default
        /// created instance.
        /// @dspec{3123}    The SW component "vfc" shall reset a given
        ///                 TMovingAverage by removing all added values
        ///                 and setting the average and sum variables to 0
        /// @dsphinx{TMovingAverage - reset, FUNC_SW_VFC_AVERAGE_RESET, closed, REQ_SW_VFC_AVERAGE}
        //---------------------------------------------------------------------
        void reset();

    private:

        /// member which holds the currently calculated average
        ResultValueType m_average{0};
        bool m_averageComputed{true};

        /// member which holds the currently calculated sum for average calculation
        SumValueType m_currentSum{0};

        /// for adding the value before any calculations
        void addInternal(const ValueType& f_val, vfc::intern::CPreCalculationUpdateStrategy&&);

        /// for adding the value after any calculations
        void addInternal(const ValueType& f_val, vfc::intern::CPostCalculationUpdateStrategy&&);

        /// for filling the values before the main calculation
        template<typename Iterator>
        void fill(Iterator f_first, Iterator f_second, vfc::intern::CPreCalculationUpdateStrategy&&);

        /// for adding the values in the iterative strategy case
        template<typename Iterator>
        void fill(Iterator f_first, Iterator f_second, vfc::intern::CPostCalculationUpdateStrategy&&);

        /// internal buffer which holds all elements used for the calculations
        vfc::TFixedCircularBuffer<ValueType, WindowSize> m_buffer;
    };

    ///========================================================================
    /// A simple strategy for creating the sum of a sequence of numbers.
    /// Quite fast, but might be inaccurate for finite-precision
    /// floating-point numbers. Double-precision usage might provide a better
    /// accuracy.
    ///========================================================================
    struct CSimpleStrategy : vfc::intern::CPreCalculationUpdateStrategy
    {
        /// @brief calculates the sum of a sequence of numbers
        /// @tparam BufferType Type of buffer which holds the data
        /// @tparam SumType type of the variable which will hold the sum
        /// @tparam ValueType unused in this strategy
        /// @param f_buffer buffer which contains the data
        /// @return caculated average
        template <typename BufferType, typename SumType, typename ValueType>
        static auto calc(const BufferType& f_buffer, const SumType&, const ValueType&) -> SumType
        {
            SumType sum{};

            for (auto&& elem : f_buffer)
            {
                sum += intern::convert<typename BufferType::value_type, SumType>(elem);
            }
            return sum;
        }
    };

    ///========================================================================
    /// A incremental strategy which combines the summation and division as
    /// an incremental step for the calculation of the rolling average
    /// The difference of the oldest values and the newest values divided by
    /// the total number of elements are added in each iteration.
    /// Quite fast, but does not guarantee a sufficient precision for finite-
    /// precision floating-point numbers.
    ///========================================================================
    struct CIncrementalStrategy : vfc::intern::CPostCalculationUpdateStrategy
    {
        /// @brief calculates the sum of a sequence of numbers incrementally
        /// @tparam BufferType Type of buffer which holds the data
        /// @tparam SumType type of the variable which will hold the sum
        /// @tparam ValueType unused in this strategy
        /// @param f_buffer buffer which contains the data
        /// @param f_currMean in/out parameter for the sum
        /// @param f_val value to be added incrementally
        /// @return caculated average
        template <typename BufferType, typename SumType, typename ValueType>
        static auto calc(const BufferType& f_buffer, const SumType& f_currMean, const ValueType& f_val) -> SumType
        {
            using BufferSizeType = typename BufferType::size_type;
            const BufferSizeType bufferSize = f_buffer.size();
            const auto convertedBufferSize = intern::convert<BufferSizeType, vfc::intern::ScalarValueTypeOf<SumType>>(bufferSize);
            const SumType convertedVal = intern::convert<ValueType, SumType>(f_val);
            if(f_buffer.empty()) // not elements before so the input value is the result
            {
                return convertedVal;
            }
            else if (f_buffer.notFull()) // not full, no need to subtract elements
            {
                const auto newSize = (convertedBufferSize + decltype(convertedBufferSize){1});
                // old value was calculated with a different size so we need to adapt it
                const auto updatedCurrentMean = (f_currMean * convertedBufferSize) / newSize ;
                return updatedCurrentMean + (convertedVal / newSize);
            }
            else
            {
                const SumType oldestValue = intern::convert<typename BufferType::value_type, SumType>(f_buffer.front());
                SumType diff = convertedVal - oldestValue;
                if (diff > vfc::max(convertedVal, oldestValue)) // in case of underflow
                {
                    diff = vfc::typedZero<SumType>();
                }
                return f_currMean + (diff / convertedBufferSize);
            }
        }
    };

    ///========================================================================
    /// Classic Kahan summation strategy which uses compensation to minimize
    /// the numerical error for adding a sequence of finite-precision floating-
    /// point numbers.
    /// In each iteration the summation error is evaluated and applied to the
    /// next iteration before any additions are done.
    /// Improves the accuracy, but needs more operations per iteration
    ///========================================================================
    struct CKahanStrategy : vfc::intern::CPreCalculationUpdateStrategy
    {
        /// @brief calculates the sum of a sequence of numbers using the Kahan algorithm
        /// @tparam BufferType Type of buffer which holds the data
        /// @tparam SumType type of the variable which will hold the sum
        /// @tparam ValueType unused in this strategy
        /// @param f_buffer buffer which contains the data
        /// @return caculated average
        template <typename BufferType, typename SumType, typename ValueType>
        static auto calc(const BufferType& f_buffer, const SumType&, const ValueType&) -> SumType
        {
            static_assert(vfc::TIsValidFloating<SumType>::value && vfc::TIsValidFloating<typename BufferType::value_type>::value,
                "Kahan summation must not be used with integer values"); // check if not int

            return vfc::intern::calculateKahanSum<decltype(f_buffer.begin()), SumType>(f_buffer.begin(), f_buffer.end());
        }
    };


    ///========================================================================
    /// Improved Kahan summation strategy by A. Neumaier which uses
    /// compensation to minimize the numerical error for adding a sequence
    /// of finite-precision floating-point numbers.
    /// Per element more operations are done to save the error in a separate
    /// variable which is applied to the result at the very end.
    /// The error is calculated more carefully to compensate for large
    /// differences for the input values.
    /// Also needs more operations and a comparison per iteration.
    ///========================================================================
    struct CKahanBabushkaNeumaierStrategy : vfc::intern::CPreCalculationUpdateStrategy
    {
        /// @brief calculates the sum of a sequence of numbers using a improved Kahan algorithm
        /// @tparam BufferType Type of buffer which holds the data
        /// @tparam SumType type of the variable which will hold the sum
        /// @tparam ValueType unused in this strategy
        /// @param f_buffer buffer which contains the data
        /// @return caculated average
        template <typename BufferType, typename SumType, typename ValueType>
        static auto calc(const BufferType& f_buffer, const SumType&, const ValueType&) -> SumType
        {
            static_assert(vfc::TIsValidFloating<SumType>::value && vfc::TIsValidFloating<typename BufferType::value_type>::value,
                "Kahan summation must not be used with integer values"); // check if not int

            return vfc::intern::calculateKahanBabushkaNeumaierSum<decltype(f_buffer.begin()), SumType>(f_buffer.begin(), f_buffer.end());
        }
    };

} // namespace vfc

#include "vfc/core/vfc_average.inl"

#endif // RB_VFC_AVERAGE_HPP_INCLUDED
