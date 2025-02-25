/// @copyright Copyright (C) 2006-2021 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
///
/// @file
/// @brief Quaternion implementation

#ifndef VFC_QUAT_HPP_INCLUDED
#define VFC_QUAT_HPP_INCLUDED

#include "vfc/core/vfc_types.hpp"

namespace vfc
{    // namespace vfc opened

    //=========================================================================
    /// @class TQuaternion
    /// @brief Quaternion class, representing a quaternion as a four-component vector.
    /// @par Description:
    /// In the 19th century, Sir William Hamilton developed the quaternion as
    /// an extension to complex numbers.\n
    /// Instead of having one real component and only one imaginary component,
    /// quaternions have one real component and three imaginary components:
    /// q = iqx+jqy+kqz+qw, with i2=j2=k2=-1.\n
    /// The main practical application of a quaternion is to represent
    /// 3D rotations.\n
    /// The traditional method for representing 3D rotations has always been
    /// with Euler angles - rotations about the three coordinate axes. This
    /// method suffers from a dependence between the angles which means that
    /// rotation with Euler angles is prone to effects such as Gimbal Lock.\n
    /// Quaternions offer a much better method of representing rotations than
    /// the traditional Euler angles because the extra, fourth parameter
    /// removes this dependence.
    /// @author zvh2hi
    /// @ingroup vfc_group_geo_linalg
    /// @tparam ValueType The type of the data that a Quaternion holds
    //=========================================================================
    template <class ValueType>
    class TQuaternion
    {
    public:
        using iterator = ValueType*;
        using const_iterator = ValueType const*;
        using value_type = ValueType;

    public:
        /// default c'tor, sets quaternion to identity.
        /// @dspec{557}         The SW component "vfc" shall construct a quaternion representing
        /// @dsphinx{TQuaternion - default constructor, FUNC_SW_VFC_QUAT_DEFAULT_CONSTRUCTOR, closed, REQ_SW_VFC_QUATERNION}
        ///                     the identity rotation.
        TQuaternion    (void)    { set(static_cast<ValueType>(0),static_cast<ValueType>(0),static_cast<ValueType>(0),static_cast<ValueType>(1)); }

        /// assigns specified value to all four quaternion components.
        /// @dspec{1673}        The SW component "vfc" shall construct a quaternion where each
        /// @dsphinx{TQuaternion - parametrized constructor, FUNC_SW_VFC_QUAT_ONE_ARG_PARAMETRIZED_CONSTRUCTOR, closed, REQ_SW_VFC_QUATERNION}
        ///                     entry is set to one given value.
        /// @param f_qxyzw      value for all components qx, qy, qz and qw
        explicit
        TQuaternion    (const ValueType& f_qxyzw)    {    set(f_qxyzw);}

        /// assigns specified values to quaternion components.
        /// @dspec{1674}    The SW component "vfc" shall construct a quaternion where the
        ///                 four entries are set to four given values.
        /// @dsphinx{TQuaternion - parametrized constructor, FUNC_SW_VFC_QUAT_FOUR_ARGS_PARAMETRIZED_CONSTRUCTOR, closed, REQ_SW_VFC_QUATERNION}
        /// @param f_qx     value for component qx
        /// @param f_qy     value for component qy
        /// @param f_qz     value for component qz
        /// @param f_qw     value for component qw
        TQuaternion    (const ValueType& f_qx, const ValueType& f_qy, const ValueType& f_qz, const ValueType& f_qw)    {    set(f_qx,f_qy,f_qz,f_qw);}

        /// @dspecref{558}
        /// @dsphinx{TQuaternion - copy constructor, FUNC_SW_VFC_QUAT_COPY_CONSTRUCTOR, closed, REQ_SW_VFC_QUATERNION}
        /// @brief Request default copy constructor for non type-changing copies.
        TQuaternion (const TQuaternion&) = default;

        /// template copy c'tor for converting quaternions with compatible value type.
        /// @dspec{558}         The SW component "vfc" shall construct a quaternion as a copy of
        ///                     a given quaternion.
        /// @dsphinx{TQuaternion - template copy constructor, FUNC_SW_VFC_QUAT_TEMPLATE_COPY_CONSTRUCTOR, closed, REQ_SW_VFC_QUATERNION}
        /// @tparam SourceType  to converted value type
        /// @param f_rhs        to converted quaternion
        template <class SourceType> explicit
        TQuaternion    (const TQuaternion<SourceType>& f_rhs);

        /// @brief Request default destructor.
        ~TQuaternion() = default;

        /// multiply-assign operator for scalar values (q = q*s).
        /// @dspec{947}     The SW component "vfc" shall multiply all entries of a given
        ///                 quaternion with a given scalar value and store the resulting
        ///                 values in the given quaternion.
        /// @dsphinx{TQuaternion - multiplication assignment operator, FUNC_SW_VFC_QUAT_MULTIPLICATION_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_QUATERNION}
        /// @param f_rhs    scalar value
        /// @return         reference to the quaternion
        TQuaternion<ValueType>&  operator*= (const ValueType& f_rhs);

        /// divide-assign operator for scalar values (q=q/s).
        /// @dspec{948}     The SW component "vfc" shall divide all entries of a given
        ///                 quaternion with a given scalar value and store the resulting
        ///                 values in the given quaternion.
        /// @dsphinx{TQuaternion - division assignment operator, FUNC_SW_VFC_QUAT_DIVISION_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_QUATERNION, REQ_SW_VFC_SECURITY_TESTS}
        /// @param f_rhs    scalar value
        /// @return         reference to the quaternion
        TQuaternion<ValueType>&  operator/= (const ValueType& f_rhs);

        /// add-assign operator for quaternions.
        /// @dspec{949}     The SW component "vfc" shall add the first given quaternion and
        ///                 the second given quaternion componentwise and store the results
        ///                 in the first given quaternion.
        /// @dsphinx{TQuaternion - addition assignment operator, FUNC_SW_VFC_QUAT_ADDITION_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_QUATERNION}
        /// @param f_rhs    to added quaternions
        /// @return         reference to the quaternion
        TQuaternion<ValueType>&  operator+= (const TQuaternion<ValueType>& f_rhs);

        /// subtract-assign operator for quaternions.
        /// @dspec{950}     The SW component "vfc" shall subtract the second given quaternion
        ///                 componentwise  from the first given quaternion and store the result
        ///                 in the first given quaternion.
        /// @dsphinx{TQuaternion - subtraction assignment operator, FUNC_SW_VFC_QUAT_SUBTRACTION_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_QUATERNION}
        /// @param f_rhs    to subtracted quaternions
        /// @return         reference to the quaternion
        TQuaternion<ValueType>&  operator-= (const TQuaternion<ValueType>& f_rhs);

        /// sets all quaternion components to specified values.
        /// @dspec{951}     The SW component "vfc" shall set given values as entries in
        ///                 the given quaternion.
        /// @dsphinx{TQuaternion - set(), FUNC_SW_VFC_QUAT_SET_FOUR_ARGS, closed, REQ_SW_VFC_QUATERNION}
        /// @param f_qx     value for component qx
        /// @param f_qy     value for component qy
        /// @param f_qz     value for component qz
        /// @param f_qw     value for component qw
        void    set    (    const ValueType& f_qx, const ValueType& f_qy, const ValueType& f_qz, const ValueType& f_qw);
        
        /// sets all quaternion components to specified value.
        /// @dspecref{951}
        /// @dsphinx{TQuaternion - set(), FUNC_SW_VFC_QUAT_SET_ONE_ARG, closed, REQ_SW_VFC_QUATERNION}
        /// @param f_qxyzw  value for all components qx, qy, qz and qw
        void    set    (const ValueType& f_qxyzw);

        /// returns quaternion component with specified index (0=iqx, 1=jqy, 2=kqz, 3=qw), asserts if index is out of range.
        /// @dspec{952}     The SW component "vfc" shall return a reference to the value at the
        ///                 given index in the given quaternion.
        /// @dsphinx{TQuaternion - subscript operator, FUNC_SW_VFC_QUAT_SUBSCRIPT_OPERATOR, closed, REQ_SW_VFC_QUATERNION}
        /// @param f_idx    index
        /// @return const   reference of the quaternion component value with the given index
        const    ValueType&      operator[](int32_t f_idx)    const;
        /// returns quaternion component with specified index (0=iqx, 1=jqy, 2=kqz, 3=qw), asserts if index is out of range.
        /// @dspecref{952}
        /// @param f_idx    index
        /// @return         reference of the quaternion component value with the given index
        ValueType&             operator[](int32_t f_idx);

        /// @dspec{1675}    The SW component "vfc" shall return a reference to the specified
        ///                 entry in the given quaternion.
        /// @dsphinx{TQuaternion - x(), FUNC_SW_VFC_QUAT_X, closed, REQ_SW_VFC_QUATERNION}
        /// @return         imaginary quaternion component x.
        const    ValueType&    x(void)    const    {    return m_data[0];}
        /// @dspecref{1675}
        /// @return         imaginary quaternion component x.
        ValueType&             x(void)            {    return m_data[0];} // PRQA S 4024 # Technical debt L2 id=01be29755c9495bb4448-5f5a43a8b99dedba
        /// @dspecref{1675}
        /// @dsphinx{TQuaternion - y(), FUNC_SW_VFC_QUAT_Y, closed, REQ_SW_VFC_QUATERNION}
        /// @return         imaginary quaternion component y.
        const    ValueType&    y(void)    const    {    return m_data[1];}
        /// @dspecref{1675}
        /// @return         imaginary quaternion component y.
        ValueType&             y(void)            {    return m_data[1];} // PRQA S 4024 # Technical debt L2 id=01be093466c677034d96-16b4c9f316648f97
        /// @dspecref{1675}
        /// @dsphinx{TQuaternion - z(), FUNC_SW_VFC_QUAT_Z, closed, REQ_SW_VFC_QUATERNION}
        /// @return         imaginary quaternion component z.
        const    ValueType&    z(void)    const    {    return m_data[2];}
        /// @dspecref{1675}
        /// @return         imaginary quaternion component z .
        ValueType&             z(void)            {    return m_data[2];} // PRQA S 4024 # Technical debt L2 id=01be771590657bb445b2-1f3bf3eec391a30a
        /// @dspecref{1675}
        /// @dsphinx{TQuaternion - w(), FUNC_SW_VFC_QUAT_W, closed, REQ_SW_VFC_QUATERNION}
        /// @return         real quaternion component w.
        const    ValueType&    w(void)    const    {    return m_data[3];}
        /// @dspecref{1675}
        /// @return         real quaternion component w.
        ValueType&             w(void)            {    return m_data[3];} // PRQA S 4024 # Technical debt L2 id=01be832084b60ac14f1b-7d49860aba1343ac

        /// @dspec{953}     The SW component "vfc" shall return an iterator to the first
        ///                 entry of the given quaternion.
        /// @dsphinx{TQuaternion - begin(), FUNC_SW_VFC_QUAT_BEGIN, closed, REQ_SW_VFC_QUATERNION}
        /// @return         a const iterator to first element in quaternion sequence.
        const_iterator  begin   (void) const    {   return m_data;}
        /// @dspecref{953}
        /// @return         an iterator to first element in quaternion sequence.
        iterator        begin   (void)          {   return m_data;}

        /// @dspec{1676}    The SW component "vfc" shall return an iterator to the entry after
        ///                 the last entry of the given quaternion.
        /// @dsphinx{TQuaternion - end(), FUNC_SW_VFC_QUAT_END, closed, REQ_SW_VFC_QUATERNION}
        /// @return         a const iterator that points just beyond the end of the quaternion sequence.
        const_iterator  end     (void) const    {   return begin()+4;} // PRQA S 3705 # Technical debt L2 id=00c11dd42f25e2f240d8-359e26c0eab061e3
        /// @dspecref{1676}
        /// @return         a iterator that points just beyond the end of the quaternion sequence.
        iterator        end     (void)          {   return begin()+4;} // PRQA S 3705 # Technical debt L2 id=00c16e9056855d5d44bf-07a223b4d54a13df

    private:
        TQuaternion<ValueType>&    divide_assign(const ValueType& f_rhs, true_t);
        TQuaternion<ValueType>&    divide_assign(const ValueType& f_rhs, false_t);

    private:
        ValueType    m_data[4];

    };


    /// Returns the product of a quaternion and a scalar.
    /// @dspec{1931}        The SW component "vfc" shall multiply all entries of a given
    ///                     quaternion with a given scalar value and return the resulting quaternion.
    /// @dsphinx{TQuaternion - multiplication operator, FUNC_SW_VFC_QUAT_MULTIPLICATION_OPERATOR_SCALAR_QUAT, closed, REQ_SW_VFC_QUATERNION}
    template< typename ValueType >
    auto operator*( const ValueType& f_scalar, TQuaternion<ValueType> f_quat ) -> TQuaternion<ValueType> // PRQA S 2008 # Technical debt L2 id=00c1ddea493e758b4f2d-8cdcec09741b8441
    {
        return f_quat *= f_scalar;
    }

    /// Returns the product of a quaternion and a scalar.
    /// @dspecref{1931}
    /// @dsphinx{TQuaternion - multiplication operator, FUNC_SW_VFC_QUAT_MULTIPLICATION_OPERATOR_QUAT_SCALAR, closed, REQ_SW_VFC_QUATERNION}
    template< typename ValueType >
    auto operator*( TQuaternion<ValueType> f_quat, const ValueType& f_scalar ) -> TQuaternion<ValueType> // PRQA S 2008 # Technical debt L2 id=00c1a46333a4fa2b48e6-5d49eebce20775ac
    {
        return f_quat *= f_scalar;
    }

    /// Returns the quotient of a quaternion and a scalar.
    /// @dspec{1932}        The SW component "vfc" shall divide all entries of a given quaternion
    ///                     by a given scalar value and return the resulting quaternion.
    /// @dsphinx{TQuaternion - division operator, FUNC_SW_VFC_QUAT_DIVISION_OPERATOR, closed, REQ_SW_VFC_QUATERNION}
    template< typename ValueType >
    auto operator/( TQuaternion<ValueType> f_quat, const ValueType& f_scalar ) -> TQuaternion<ValueType> // PRQA S 2008 # Technical debt L2 id=00c12e6a86fc631e49bb-6f4eb0bd18845c8b
    {
        return f_quat /= f_scalar;
    }

    //-------------------------------------------------------------------------
    /// a template helper function used to construct TQuaternion objects,
    /// the value type is based on the data type of the passed parameters.
    /// @dspec{1854}        The SW component "vfc" shall create and return a quaternion
    ///                     with the given values as entries.
    /// @dsphinx{TQuaternion - make_quat(), FUNC_SW_VFC_QUAT_MAKE_QUAT, closed, REQ_SW_VFC_QUATERNION}
    /// @sa     TQuaternion
    /// @tparam ValueType        The type of the data that a Quaternion holds
    /// @param f_qx         value for component qx
    /// @param f_qy         value for component qy
    /// @param f_qz         value for component qz
    /// @param f_qw         value for component qw
    //-------------------------------------------------------------------------
    template <class ValueType>
    inline
    TQuaternion<ValueType>    make_quat (    const ValueType& f_qx, const ValueType& f_qy, const ValueType& f_qz, const ValueType& f_qw)
    {
        return TQuaternion<ValueType>(f_qx,f_qy,f_qz,f_qw);
    }

    using CQuaternionf = TQuaternion<float32_t>;
#ifdef VFC_ENABLE_FLOAT64_TYPE
    using CQuaterniond = TQuaternion<float64_t>;
#endif //VFC_ENABLE_FLOAT64_TYPE

}    // namespace vfc closed

#include "vfc/geo/vfc_quat.inl"

#endif // VFC_QUAT_HPP_INCLUDED
