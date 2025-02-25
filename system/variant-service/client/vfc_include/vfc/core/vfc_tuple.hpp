//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
//  Copyright (c) 2007 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
//=============================================================================
//  D E S C R I P T I O N
//-----------------------------------------------------------------------------
//       Projectname: vfc/core
//          Synopsis:
//  Target system(s):
//       Compiler(s): VS7.1
//=============================================================================
//  N O T E S
//-----------------------------------------------------------------------------
//  Notes:
//=============================================================================
//  I N I T I A L   A U T H O R   I D E N T I T Y
//-----------------------------------------------------------------------------
//        Name: zvh2hi
//  Department: CR/AEM
//=============================================================================
//  R E V I S I O N   I N F O R M A T I O N
//-----------------------------------------------------------------------------
/// @file
/// @par Revision History:
///     $Source: vfc_tuple.hpp $
///     $Revision: 1.4 $
///     $Author: Jaeger Thomas (CC-DA/ENV1) (JAT2HI) $
///     $Date: 2016/04/12 16:37:58MESZ $
///     $Locker:  $
///     $Name:  $
///     $State: in_work $
///
/// @par Review Information:
/// - Reviewed version:
/// - Type (use 'X' to mark):
///     - [ ] Formal Review
///     - [ ] Walkthrough
///     - [ ] Inspection
/// - State including date (DD.MM.YYYY)
///     - [--.--.----] Preparation
///     - [--.--.----] Review audit
///     - [--.--.----] Integration of findings
///     - [--.--.----] Test
///     - [--.--.----] Verification of integration of findings
///     - [--.--.----] Review release
/// - Responsible:
/// - Review-Document:
//=============================================================================

#ifndef VFC_TUPLE_HPP_INCLUDED
#define VFC_TUPLE_HPP_INCLUDED


namespace vfc
{   // namespace vfc opened

    //=========================================================================
    /// @class TPair
    /// @brief
    /// A class that provides for the ability to treat two objects of arbitrary
    /// types as a single object.
    /// The template class stores a pair of objects of type `FirstType` and `SecondType`,
    /// respectively.
    /// The type `first_type` is the same as the template parameter `FirstType` and
    /// the type `second_type` is the same as the template parameter `SecondType`.
    /// `FirstType` and `SecondType` each need supply only a default constructor,
    /// a single-argument constructor, and a destructor.
    ///
    /// The most common use for a TPair is as return types for functions that
    /// return two values.
    ///
    /// @tparam FirstType   type of first member of pair
    /// @tparam SecondType  type of second member of pair
    ///
    /// @sa
    /// - TTriple
    /// - TQuadruple
    /// @ingroup vfc_group_core_types
    /// @author zvh2hi
    //=========================================================================

    template <class FirstType, class SecondType=FirstType>
    class TPair
    {
    public:
        using tuple_type = TPair<FirstType,SecondType>;

        using first_type = FirstType;
        using second_type = SecondType;

    public:
        /// c'tor, initializes all members with their default c'tor
        /// @dspec{1650}     The SW component "vfc" shall create an empty pair where all
        ///                  entries are initialized with their respective default constructors.
        /// @dsphinx{TPair - default constructor, FUNC_SW_VFC_PAIR_DEFAULT_CONSTRUCTOR, closed, REQ_SW_VFC_TUPLE}
        TPair (void);

        ~TPair() = default;

        /// c'tor, initializes members with specified values
        /// @dspec{821}     The SW component "vfc" shall create a pair from two given values and
        ///                 return the newly created pair.
        /// @dsphinx{TPair - parametrized constructor, FUNC_SW_VFC_PAIR_PARAMETRIZED_CONSTRUCTOR, closed, REQ_SW_VFC_TUPLE}
        /// @param f_first  instance of first_type
        /// @param f_second instance of second_type
        TPair (const first_type& f_first, const second_type& f_second);
        /// Copy Constructor
        /// @dspec{822}     The SW component "vfc" shall create a pair by copying contents of a
        ///                 given pair.
        /// @dsphinx{TPair - copy constructor, FUNC_SW_VFC_PAIR_COPY_CONSTRUCTOR, closed, REQ_SW_VFC_TUPLE}
        /// @param f_other  TPair that serves as the source of the copy
        TPair (const TPair<FirstType,SecondType>& f_other);
        /// Copy Assignment Operator
        /// @dspec{1333}     The SW component "vfc" shall copy contents of a given pair.
        /// @dsphinx{TPair - copy assignment operator, FUNC_SW_VFC_PAIR_COPY_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_TUPLE}
        /// @param f_other  TPair that serves as the source of the assignment
        TPair& operator=(const TPair& f_other);

        /// returns the first object (read-only)
        /// @dspec{1332}     The SW component "vfc" shall access contents of a given pair and
        ///                  return the value of the requested entry.
        /// @dsphinx{TPair - first(), FUNC_SW_VFC_PAIR_FIRST, closed, REQ_SW_VFC_TUPLE}
        /// @return const reference to the first item of type first_type
        // qacpp-4623: Known problem with const correctness which will be fixed in next major release (problem ticket: https://rb-tracker.bosch.com/tracker08/browse/MOM-723).
        const first_type&   first    (void) const    { return m_first;} // PRQA S 4623
        /// returns the second object (read-only)
        /// @dspecref{1332}
        /// @dsphinx{TPair - second(), FUNC_SW_VFC_PAIR_SECOND, closed, REQ_SW_VFC_TUPLE}
        /// @return const reference to the second item of type second_type
        const second_type&  second   (void) const    { return m_second;} // PRQA S 4623 # Technical debt L4 id=015d93dd23cac4284637-81238553753197d3

        /// returns the first object (read-write)
        /// @dspecref{1332}
        /// @return reference to the first item of type first_type
        first_type&   first    (void)    { return m_first;} // PRQA S 4024 # Technical debt L2 id=00c1bdf710509d0941cd-e666fb38c2581e04 // PRQA S 4211 # Technical debt L4 id=015d0e05a29a90284a68-06eb7a396f573bce
        /// returns the second object (read-write)
        /// @dspecref{1332}
        /// @return reference to the second item of type second_type
        second_type&  second   (void)    { return m_second;} // PRQA S 4024 # Technical debt L2 id=00c18cd991a33d714acf-1183364d7bd3ef58 // PRQA S 4211 # Technical debt L4 id=015de4a89eedf764496d-56b250b626d6ac8c

    private:
        first_type  m_first;    /// first object
        second_type m_second;   /// second object
    };

    // creation functions

    //-------------------------------------------------------------------------
    /// A template helper function used to construct objects of type TPair<T1,T2>,
    /// where the component types are based on the data types passed as parameters.
    /// @dspecref{821}
    /// @dsphinx{TPair - make_pair(), FUNC_SW_VFC_PAIR_MAKE_PAIR, closed, REQ_SW_VFC_TUPLE}
    /// @sa TPair
    /// @tparam FirstType   type of first member of pair
    /// @tparam SecondType  type of second member of pair
    /// @param f_first      instance of FirstType
    /// @param f_second     instance of SecondType
    /// @return TPair instance with the specified entries
    //-------------------------------------------------------------------------
    template <class FirstType, class SecondType>
    TPair<FirstType,SecondType> make_pair   (const FirstType& f_first, const SecondType& f_second);

    //-------------------------------------------------------------------------
    /// A template helper function used to construct objects of type TPair<T1,T2>,
    /// where the component types are based on the data types passed as parameters.
    /// @dspecref{821}
    /// @dsphinx{TPair - make_tuple(), FUNC_SW_VFC_PAIR_MAKE_TUPLE, closed, REQ_SW_VFC_TUPLE}
    /// @sa TPair
    /// @tparam FirstType   type of first member of pair
    /// @tparam SecondType  type of second member of pair
    /// @param f_first      instance of FirstType
    /// @param f_second     instance of SecondType
    /// @return TPair instance with the specified entries
    //-------------------------------------------------------------------------
    template <class FirstType, class SecondType>
    TPair<FirstType,SecondType> make_tuple  (const FirstType& f_first, const SecondType& f_second);

    // template logical operators

    //-------------------------------------------------------------------------
    /// returns true if two TPair objects are identical.
    /// @dspec{1331}     The SW component "vfc" shall return the boolean value "true" if two
    ///                  given pairs are equivalent otherwise it shall return "false".
    /// @dsphinx{TPair - equality operator: equal to, FUNC_SW_VFC_PAIR_EQUAL_OPERATOR, closed, REQ_SW_VFC_TUPLE}
    /// @sa TPair
    /// @tparam FirstType   type of first member of pair
    /// @tparam SecondType  type of second member of pair
    /// @param f_lhs        TPair instance on left hand side of comparison
    /// @param f_rhs        TPair instance on right hand side of comparison
    /// @return true if the given instances are identical, else return false
    //-------------------------------------------------------------------------
    template <class FirstType, class SecondType>
    bool    operator==  (const TPair<FirstType,SecondType>& f_lhs, const TPair<FirstType,SecondType>& f_rhs);

    //-------------------------------------------------------------------------
    /// returns true if two TPair objects are not identical.
    /// @dspec{1330}     The SW component "vfc" shall return the boolean value "true" if two given
    ///                  pairs are NOT equivalent otherwise it shall return "false".
    /// @dsphinx{TPair - equality operator: not equal to, FUNC_SW_VFC_PAIR_NOT_EQUAL_OPERATOR, closed, REQ_SW_VFC_TUPLE}
    /// @sa TPair
    /// @tparam FirstType   type of first member of pair
    /// @tparam SecondType  type of second member of pair
    /// @param f_lhs        TPair instance on left hand side of comparison
    /// @param f_rhs        TPair instance on right hand side of comparison
    /// @return true if the given instances are different, else return false
    //-------------------------------------------------------------------------
    template <class FirstType, class SecondType>
    bool    operator!=  (const TPair<FirstType,SecondType>& f_lhs, const TPair<FirstType,SecondType>& f_rhs);

    //-------------------------------------------------------------------------
    /// returns true for (A < B) if TPair object A is less than TPair object B.
    /// @dspec{1329}     The SW component "vfc" shall compare two given pairs lexicographically
    ///                  and check if the first given pair is smaller than, larger than, smaller or
    ///                  equal, or larger or equan than the other given pair and return the boolean
    ///                  value "true" if the checked relation holds otherwise if shall return the
    ///                  boolean value "false".
    /// @dsphinx{TPair - less than operator, FUNC_SW_VFC_PAIR_LESS_THAN_OPERATOR, closed, REQ_SW_VFC_TUPLE}
    /// @sa TPair
    /// @tparam FirstType   type of first member of pair
    /// @tparam SecondType  type of second member of pair
    /// @param f_lhs        TPair instance on left hand side of comparison
    /// @param f_rhs        TPair instance on right hand side of comparison
    /// @return true if the left-hand-side is lexicographically smaller the
    ///         right-hand-side, else return false
    //-------------------------------------------------------------------------
    template <class FirstType, class SecondType>
    bool    operator<   (const TPair<FirstType,SecondType>& f_lhs, const TPair<FirstType,SecondType>& f_rhs);

    //-------------------------------------------------------------------------
    /// returns true for (A > B) if TPair object A is greater than TPair object B.
    /// @dspecref{1329}
    /// @dsphinx{TPair - greater than operator, FUNC_SW_VFC_PAIR_GREATER_THAN_OPERATOR, closed, REQ_SW_VFC_TUPLE}
    /// @sa TPair
    /// @tparam FirstType   type of first member of pair
    /// @tparam SecondType  type of second member of pair
    /// @param f_lhs        TPair instance on left hand side of comparison
    /// @param f_rhs        TPair instance on right hand side of comparison
    /// @return true if the left-hand-side is lexicographically greater than the
    ///         right-hand-side, else return false
    //-------------------------------------------------------------------------
    template <class FirstType, class SecondType>
    bool    operator>   (const TPair<FirstType,SecondType>& f_lhs, const TPair<FirstType,SecondType>& f_rhs);

    //-------------------------------------------------------------------------
    /// returns true for (A <= B) if TPair object A is less than or equal to TPair object B.
    /// @dspecref{1329}
    /// @dsphinx{TPair - less than or equal to operator, FUNC_SW_VFC_PAIR_LESS_EQUAL_OPERATOR, closed, REQ_SW_VFC_TUPLE}
    /// @sa TPair
    /// @tparam FirstType   type of first member of pair
    /// @tparam SecondType  type of second member of pair
    /// @param f_lhs        TPair instance on left hand side of comparison
    /// @param f_rhs        TPair instance on right hand side of comparison
    /// @return true if the left-hand-side is lexicographically less-or-equal
    ///         to the right-hand-side, else return false
    //-------------------------------------------------------------------------
    template <class FirstType, class SecondType>
    bool    operator<=  (const TPair<FirstType,SecondType>& f_lhs, const TPair<FirstType,SecondType>& f_rhs);

    //-------------------------------------------------------------------------
    /// returns true for (A >= B) if TPair object A is greater than or equal to TPair object B.
    /// @dspecref{1329}
    /// @dsphinx{TPair - greater than or equal to operator, FUNC_SW_VFC_PAIR_GREATER_EQUAL_OPERATOR, closed, REQ_SW_VFC_TUPLE}
    /// @sa TPair
    /// @tparam FirstType   type of first member of pair
    /// @tparam SecondType  type of second member of pair
    /// @param f_lhs        TPair instance on left hand side of comparison
    /// @param f_rhs        TPair instance on right hand side of comparison
    /// @return true if the left-hand-side is lexicographically greater-or-equal
    ///         to the right-hand-side, else return false
    //-------------------------------------------------------------------------
    template <class FirstType, class SecondType>
    bool    operator>=  (const TPair<FirstType,SecondType>& f_lhs, const TPair<FirstType,SecondType>& f_rhs);


    //=========================================================================
    /// @class TTriple
    /// @brief
    /// A class that provides for the ability to treat three objects of
    /// arbitrary types as a single object.
    /// The template class stores a triple of objects of type `FirstType`,
    /// `SecondType` and `ThirdType`, respectively.
    /// The type `first_type` is the same as the template parameter `FirstType` and
    /// the type `second_type` is the same as the template parameter `SecondType`
    /// and so on.
    /// Each specified type needs to supply only a default constructor,
    /// a single-argument constructor, and a destructor.
    ///
    /// The most common use for a TTriple is as return types for functions that
    /// return three values.
    ///
    /// @tparam FirstType   type of first  member of triple
    /// @tparam SecondType  type of second member of triple
    /// @tparam ThirdType   type of third  member of triple
    ///
    /// @sa
    /// - TPair
    /// - TQuadruple
    /// @ingroup vfc_group_core_types
    /// @author zvh2hi
    //=========================================================================

    template <class FirstType, class SecondType=FirstType, class ThirdType=FirstType>
    class TTriple
    {
    public:
        using tuple_type = TTriple<FirstType,SecondType,ThirdType>;

        using first_type = FirstType;
        using second_type = SecondType;
        using third_type = ThirdType;

    public:
        /// c'tor, initializes all members with their default c'tor
        /// @dspec{1646}     The SW component "vfc" shall create an empty triple instance where
        ///                  all entries are initialized with their respective default constructors.
        /// @dsphinx{TTriple - default constructor, FUNC_SW_VFC_TRIPLE_DEFAULT_CONSTRUCTOR, closed, REQ_SW_VFC_TUPLE}
        TTriple (void);

        ~TTriple() = default;

        /// c'tor, initializes members with specified values
        /// @dspec{1389}     The SW component "vfc" shall create a triple instance from three given
        ///                  values and return the created instance.
        /// @dsphinx{TTriple - parametrized constructor, FUNC_SW_VFC_TRIPLE_PARAMETRIZED_CONSTRUCTOR, closed, REQ_SW_VFC_TUPLE}
        /// @param f_first  instance of first_type
        /// @param f_second instance of second_type
        /// @param f_third  instance of third_type
        TTriple (const first_type& f_first, const second_type& f_second, const third_type& f_third);
        /// copy constructor
        /// @dspec{1390}     The SW component "vfc" shall create a triple where each entry is identical
        ///                  to the corresponding entry of a given triple.
        /// @dsphinx{TTriple - copy constructor, FUNC_SW_VFC_TRIPLE_COPY_CONSTRUCTOR, closed, REQ_SW_VFC_TUPLE}
        /// @param f_other  TTriple that serves as the source of the copy
        TTriple (const TTriple<FirstType,SecondType,ThirdType>& f_other);
        /// Copy Assignment Operator
        /// @dsphinx{TTriple - copy assignment operator, FUNC_SW_VFC_TRIPLE_COPY_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_TUPLE}
        /// @dspec{1391}     The SW component "vfc" shall copy the contents of a given triple.
        /// @param f_other  TTriple that serves as the source of the assignment
        TTriple& operator=(const TTriple& f_other);

        /// returns the first object (read-only)
        /// @dspec{1392}     The SW component "vfc" shall access the contents of a given triple and
        ///                  return the value of the requested entry.
        /// @dsphinx{TTriple - first(), FUNC_SW_VFC_TRIPLE_FIRST, closed, REQ_SW_VFC_TUPLE}
        /// @return const reference to the first item of type first_type
        const first_type&   first    (void) const    { return m_first;}
        /// returns the second object (read-only)
        /// @dspecref{1392}
        /// @dsphinx{TTriple - second(), FUNC_SW_VFC_TRIPLE_SECOND, closed, REQ_SW_VFC_TUPLE}
        /// @return const reference to the second item of type second_type
        const second_type&  second   (void) const    { return m_second;}
        /// returns the third object (read-only)
        /// @dspecref{1392}
        /// @dsphinx{TTriple - third(), FUNC_SW_VFC_TRIPLE_THIRD, closed, REQ_SW_VFC_TUPLE}
        /// @return const reference to the third item of type third_type
        const third_type&   third    (void) const    { return m_third;}

        /// returns the first object (read-write)
        /// @dspecref{1392}
        /// @return reference to the first item of type first_type
        first_type&         first    (void)          { return m_first;} // PRQA S 4024 # Technical debt L2 id=00c1b5211e8bfce64b6d-e666fb38c2581e04
        /// returns the second object (read-write)
        /// @dspecref{1392}
        /// @return reference to the second item of type second_type
        second_type&        second   (void)          { return m_second;} // PRQA S 4024 # Technical debt L2 id=00c176c38bf6879345ef-1183364d7bd3ef58
        /// returns the third object (read-write)
        /// @dspecref{1392}
        /// @return reference to the third item of type third_type
        third_type&         third    (void)          { return m_third;} // PRQA S 4024 # Technical debt L2 id=00c1a341f326d9874e90-f79c2d9b610eda3e

    private:
        first_type  m_first;    /// first object
        second_type m_second;   /// second object
        third_type  m_third;    /// third object
    };

    // creation functions

    //-------------------------------------------------------------------------
    /// A template helper function used to construct objects of type TTriple<T1,T2,T3>,
    /// where the component types are based on the data types passed as parameters.
    /// @dspecref{1389}
    /// @dsphinx{TTriple - make_triple(), FUNC_SW_VFC_TRIPLE_MAKE_TRIPLE, closed, REQ_SW_VFC_TUPLE}
    /// @sa TTriple
    /// @tparam FirstType   type of first member of triple
    /// @tparam SecondType  type of second member of triple
    /// @tparam ThirdType   type of third member of triple
    /// @param f_first      instance of FirstType
    /// @param f_second     instance of SecondType
    /// @param f_third      instance of ThirdType
    /// @return TTriple instance with the specified entries
    //-------------------------------------------------------------------------
    template <class FirstType, class SecondType, class ThirdType>
    TTriple<FirstType,SecondType,ThirdType> make_triple (const FirstType& f_first, const SecondType& f_second, const ThirdType& f_third);

    //-------------------------------------------------------------------------
    /// A template helper function used to construct objects of type TTriple<T1,T2,T3>,
    /// where the component types are based on the data types passed as parameters.
    /// @dspecref{1389}
    /// @dsphinx{TTriple - make_tuple(), FUNC_SW_VFC_TRIPLE_MAKE_TUPLE, closed, REQ_SW_VFC_TUPLE}
    /// @sa TTriple
    /// @tparam FirstType   type of first member of triple
    /// @tparam SecondType  type of second member of triple
    /// @tparam ThirdType   type of third member of triple
    /// @param f_first      instance of FirstType
    /// @param f_second     instance of SecondType
    /// @param f_third      instance of ThirdType
    /// @return TTriple instance with the specified entries
    //-------------------------------------------------------------------------
    template <class FirstType, class SecondType, class ThirdType>
    TTriple<FirstType,SecondType,ThirdType> make_tuple  (const FirstType& f_first, const SecondType& f_second, const ThirdType& f_third);

    // template comparison operators

    //-------------------------------------------------------------------------
    /// returns true if two TTriple objects are identical.
    /// @dspec{1393}     The SW component "vfc" shall return the boolean value "true" if two
    ///                  given triple instances are equivalent otherwise it shall return the
    ///                  boolean value "false".
    /// @dsphinx{TTriple - equality operator: equal to, FUNC_SW_VFC_TRIPLE_EQUAL_OPERATOR, closed, REQ_SW_VFC_TUPLE}
    /// @sa TTriple
    /// @tparam FirstType   type of first member of triple
    /// @tparam SecondType  type of second member of triple
    /// @tparam ThirdType   type of third member of triple
    /// @param f_lhs        TTriple instance on left hand side of comparison
    /// @param f_rhs        TTriple instance on right hand side of comparison
    /// @return true if the given instances are identical, else return false
    //-------------------------------------------------------------------------
    template <class FirstType, class SecondType, class ThirdType>
    bool    operator==  (   const TTriple<FirstType,SecondType,ThirdType>& f_lhs,
                            const TTriple<FirstType,SecondType,ThirdType>& f_rhs);

    //-------------------------------------------------------------------------
    /// returns true if two TTriple objects are not identical.
    /// @dspec{1394}     The SW component "vfc" shall shall return the boolean value "true" if
    ///                  two given triple instances are NOT equivalent otherwise it shall return
    ///                  the boolean value "false".
    /// @dsphinx{TTriple - equality operator: not equal to, FUNC_SW_VFC_TRIPLE_NOT_EQUAL_OPERATOR, closed, REQ_SW_VFC_TUPLE}
    /// @sa TTriple
    /// @tparam FirstType   type of first member of triple
    /// @tparam SecondType  type of second member of triple
    /// @tparam ThirdType   type of third member of triple
    /// @param f_lhs        TTriple instance on left hand side of comparison
    /// @param f_rhs        TTriple instance on right hand side of comparison
    /// @return true if the given instances are different, else return false
    //-------------------------------------------------------------------------
    template <class FirstType, class SecondType, class ThirdType>
    bool    operator!=  (   const TTriple<FirstType,SecondType,ThirdType>& f_lhs,
                            const TTriple<FirstType,SecondType,ThirdType>& f_rhs);

    //-------------------------------------------------------------------------
    /// returns true for (A < B) if TTriple object A is less than TTriple object B.
    /// @dspec{1395}     The SW component "vfc" shall compare two given triples lexicographically
    ///                  and check if the first given triple is smaller-than (<), larger-than (>),
    ///                  smaller-or-equal (<=), or larger-or-equal (>=) than the other given triple
    ///                  and return the boolean value "true" if the checked relation holds otherwise
    ///                  it shall return the boolean value "false".
    /// @dsphinx{TTriple - less than operator, FUNC_SW_VFC_TRIPLE_LESS_THAN_OPERATOR, closed, REQ_SW_VFC_TUPLE}
    /// @sa TTriple
    /// @tparam FirstType   type of first member of triple
    /// @tparam SecondType  type of second member of triple
    /// @tparam ThirdType   type of third member of triple
    /// @param f_lhs        TTriple instance on left hand side of comparison
    /// @param f_rhs        TTriple instance on right hand side of comparison
    /// @return true if the left-hand-side is lexicographically smaller the
    ///         right-hand-side, else return false
    //-------------------------------------------------------------------------
    template <class FirstType, class SecondType, class ThirdType>
    bool    operator<   (   const TTriple<FirstType,SecondType,ThirdType>& f_lhs,
                            const TTriple<FirstType,SecondType,ThirdType>& f_rhs);

    //-------------------------------------------------------------------------
    /// returns true for (A > B) if TTriple object A is greater than TTriple object B.
    /// @dspecref{1395}
    /// @dsphinx{TTriple - greater than operator, FUNC_SW_VFC_TRIPLE_GREATER_THAN_OPERATOR, closed, REQ_SW_VFC_TUPLE}
    /// @sa TTriple
    /// @tparam FirstType   type of first member of triple
    /// @tparam SecondType  type of second member of triple
    /// @tparam ThirdType   type of third member of triple
    /// @param f_lhs        TTriple instance on left hand side of comparison
    /// @param f_rhs        TTriple instance on right hand side of comparison
    /// @return true if the left-hand-side is lexicographically greater than the
    ///         right-hand-side, else return false
    //-------------------------------------------------------------------------
    template <class FirstType, class SecondType, class ThirdType>
    bool    operator>   (   const TTriple<FirstType,SecondType,ThirdType>& f_lhs,
                            const TTriple<FirstType,SecondType,ThirdType>& f_rhs);

    //-------------------------------------------------------------------------
    /// returns true for (A <= B) if TTriple object A is less than or equal to TTriple object B.
    /// @dspecref{1395}
    /// @dsphinx{TTriple - less than or equal to operator, FUNC_SW_VFC_TRIPLE_LESS_EQUAL_OPERATOR, closed, REQ_SW_VFC_TUPLE}
    /// @sa TTriple
    /// @tparam FirstType   type of first member of triple
    /// @tparam SecondType  type of second member of triple
    /// @tparam ThirdType   type of third member of triple
    /// @param f_lhs        TTriple instance on left hand side of comparison
    /// @param f_rhs        TTriple instance on right hand side of comparison
    /// @return true if the left-hand-side is lexicographically less-or-equal
    ///         to the right-hand-side, else return false
    //-------------------------------------------------------------------------
    template <class FirstType, class SecondType, class ThirdType>
    bool    operator<=  (   const TTriple<FirstType,SecondType,ThirdType>& f_lhs,
                            const TTriple<FirstType,SecondType,ThirdType>& f_rhs);

    //-------------------------------------------------------------------------
    /// returns true for (A >= B) if TTriple object A is greater than or equal to TTriple object B.
    /// @dspecref{1395}
    /// @dsphinx{TTriple - greater than or equal to operator, FUNC_SW_VFC_TRIPLE_GREATER_EQUAL_OPERATOR, closed, REQ_SW_VFC_TUPLE}
    /// @sa TTriple
    /// @tparam FirstType   type of first member of triple
    /// @tparam SecondType  type of second member of triple
    /// @tparam ThirdType   type of third member of triple
    /// @param f_lhs        TTriple instance on left hand side of comparison
    /// @param f_rhs        TTriple instance on right hand side of comparison
    /// @return true if the left-hand-side is lexicographically greater-or-equal
    ///         to the right-hand-side, else return false
    //-------------------------------------------------------------------------
    template <class FirstType, class SecondType, class ThirdType>
    bool    operator>=  (   const TTriple<FirstType,SecondType,ThirdType>& f_lhs,
                            const TTriple<FirstType,SecondType,ThirdType>& f_rhs);

    //=========================================================================
    /// @class TQuadruple
    /// @brief 
    /// A class that provides for the ability to treat four objects of
    /// arbitrary types as a single object.
    /// The template class stores a quadruple of objects of type `FirstType`,
    /// `SecondType`, `ThirdType` and `FourthType`, respectively.
    /// The type `first_type` is the same as the template parameter `FirstType` and
    /// the type `second_type` is the same as the template parameter `SecondType`
    /// and so on.
    /// Each specified type needs to supply only a default constructor,
    /// a single-argument constructor, and a destructor.
    ///
    /// The most common use for a TQuadruple is as return types for functions that
    /// return four values.
    ///
    /// @tparam FirstType   type of first  member of quadruple
    /// @tparam SecondType  type of second member of quadruple
    /// @tparam ThirdType   type of third  member of quadruple
    /// @tparam FourthType  type of fourth member of quadruple
    ///
    /// @sa
    /// - TPair
    /// - TTriple
    /// @ingroup vfc_group_core_types
    /// @author zvh2hi
    //=========================================================================

    template <class FirstType, class SecondType=FirstType, class ThirdType=FirstType, class FourthType=FirstType>
    class TQuadruple
    {
    public:
        using tuple_type = TQuadruple<FirstType,SecondType,ThirdType,FourthType>;

        using first_type = FirstType;
        using second_type = SecondType;
        using third_type = ThirdType;
        using fourth_type = FourthType;

    public:
        /// c'tor, initializes all members with their default c'tor
        /// @dspec{1648}     The SW component "vfc" shall create an empty quadruple where all
        ///                  entries are initialized with their respective default constructors.
        /// @dsphinx{TQuadruple - default constructor, FUNC_SW_VFC_QUADRUPLE_DEFAULT_CONSTRUCTOR, closed, REQ_SW_VFC_TUPLE}
        TQuadruple (void);

        ~TQuadruple() = default;

        /// c'tor, initializes members with specified values
        /// @dspec{1405}     The SW component "vfc" shall create a quadruple instance from four
        ///                  given values and return the created quadruple.
        /// @dsphinx{TQuadruple - parametrized constructor, FUNC_SW_VFC_QUADRUPLE_PARAMETRIZED_CONSTRUCTOR, closed, REQ_SW_VFC_TUPLE}
        /// @param f_first  instance of first_type
        /// @param f_second instance of second_type
        /// @param f_third  instance of third_type
        /// @param f_fourth instance of fourth_type
        TQuadruple (    const first_type&   f_first, const second_type&  f_second,
                        const third_type&   f_third, const fourth_type&  f_fourth);
        /// copy constructor
        /// @dspec{1406}     The SW component "vfc" shall create a quadruple by copying contents
        ///                  of a given quadruple.
        /// @dsphinx{TQuadruple - copy constructor, FUNC_SW_VFC_QUADRUPLE_COPY_CONSTRUCTOR, closed, REQ_SW_VFC_TUPLE}
        /// @param f_other  TQuadruple that serves as the source of the copy
        TQuadruple (const TQuadruple<FirstType,SecondType,ThirdType,FourthType>& f_other);
        /// Copy Assignment Operator
        /// @dspec{1407}     The SW component "vfc" shall copy contents of a given quadruple.
        /// @dsphinx{TQuadruple - copy assignment operator, FUNC_SW_VFC_QUADRUPLE_COPY_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_TUPLE}
        /// @param f_other  TTriple that serves as the source of the assignment
        TQuadruple& operator=(const TQuadruple& f_other);

        /// returns the first object (read-only)
        /// @dspec{1408}     The SW component "vfc" shall access contents of a given quadruple
        ///                  and return the value of the requested entry.
        /// @dsphinx{TQuadruple - first(), FUNC_SW_VFC_QUADRUPLE_FIRST, closed, REQ_SW_VFC_TUPLE}
        /// @return const reference to the first item of type first_type
        const first_type&   first    (void) const    { return m_first;}
        /// returns the second object (read-only)
        /// @dspecref{1408}
        /// @dsphinx{TQuadruple - second(), FUNC_SW_VFC_QUADRUPLE_SECOND, closed, REQ_SW_VFC_TUPLE}
        /// @return const reference to the second item of type second_type
        const second_type&  second   (void) const    { return m_second;}
        /// returns the third object (read-only)
        /// @dspecref{1408}
        /// @dsphinx{TQuadruple - third(), FUNC_SW_VFC_QUADRUPLE_THIRD, closed, REQ_SW_VFC_TUPLE}
        /// @return const reference to the third item of type third_type
        const third_type&   third    (void) const    { return m_third;}
        /// returns the fourth object (read-only)
        /// @dspecref{1408}
        /// @dsphinx{TQuadruple - fourth(), FUNC_SW_VFC_QUADRUPLE_FOURTH, closed, REQ_SW_VFC_TUPLE}
        /// @return const reference to the fourth item of type fourth_type
        const fourth_type&  fourth   (void) const    { return m_fourth;}

        /// returns the first object (read-write)
        /// @dspecref{1408}
        /// @return reference to the first item of type first_type
        first_type&         first    (void)          { return m_first;} // PRQA S 4024 # Technical debt L2 id=00c1f0eeb5e36a2b4bfa-e666fb38c2581e04
        /// returns the second object (read-write)
        /// @dspecref{1408}
        /// @return reference to the second item of type second_type
        second_type&        second   (void)          { return m_second;} // PRQA S 4024 # Technical debt L2 id=00c14f7d45a63bdd4d22-1183364d7bd3ef58
        /// returns the third object (read-write)
        /// @dspecref{1408}
        /// @return reference to the third item of type third_type
        third_type&         third    (void)          { return m_third;} // PRQA S 4024 # Technical debt L2 id=00c195459ec7f53746e0-f79c2d9b610eda3e
        /// returns the fourth object (read-write)
        /// @dspecref{1408}
        /// @return reference to the fourth item of type fourth_type
        fourth_type&        fourth   (void)          { return m_fourth;} // PRQA S 4024 # Technical debt L2 id=00c1cfdc83adbb234f67-357aad13cbec2e25

    private:
        first_type  m_first;    /// first object
        second_type m_second;   /// second object
        third_type  m_third;    /// third object
        fourth_type m_fourth;   /// fourth object
    };

    // creation functions

    //-------------------------------------------------------------------------
    /// A template helper function used to construct objects of type TQuadruple<T1,T2,T3,T4>,
    /// where the component types are based on the data types passed as parameters.
    /// @dspecref{1405}
    /// @dsphinx{TQuadruple - make_quadruple(), FUNC_SW_VFC_QUADRUPLE_MAKE_QUADRUPLE, closed, REQ_SW_VFC_TUPLE}
    /// @sa TQuadruple
    /// @tparam FirstType   type of first  member of quadruple
    /// @tparam SecondType  type of second member of quadruple
    /// @tparam ThirdType   type of third  member of quadruple
    /// @tparam FourthType  type of fourth member of quadruple
    /// @param f_first      instance of FirstType
    /// @param f_second     instance of SecondType
    /// @param f_third      instance of ThirdType
    /// @param f_fourth     instance of FourthType
    /// @return TQuadruple instance with the specified entries
    //-------------------------------------------------------------------------
    template <class FirstType, class SecondType, class ThirdType, class FourthType>
    TQuadruple<FirstType,SecondType,ThirdType,FourthType> make_quadruple(   const FirstType&    f_first,
                                                                            const SecondType&   f_second,
                                                                            const ThirdType&    f_third,
                                                                            const FourthType&   f_fourth);

    //-------------------------------------------------------------------------
    /// A template helper function used to construct objects of type TQuadruple<T1,T2,T3,T4>,
    /// where the component types are based on the data types passed as parameters.
    /// @dspecref{1405}
    /// @dsphinx{TQuadruple - make_tuple(), FUNC_SW_VFC_QUADRUPLE_MAKE_TUPLE, closed, REQ_SW_VFC_TUPLE}
    /// @sa TQuadruple
    /// @tparam FirstType   type of first  member of quadruple
    /// @tparam SecondType  type of second member of quadruple
    /// @tparam ThirdType   type of third  member of quadruple
    /// @tparam FourthType  type of fourth member of quadruple
    /// @return TQuadruple instance with the specified entries
    //-------------------------------------------------------------------------
    template <class FirstType, class SecondType, class ThirdType, class FourthType>
    TQuadruple<FirstType,SecondType,ThirdType,FourthType> make_tuple    (   const FirstType&    f_first,
                                                                            const SecondType&   f_second,
                                                                            const ThirdType&    f_third,
                                                                            const FourthType&   f_fourth);

    // template comparison operators

    //-------------------------------------------------------------------------
    /// returns true if two TQuadruple objects are identical.
    /// @dspec{1409}     The SW component "vfc" shall return the boolean value "true" if
    ///                  two given quadruple are equivalent otherwise it shall return the
    ///                  boolean value "false".
    /// @dsphinx{TQuadruple - equality operators: equal to, FUNC_SW_VFC_QUADRUPLE_EQUAL_OPERATOR, closed, REQ_SW_VFC_TUPLE}
    /// @sa TQuadruple
    /// @tparam FirstType   type of first  member of quadruple
    /// @tparam SecondType  type of second member of quadruple
    /// @tparam ThirdType   type of third  member of quadruple
    /// @tparam FourthType  type of fourth member of quadruple
    /// @param f_lhs        TQuadruple instance on left hand side of comparison
    /// @param f_rhs        TQuadruple instance on right hand side of comparison
    /// @return true if the given instances are identical, else return false
    //-------------------------------------------------------------------------
    template <class FirstType, class SecondType, class ThirdType, class FourthType>
    bool    operator==  (   const TQuadruple<FirstType,SecondType,ThirdType,FourthType>& f_lhs,
                            const TQuadruple<FirstType,SecondType,ThirdType,FourthType>& f_rhs);

    //-------------------------------------------------------------------------
    /// returns true if two TQuadruple objects are not identical.
    /// @dspec{1410}     The SW component "vfc" shall return the boolean value "true" if two
    ///                  given quadruples are NOT equivalent otherwise it shall return the boolean
    ///                  value "false".
    /// @dsphinx{TQuadruple - equality operators: not equal to, FUNC_SW_VFC_QUADRUPLE_NOT_EQUAL_OPERATOR, closed, REQ_SW_VFC_TUPLE}
    /// @sa TQuadruple
    /// @tparam FirstType   type of first  member of quadruple
    /// @tparam SecondType  type of second member of quadruple
    /// @tparam ThirdType   type of third  member of quadruple
    /// @tparam FourthType  type of fourth member of quadruple
    /// @param f_lhs        TQuadruple instance on left hand side of comparison
    /// @param f_rhs        TQuadruple instance on right hand side of comparison
    /// @return true if the given instances are different, else return false
    //-------------------------------------------------------------------------
    template <class FirstType, class SecondType, class ThirdType, class FourthType>
    bool    operator!=  (   const TQuadruple<FirstType,SecondType,ThirdType,FourthType>& f_lhs,
                            const TQuadruple<FirstType,SecondType,ThirdType,FourthType>& f_rhs);

    //-------------------------------------------------------------------------
    /// returns true for (A < B) if TQuadruple object A is less than TQuadruple object B.
    /// @dspec{1411}     The SW component "vfc" shall compare two given quadruples lexicographically
    ///                  and check if the first given quadruple is smaller than, larger than, smaller
    ///                  or equal, or larger or equan than the other given quadruple and return the
    ///                  boolean value "true" if the checked relation holds otherwise if shall return
    ///                  the boolean value "false".
    /// @dsphinx{TQuadruple - less than operator, FUNC_SW_VFC_QUADRUPLE_LESS_THAN_OPERATOR, closed, REQ_SW_VFC_TUPLE}
    /// @sa TQuadruple
    /// @tparam FirstType   type of first  member of quadruple
    /// @tparam SecondType  type of second member of quadruple
    /// @tparam ThirdType   type of third  member of quadruple
    /// @tparam FourthType  type of fourth member of quadruple
    /// @return true if the left-hand-side is lexicographically smaller then the
    ///         right-hand-side, else return false
    //-------------------------------------------------------------------------
    template <class FirstType, class SecondType, class ThirdType, class FourthType>
    bool    operator<   (   const TQuadruple<FirstType,SecondType,ThirdType,FourthType>& f_lhs,
                            const TQuadruple<FirstType,SecondType,ThirdType,FourthType>& f_rhs);

    //-------------------------------------------------------------------------
    /// returns true for (A > B) if TQuadruple object A is greater than TQuadruple object B.
    /// @dspecref{1411}
    /// @dsphinx{TQuadruple - greater than operator, FUNC_SW_VFC_QUADRUPLE_GREATER_THAN_OPERATOR, closed, REQ_SW_VFC_TUPLE}
    /// @sa TQuadruple
    /// @tparam FirstType   type of first  member of quadruple
    /// @tparam SecondType  type of second member of quadruple
    /// @tparam ThirdType   type of third  member of quadruple
    /// @tparam FourthType  type of fourth member of quadruple
    /// @return true if the left-hand-side is lexicographically greater than the
    ///         right-hand-side, else return false
    //-------------------------------------------------------------------------
    template <class FirstType, class SecondType, class ThirdType, class FourthType>
    bool    operator>   (   const TQuadruple<FirstType,SecondType,ThirdType,FourthType>& f_lhs,
                            const TQuadruple<FirstType,SecondType,ThirdType,FourthType>& f_rhs);

    //-------------------------------------------------------------------------
    /// returns true for (A <= B) if TQuadruple object A is less than or equal to TQuadruple object B.
    /// @dspecref{1411}
    /// @dsphinx{TQuadruple - less than or equal to operator, FUNC_SW_VFC_QUADRUPLE_LESS_EQUAL_OPERATOR, closed, REQ_SW_VFC_TUPLE}
    /// @sa TQuadruple
    /// @tparam FirstType   type of first  member of quadruple
    /// @tparam SecondType  type of second member of quadruple
    /// @tparam ThirdType   type of third  member of quadruple
    /// @tparam FourthType  type of fourth member of quadruple
    /// @return true if the left-hand-side is lexicographically less-or-equal
    ///         to the right-hand-side, else return false
    //-------------------------------------------------------------------------
    template <class FirstType, class SecondType, class ThirdType, class FourthType>
    bool    operator<=  (   const TQuadruple<FirstType,SecondType,ThirdType,FourthType>& f_lhs,
                            const TQuadruple<FirstType,SecondType,ThirdType,FourthType>& f_rhs);

    //-------------------------------------------------------------------------
    /// returns true for (A >= B) if TQuadruple object A is greater than or equal to TQuadruple object B.
    /// @dspecref{1411}
    /// @dsphinx{TQuadruple - greater than or equal to operator, FUNC_SW_VFC_QUADRUPLE_GREATER_EQUAL_OPERATOR, closed, REQ_SW_VFC_TUPLE}
    /// @sa TQuadruple
    /// @tparam FirstType   type of first  member of quadruple
    /// @tparam SecondType  type of second member of quadruple
    /// @tparam ThirdType   type of third  member of quadruple
    /// @tparam FourthType  type of fourth member of quadruple
    /// @return true if the left-hand-side is lexicographically greater-or-equal
    ///         to the right-hand-side, else return false
    //-------------------------------------------------------------------------
    template <class FirstType, class SecondType, class ThirdType, class FourthType>
    bool    operator>=  (   const TQuadruple<FirstType,SecondType,ThirdType,FourthType>& f_lhs,
                            const TQuadruple<FirstType,SecondType,ThirdType,FourthType>& f_rhs);


}   // namespace vfc closed

#include "vfc/core/vfc_tuple.inl"

#endif //VFC_TUPLE_HPP_INCLUDED

//=============================================================================
//  R E V I S I O N   H I S T O R Y
//-----------------------------------------------------------------------------
//  $Log: vfc_tuple.hpp  $
//  Revision 1.4 2016/04/12 16:37:58MESZ Jaeger Thomas (CC-DA/ENV1) (JAT2HI)
//  - vfc_tuple violates the rule of three: copy assignment operator is missing (mantis0005191)
// Revision 1.3 2007/08/24 13:37:26MESZ Dilip Krishna (RBEI/ESE) (dkn2kor)
// - removed generalized copy c'tor (mantis 1702)
// Revision 1.2 2007/07/23 13:04:27IST Zitzewitz Henning von (CR/AEM5) (zvh2hi)
// - doxygen grouping (mantis1744)
// - added documentation
// Revision 1.1 2006/06/27 17:49:15CEST Zitzewitz Henning von (CR/AEM5) (ZVH2HI)
// Initial revision
// Member added to project d:/MKS_Data/Projects/platform-components/ivs/algo/pc_ivs_vfc/include/vfc/core/core.pj
//=============================================================================
