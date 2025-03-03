/// @copyright Copyright (C) 2005-2021 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
///
/// @file


#ifndef VFC_CONICS_HPP_INCLUDED
#define VFC_CONICS_HPP_INCLUDED

// vfc core includes
#include "vfc/core/vfc_math.hpp"
#include "vfc/core/vfc_trig.hpp"
#include "vfc/core/vfc_type_traits.hpp"   // used for TIsValidArithmetic
#include "vfc/core/vfc_static_assert.hpp" // used for VFC_STATIC_ASSERT

namespace vfc
{    // namespace vfc opened
    namespace intern
    {   // namespace intern opened
        //=========================================================================
        //  TEllipseBase<>
        //-------------------------------------------------------------------------
        /// base class for TEllipse<>
        /// represents an arbitrary rotated and translated ellipse
        //=========================================================================
        template <class ValueType>
        class TEllipseBase
        {
        public:
            using value_type = ValueType;

            /// c'tor, sets ellipse to unit circle as default
            /// @dspecref{884}
            /// @dsphinx{TEllipseBase - parametrized constructor, FUNC_SW_VFC_CONICS_ELLIPSEBASE_PARAMETRIZED_CONSTRUCTOR, closed, REQ_SW_VFC_CONIC_SECTION}
            explicit TEllipseBase(const ValueType& centerX = static_cast<ValueType>(0),    ///< ellipse center x coordinate
                const ValueType& centerY = static_cast<ValueType>(0),           ///< ellipse center y coordinate
                const ValueType& a = static_cast<ValueType>(1),                 ///< length of semi-major axis
                const ValueType& b = static_cast<ValueType>(1),                 ///< length of semi-minor axis
                const TRadian<ValueType>& theta_rad = TRadian<ValueType>(),     ///< rotation angle in radians
                const ValueType& ct = static_cast<ValueType>(1),                ///< cosine of rotation angle
                const ValueType& st = static_cast<ValueType>(0)                 ///< sine of rotation angle
            );

            /// @dspecref{885}
            /// @dsphinx{TEllipseBase - setA(), FUNC_SW_VFC_CONICS_ELLIPSEBASE_SET_A, closed, REQ_SW_VFC_CONIC_SECTION, REQ_SW_VFC_SECURITY_TESTS}
            void    setA(const ValueType& a);

            /// @dspecref{885}
            /// @dsphinx{TEllipseBase - setB(), FUNC_SW_VFC_CONICS_ELLIPSEBASE_SET_B, closed, REQ_SW_VFC_CONIC_SECTION, REQ_SW_VFC_SECURITY_TESTS}
            void    setB(const ValueType& b);

            /// @dspecref{885}
            /// @dsphinx{TEllipseBase - setCenter(), FUNC_SW_VFC_CONICS_ELLIPSEBASE_SET_CENTER, closed, REQ_SW_VFC_CONIC_SECTION}
            void    setCenter(const ValueType& xc, ValueType yc);

            /// @dspec{886}     The SW component "vfc" shall return a reference to the specified get
            ///                 ellipse parameter of the given ellipse instance.
            /// @dsphinx{TEllipseBase - getA(), FUNC_SW_VFC_CONICS_ELLIPSEBASE_GET_A, closed, REQ_SW_VFC_CONIC_SECTION}
            const ValueType&        getA(void)    const { return m_a; }

            /// @dspecref{886}
            /// @dsphinx{TEllipseBase - getB(), FUNC_SW_VFC_CONICS_ELLIPSEBASE_GET_B, closed, REQ_SW_VFC_CONIC_SECTION}
            const ValueType&        getB(void)    const { return m_b; }

            /// @dspecref{886}
            /// @dsphinx{TEllipseBase - getTheta(), FUNC_SW_VFC_CONICS_ELLIPSEBASE_GET_THETA, closed, REQ_SW_VFC_CONIC_SECTION}
            const TRadian<ValueType>&  getTheta(void)    const { return m_theta_rad; }

            /// @dspecref{886}
            /// @dsphinx{TEllipseBase - getCenterX(), FUNC_SW_VFC_CONICS_ELLIPSEBASE_GET_CENTER_X, closed, REQ_SW_VFC_CONIC_SECTION}
            const ValueType&        getCenterX(void)    const { return m_xc; }

            /// @dspecref{886}
            /// @dsphinx{TEllipseBase - getCenterY(), FUNC_SW_VFC_CONICS_ELLIPSEBASE_GET_CENTER_Y, closed, REQ_SW_VFC_CONIC_SECTION}
            const ValueType&        getCenterY(void)    const { return m_yc; }

            /// @dspec{887}     The SW component "vfc" shall evaluate an ellipse equation of the
            ///                 given ellipse instance for given x and y parameters and return the
            ///                 resulting scalar value which is 1 if the specified point is on the ellipse.
            /// @dsphinx{TEllipseBase - evaluate_xy(), FUNC_SW_VFC_CONICS_ELLIPSEBASE_EVALUATE_XY, closed, REQ_SW_VFC_CONIC_SECTION}
            /// evaluates ellipse equitation with p(x,y), returns 1, if p lies on ellipse perimeter
            ValueType        evaluate_xy(const ValueType& x, const ValueType& y);

        protected:

            // original parameters
            ValueType           m_xc;
            ValueType           m_yc;
            ValueType           m_a;
            ValueType           m_b;
            TRadian<ValueType>  m_theta_rad;

            // derived (and cached) parameters
            ValueType           m_oneOverA2;
            ValueType           m_oneOverB2;
            ValueType           m_ct;
            ValueType           m_st;
        };
    }

    //=========================================================================
    /// @class TConicSection
    /// @brief
    /// represents a general conic section equitation:
    /// Ax^2 + Bxy + Cy^2 + Dx + Ey + F = 0.
    /// @author zvh2hi
    /// @ingroup vfc_group_geo_conics
    /// @tparam ValueType The type of the data that a conic section holds
    //=========================================================================
    template <class ValueType>
    class TConicSection
    {
    public:
        using value_type = ValueType;

        /// @dspec{880}     The SW component "vfc" shall construct a conic section instance with
        ///                 given conic equation coefficient values.
        /// @dsphinx{TConicSection - parametrized constructor, FUNC_SW_VFC_CONICS_CONICSECTION_PARAMETRIZED_CONSTRUCTOR, closed, REQ_SW_VFC_CONIC_SECTION}
        /// @param coeffA General Cartesian form coefficient A
        /// @param coeffB General Cartesian form coefficient B
        /// @param coeffC General Cartesian form coefficient C
        /// @param coeffD General Cartesian form coefficient D
        /// @param coeffE General Cartesian form coefficient E
        /// @param coeffF General Cartesian form coefficient F
        explicit TConicSection( const ValueType& coeffA=0, const ValueType& coeffB=0, const ValueType& coeffC=0,
                                const ValueType& coeffD=0, const ValueType& coeffE=0, const ValueType& coeffF=0)
        :    m_A(coeffA), m_B(coeffB), m_C(coeffC), m_D(coeffD), m_E(coeffE), m_F(coeffF) {}

        /// @dspec{881}     The SW component "vfc" shall evaluate conic equation of a given conic
        ///                 instance for given x and y parameters and return the resulting scalar
        ///                 value which is zero when the point lies on the conic section.
        /// @dsphinx{TConicSection - evaluate_xy(), FUNC_SW_VFC_CONICS_CONICSECTION_EVALUATE_XY, closed, REQ_SW_VFC_CONIC_SECTION}
        /// @param x x value of a given pointer
        /// @param y y value of a given pointer
        ValueType    evaluate_xy (const ValueType& x, const ValueType& y) // PRQA S 4211 # Technical debt L4 id=01bebff1a52f8dad493b-7e9f2f8ba7973187
        {
            static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TConicSection::evaluate_xy");
            return m_A*x*x + m_B*x*y + m_C*y*y + m_D*x + m_E*y + m_F;
        }

        /// @dspec{882}     The SW component "vfc" shall set conic instance parameters to the
        ///                 given parameters.
        /// @dsphinx{TConicSection - set(), FUNC_SW_VFC_CONICS_CONICSECTION_SET, closed, REQ_SW_VFC_CONIC_SECTION}
        /// @param coeffA General Cartesian form coefficient A
        /// @param coeffB General Cartesian form coefficient B
        /// @param coeffC General Cartesian form coefficient C
        /// @param coeffD General Cartesian form coefficient D
        /// @param coeffE General Cartesian form coefficient E
        /// @param coeffF General Cartesian form coefficient F
        void    set     (   const ValueType& coeffA, const ValueType& coeffB, const ValueType& coeffC,
                            const ValueType& coeffD, const ValueType& coeffE, const ValueType& coeffF);

        /// @dspecref{882}
        /// @dsphinx{TConicSection - set() same value, FUNC_SW_VFC_CONICS_CONICSECTION_SET_SAME_VALUE, closed, REQ_SW_VFC_CONIC_SECTION}
        /// @param val General Cartesian form coefficients
        void    set        (const ValueType& val)    { set(val,val,val,val,val,val);}

        /// @dspec{883}     The SW component "vfc" shall return a reference to the specified
        ///                 conic parameter of the given conic instance.
        /// @dsphinx{TConicSection - coeffA() const, FUNC_SW_VFC_CONICS_CONICSECTION_COEFFA_CONST, closed, REQ_SW_VFC_CONIC_SECTION}
        /// @return const General Cartesian form coefficient A
        const   ValueType& coeffA    (void)    const    {    return m_A;}

        /// @dspecref{883}
        /// @dsphinx{TConicSection - coeffB() const, FUNC_SW_VFC_CONICS_CONICSECTION_COEFFB_CONST, closed, REQ_SW_VFC_CONIC_SECTION}
        /// @return const General Cartesian form coefficient B
        const   ValueType& coeffB    (void)    const    {    return m_B;}

        /// @dspecref{883}
        /// @dsphinx{TConicSection - coeffC() const, FUNC_SW_VFC_CONICS_CONICSECTION_COEFFC_CONST, closed, REQ_SW_VFC_CONIC_SECTION}
        /// @return const General Cartesian form coefficient C
        const   ValueType& coeffC    (void)    const    {    return m_C;}

        /// @dspecref{883}
        /// @dsphinx{TConicSection - coeffD() const, FUNC_SW_VFC_CONICS_CONICSECTION_COEFFD_CONST, closed, REQ_SW_VFC_CONIC_SECTION}
        /// @return const General Cartesian form coefficient D
        const   ValueType& coeffD    (void)    const    {    return m_D;}

        /// @dspecref{883}
        /// @dsphinx{TConicSection - coeffE() const, FUNC_SW_VFC_CONICS_CONICSECTION_COEFFE_CONST, closed, REQ_SW_VFC_CONIC_SECTION}
        /// @return const General Cartesian form coefficient E
        const   ValueType& coeffE    (void)    const    {    return m_E;}

        /// @dspecref{883}
        /// @dsphinx{TConicSection - coeffF() const, FUNC_SW_VFC_CONICS_CONICSECTION_COEFFF_CONST, closed, REQ_SW_VFC_CONIC_SECTION}
        /// @return const General Cartesian form coefficient F
        const   ValueType& coeffF    (void)    const    {    return m_F;}

        // qacpp-4024-R1: Providing full access to internal private member is by design and intentional.
        /// @dspecref{883}
        /// @dsphinx{TConicSection - coeffA(), FUNC_SW_VFC_CONICS_CONICSECTION_COEFFA, closed, REQ_SW_VFC_CONIC_SECTION}
        /// @return General Cartesian form coefficient A
        ValueType& coeffA            (void)             {    return m_A;} // PRQA S 4024 # R1

        /// @dspecref{883}
        /// @dsphinx{TConicSection - coeffB(), FUNC_SW_VFC_CONICS_CONICSECTION_COEFFB, closed, REQ_SW_VFC_CONIC_SECTION}
        /// @return General Cartesian form coefficient B
        ValueType& coeffB            (void)             {    return m_B;} // PRQA S 4024 # R1

        /// @dspecref{883}
        /// @dsphinx{TConicSection - coeffC(), FUNC_SW_VFC_CONICS_CONICSECTION_COEFFC, closed, REQ_SW_VFC_CONIC_SECTION}
        /// @return General Cartesian form coefficient C
        ValueType& coeffC            (void)             {    return m_C;} // PRQA S 4024 # R1

        /// @dspecref{883}
        /// @dsphinx{TConicSection - coeffD(), FUNC_SW_VFC_CONICS_CONICSECTION_COEFFD, closed, REQ_SW_VFC_CONIC_SECTION}
        /// @return General Cartesian form coefficient D
        ValueType& coeffD            (void)             {    return m_D;} // PRQA S 4024 # R1

        /// @dspecref{883}
        /// @dsphinx{TConicSection - coeffE(), FUNC_SW_VFC_CONICS_CONICSECTION_COEFFE, closed, REQ_SW_VFC_CONIC_SECTION}
        /// @return General Cartesian form coefficient E
        ValueType& coeffE            (void)             {    return m_E;} // PRQA S 4024 # R1

        /// @dspecref{883}
        /// @dsphinx{TConicSection - coeffF(), FUNC_SW_VFC_CONICS_CONICSECTION_COEFFF, closed, REQ_SW_VFC_CONIC_SECTION}
        /// @return General Cartesian form coefficient F
        ValueType& coeffF            (void)             {    return m_F;} // PRQA S 4024 # R1
    private:
        ValueType    m_A;
        ValueType    m_B;
        ValueType    m_C;
        ValueType    m_D;
        ValueType    m_E;
        ValueType    m_F;
    };

    //=========================================================================
    /// @class TEllipse
    /// @brief
    /// represents an arbitrary rotated and translated ellipse.
    /// @code
    /// (X-C)t * Rt * D * R * (X-C) = 1
    /// C=ellipse center [Cx Cy]t
    /// R=rotation matrix [ cos(t) sin(t)]
    ///                   [-sin(t) cos(t)]
    /// D=major/minor axis [ 1/a^2    0   ]
    ///                    [   0    1/b^2 ]
    /// @endcode
    /// @author zvh2hi
    /// @ingroup vfc_group_geo_conics
    /// @tparam ValueType The type of the data that an ellipse holds
    //=========================================================================
    template <class ValueType>
    class TEllipse : public vfc::intern::TEllipseBase<ValueType>
    {
    public:
        /// c'tor, sets ellipse to unit circle as default
        /// @dspec{884}     The SW component "vfc" shall construct an ellipse instance from
        ///                 given center coordinates, given minor and major axis lengths and a
        ///                 given rotation angle.
        /// @dsphinx{TEllipse - parametrized constructor, FUNC_SW_VFC_CONICS_ELLIPSE_PARAMETRIZED_CONSTRUCTOR, closed, REQ_SW_VFC_CONIC_SECTION}
        /// @param centerX ellipse center x coordinate
        /// @param centerY ellipse center y coordinate
        /// @param a length of semi-major axis
        /// @param b length of semi-minor axis
        /// @param theta_rad rotation angle in radians
        explicit TEllipse    (   const ValueType& centerX    = static_cast<ValueType>(0),
                        const ValueType& centerY    = static_cast<ValueType>(0),
                        const ValueType& a          = static_cast<ValueType>(1),
                        const ValueType& b          = static_cast<ValueType>(1),
                        const TRadian<ValueType>& theta_rad = TRadian<ValueType>()
                    );

        /// calculate perimeter point p(x,y) from given phi
        /// @dspec{888}     The SW component "vfc" shall compute the ellipse point coordinates
        ///                 for a given angle value and store the point coordinates in the given
        ///                 parameter references.
        /// @dsphinx{TEllipse - evaluate_phi(), FUNC_SW_VFC_CONICS_ELLIPSE_EVALUATE_PHI, closed, REQ_SW_VFC_CONIC_SECTION}
        /// @param phi angle value reference
        /// @param[out] x reference to store x value of the perimeter pointer
        /// @param[out] y reference to store y value of the perimeter pointer
        void    evaluate_phi(const TRadian<ValueType>& phi, ValueType&x, ValueType& y);

        /// @dspec{885}     The SW component "vfc" shall set the specified ellipse parameters of
        ///                 the given ellipse instance.
        /// @dsphinx{TEllipse - set(), FUNC_SW_VFC_CONICS_ELLIPSE_SET, closed, REQ_SW_VFC_CONIC_SECTION}
        /// @param centerX ellipse center x coordinate
        /// @param centerY ellipse center y coordinate
        /// @param a length of semi-major axis
        /// @param b length of semi-minor axis
        /// @param theta_rad rotation angle in radians
        void    set(const ValueType& centerX,
            const ValueType& centerY,
            const ValueType& a,
            const ValueType& b,
            const TRadian<ValueType>& theta_rad
        );

        /// @dspecref{885}
        /// @dsphinx{TEllipse - setTheta(), FUNC_SW_VFC_CONICS_ELLIPSE_SET_THETA, closed, REQ_SW_VFC_CONIC_SECTION}
        /// @param theta_rad rotation angle in radians
        void    setTheta(const TRadian<ValueType>& theta_rad);
    };

#ifdef VFC_ENABLE_QM_MATH
    // Non qualified functions for ASIL moved to separate namespace
    namespace only_qm {
        /// @tparam ValueType The type of the data that an ellipse holds
        template <class ValueType>
        class TEllipse : public vfc::intern::TEllipseBase<ValueType>
        {
        public:
            /// c'tor, sets ellipse to unit circle as default
            /// @dspecref{884}
            /// @dsphinx{TEllipse - parametrized constructor 64 bit, FUNC_SW_VFC_CONICS_ELLIPSE_PARAMETRIZED_CONSTRUCTOR_64, closed, REQ_SW_VFC_CONIC_SECTION}
            /// @param centerX ellipse center x coordinate
            /// @param centerY ellipse center y coordinate
            /// @param a length of semi-major axis
            /// @param b length of semi-minor axis
            /// @param theta_rad rotation angle in radians
            TEllipse(const ValueType& centerX = static_cast<ValueType>(0),
                     const ValueType& centerY = static_cast<ValueType>(0),
                     const ValueType& a = static_cast<ValueType>(1),
                     const ValueType& b = static_cast<ValueType>(1),
                     const TRadian<ValueType>& theta_rad = TRadian<ValueType>()
            );

            /// calculate perimeter point p(x,y) from given phi
            /// @dspecref{888}
            /// @dsphinx{TEllipse - evaluate_phi() 64 bit, FUNC_SW_VFC_CONICS_ELLIPSE_EVALUATE_PHI_64, closed, REQ_SW_VFC_CONIC_SECTION}
            /// @param phi angle value reference
            /// @param[out] x reference to store x value of the perimeter pointer
            /// @param[out] y reference to store y value of the perimeter pointer
            void    evaluate_phi(const TRadian<ValueType>& phi, ValueType&x, ValueType& y);

            /// @dspecref{885}
            /// @dsphinx{TEllipse - set() 64 bit, FUNC_SW_VFC_CONICS_ELLIPSE_SET_64, closed, REQ_SW_VFC_CONIC_SECTION}
            /// @param centerX ellipse center x coordinate
            /// @param centerY ellipse center y coordinate
            /// @param a length of semi-major axis
            /// @param b length of semi-minor axis
            /// @param theta_rad rotation angle in radians
            /// @note a and b shall not be zero
            void    set(const ValueType& centerX,
                        const ValueType& centerY,
                        const ValueType& a,
                        const ValueType& b,
                        const TRadian<ValueType>& theta_rad
            );

            /// @dspecref{885}
            /// @dsphinx{TEllipse - setTheta() 64 bit, FUNC_SW_VFC_CONICS_ELLIPSE_SET_THETA_64, closed, REQ_SW_VFC_CONIC_SECTION}
            /// @param theta_rad rotation angle in radians
            void    setTheta(const TRadian<ValueType>& theta_rad);
        };

        //-----------------------------------------------------------------------------
        /// calcEllipseFromGeneralConic for 64 bit calculation
        /// @dspecref{502}
        /// @dsphinx{TEllipse - calcEllipseFromGeneralConic() 64 bit, FUNC_SW_VFC_CONICS_ELLIPSE_CALC_ELLIPSE_FROM_GENERAL_CONIC_64, closed, REQ_SW_VFC_CONIC_SECTION}
        /// @tparam ValueType       The type of the data that a conic section holds
        /// @param f_conicSection   ConicSection Object
        /// @param[out] f_ellipse   Ellipse object
        //-----------------------------------------------------------------------------
        template <class ValueType>
        bool    calcEllipseFromGeneralConic(const   TConicSection<ValueType>&   f_conicSection,
            TEllipse<ValueType>&        f_ellipse
        );

        //-----------------------------------------------------------------------------
        /// calcGeneralConicFromEllipse for 64 bit calculation
        /// @dspecref{503}
        /// @dsphinx{TEllipse - calcGeneralConicFromEllipse() 64 bit, FUNC_SW_VFC_CONICS_ELLIPSE_CALC_GENERAL_CONIC_FROM_ELLIPSE_64, closed, REQ_SW_VFC_CONIC_SECTION}
        /// @tparam ValueType       The type of the data that a conic section holds
        /// @param[out] f_ellipse   Ellipse object
        /// @param f_conicSection   ConicSection Object
        //-----------------------------------------------------------------------------
        template <class ValueType>
        void    calcGeneralConicFromEllipse(const   TEllipse<ValueType>&        f_ellipse,
            TConicSection<ValueType>&   f_conicSection
        );
    }
#endif

    //-------------------------------------------------------------------------
    /// convenience function, calculates an ellipse object from a conic section
    /// object.
    /// @author zvh2hi
    /// @dspec{502}             The SW component "vfc" shall convert given conic section parameters
    ///                         to ellipse parameters and store the ellipse parameters in the given
    ///                         ellipse parameter references and return the boolean "true" if the
    ///                         conversion is possible or return the boolean "false" it is not possible.
    /// @dsphinx{TEllipse - calcEllipseFromGeneralConic(), FUNC_SW_VFC_CONICS_ELLIPSE_CALC_ELLIPSE_FROM_GENERAL_CONIC, closed, REQ_SW_VFC_CONIC_SECTION}
    /// @sa                     TConicSection
    /// @tparam ValueType       The type of the data that a conic section holds
    /// @param f_conicSection   ConicSection Object
    /// @param[out] f_ellipse   Ellipse object
    //-------------------------------------------------------------------------
    template <class ValueType>
    bool    calcEllipseFromGeneralConic (   const   TConicSection<ValueType>&   f_conicSection,
                                                    TEllipse<ValueType>&        f_ellipse
                                        );

    //-------------------------------------------------------------------------
    /// convenience function, calculates an conic section object from geometric
    /// ellipse object.
    /// @author zvh2hi
    /// @dspec{503}             The SW component "vfc" shall convert a given ellipse parameters
    ///                         to conic section parameters and store them in the given conic section
    ///                         parameter references.
    /// @dsphinx{TEllipse - calcGeneralConicFromEllipse(), FUNC_SW_VFC_CONICS_ELLIPSE_CALC_GENERAL_CONIC_FROM_ELLIPSE, closed, REQ_SW_VFC_CONIC_SECTION}
    /// @sa                     TEllipse
    /// @tparam ValueType       The type of the data that an  section holds
    /// @param[out] f_ellipse   Ellipse object
    /// @param f_conicSection   ConicSection Object
    //-------------------------------------------------------------------------
    template <class ValueType>
    void    calcGeneralConicFromEllipse (   const   TEllipse<ValueType>&        f_ellipse,
                                                    TConicSection<ValueType>&   f_conicSection
                                        );

}    // namespace vfc closed

#include "vfc/geo/vfc_conics.inl"

#endif // VFC_CONICS_HPP_INCLUDED
