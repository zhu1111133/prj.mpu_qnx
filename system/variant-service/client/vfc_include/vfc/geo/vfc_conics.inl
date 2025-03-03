/// @copyright Copyright (C) 2006-2021 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.


#ifndef VFC_CONICS_INL_INCLUDED
#define VFC_CONICS_INL_INCLUDED

// vfc geo includes
#include "vfc/geo/vfc_conics_util.hpp"  // used for calcEllipseFromGeneralConic()

template <class ValueType>
void    vfc::TConicSection<ValueType>::set
(   const ValueType& coeffA, const ValueType& coeffB, const ValueType& coeffC,
    const ValueType& coeffD, const ValueType& coeffE, const ValueType& coeffF)
{
    m_A = coeffA;
    m_B = coeffB;
    m_C = coeffC;
    m_D = coeffD;
    m_E = coeffE;
    m_F = coeffF;
}

template<class ValueType>
inline vfc::intern::TEllipseBase<ValueType>::TEllipseBase(const ValueType & centerX, const ValueType & centerY, const ValueType & a, const ValueType & b, const TRadian<ValueType>& theta_rad, const ValueType& ct, const ValueType& st) :
    m_theta_rad(theta_rad), m_ct(ct), m_st(st)
{
    setCenter(centerX, centerY);
    setA(a);
    setB(b);
}

template <class ValueType>
inline vfc::TEllipse<ValueType>::TEllipse(const ValueType & centerX, const ValueType & centerY, const ValueType & a, const ValueType & b, const TRadian<ValueType>& theta_rad) :
       vfc::intern::TEllipseBase<ValueType>::TEllipseBase(centerX, centerY, a, b, theta_rad, vfc::cos(theta_rad), vfc::sin(theta_rad))
{
    static_assert(TIsValidFloatingForFunction<ValueType>::value, "invalid arithmetic type used for TEllipse::TEllipse<ValueType>");
}

template <class ValueType>
void    vfc::TEllipse<ValueType>::set
(   const ValueType& centerX,
    const ValueType& centerY,
    const ValueType& a,
    const ValueType& b,
    const TRadian<ValueType>& theta_rad
)
{
    static_assert(TIsValidFloatingForFunction<ValueType>::value, "invalid arithmetic type used for TEllipse::set");
    this->setCenter(centerX,centerY);
    this->setA(a);
    this->setB(b);
    setTheta(theta_rad);
}

template <class ValueType>
void    vfc::intern::TEllipseBase<ValueType>::setA    (const ValueType& a)
{
    static_assert(TIsFloating<ValueType>::value, "invalid arithmetic type used for TEllipse::setA");
    VFC_REQUIRE2(vfc::notZero(a), "The given parameter a for semi-major axis shall not be zero");
    m_a = a;
    m_oneOverA2 = static_cast<ValueType>(1)/(a*a);
}

template <class ValueType>
void    vfc::intern::TEllipseBase<ValueType>::setB    (const ValueType& b)
{
    static_assert(TIsFloating<ValueType>::value, "invalid arithmetic type used for TEllipse::setB");
    VFC_REQUIRE2(vfc::notZero(b), "The given parameter a for semi-minor axis shall not be zero");
    m_b = b;
    m_oneOverB2 = static_cast<ValueType>(1)/(b*b);
}

template <class ValueType>
void    vfc::TEllipse<ValueType>::setTheta    (const TRadian<ValueType>& theta_rad)
{
    static_assert(TIsValidFloatingForFunction<ValueType>::value, "invalid arithmetic type used for TEllipse::setTheta");
    this->m_theta_rad = theta_rad;
    this->m_ct = static_cast<ValueType>(cos(theta_rad));
    this->m_st = static_cast<ValueType>(sin(theta_rad));
}

template <class ValueType>
void    vfc::intern::TEllipseBase<ValueType>::setCenter     (const ValueType& xc, ValueType yc)
{
    m_xc = xc;
    m_yc = yc;
}

/// evaluates ellipse equitation with p(x,y), returns 1, if p lies on ellipse perimeter
template <class ValueType>
ValueType    vfc::intern::TEllipseBase<ValueType>::evaluate_xy    (const ValueType& x, const ValueType& y) // PRQA S 4211 # Technical debt L4 id=01be07f36caf6b2e4e7a-f5dbff293f785b4f
{
    static_assert(TIsFloating<ValueType>::value, "invalid arithmetic type used for TEllipse::evaluate_xy");
    // transform point into ellipse coordinate-system (translate & rotate)
    const    ValueType    xs =  m_ct*(x-m_xc) + m_st*(y-m_yc);
    const    ValueType    ys = -m_st*(x-m_xc) + m_ct*(y-m_yc);

    // evaluate normal ellipse equitation
    return     xs*xs*m_oneOverA2 + ys*ys*m_oneOverB2;
}

/// returns perimeter point p(x,y) from given phi
template <class ValueType>
void    vfc::TEllipse<ValueType>::evaluate_phi    (const TRadian<ValueType>& phi, ValueType&x, ValueType& y) // PRQA S 4211 # Technical debt L4 id=01bea188d02b310f4581-13950fbd72a2617f
{
    static_assert(TIsFloating<ValueType>::value, "invalid arithmetic type used for TEllipse::evaluate_phi");
    const ValueType xe = this->m_a * static_cast<ValueType>(cos(phi));
    const ValueType ye = this->m_b * static_cast<ValueType>(sin(phi));

    x = xe * this->m_ct - ye * this->m_st + this->m_xc;
    y = xe * this->m_st + ye * this->m_ct + this->m_yc;
}

template <class ValueType>
inline
bool    vfc::calcEllipseFromGeneralConic(const TConicSection<ValueType>& f_conicSection, TEllipse<ValueType>& f_ellipse)
{
    static_assert(TIsValidFloatingForFunction<ValueType>::value, "invalid arithmetic type used for calcEllipseFromGeneralConic");
    ValueType xc{};
    ValueType yc{};
    ValueType a{};
    ValueType b{};
    TRadian<ValueType> theta;

    if ( true == calcEllipseFromGeneralConic  (     f_conicSection.coeffA(), f_conicSection.coeffB(), f_conicSection.coeffC(),
                                                    f_conicSection.coeffD(), f_conicSection.coeffE(), f_conicSection.coeffF(),
                                                    xc, yc, a, b, theta)    )
    {
        f_ellipse.setCenter(xc, yc);
        f_ellipse.setA(a);
        f_ellipse.setB(b);
        f_ellipse.setTheta(theta);
        return true;
    }
    else
    {
        return false;
    }
}

template <class ValueType>
inline
void    vfc::calcGeneralConicFromEllipse(const TEllipse<ValueType>& f_ellipse, TConicSection<ValueType>&   f_conicSection)
{
    static_assert(TIsValidFloatingForFunction<ValueType>::value, "invalid arithmetic type used for calcGeneralConicFromEllipse");
    calcGeneralConicFromEllipse(    f_ellipse.getCenterX(), f_ellipse.getCenterY(),
                                    f_ellipse.getA(), f_ellipse.getB(),
                                    f_ellipse.getTheta(),
                                    f_conicSection.coeffA(), f_conicSection.coeffB(), f_conicSection.coeffC(),
                                    f_conicSection.coeffD(), f_conicSection.coeffE(), f_conicSection.coeffF()
                                );
}

#ifdef VFC_ENABLE_QM_MATH
template <class ValueType>
inline vfc::only_qm::TEllipse<ValueType>::TEllipse(const ValueType & centerX, const ValueType & centerY, const ValueType & a, const ValueType & b, const TRadian<ValueType>& theta_rad) : // PRQA S 2180 # Technical debt L2 id=01bedbadb96f41e0423c-93e934d67d787250
    vfc::intern::TEllipseBase<ValueType>::TEllipseBase(centerX, centerY, a, b, theta_rad, vfc::only_qm::cos(theta_rad), vfc::only_qm::sin(theta_rad))
{
    static_assert(TIsFloating<ValueType>::value, "invalid arithmetic used for TEllipse::TEllipse<ValueType>");
}

/// returns perimeter point p(x,y) from given phi
template <class ValueType>
void    vfc::only_qm::TEllipse<ValueType>::evaluate_phi(const TRadian<ValueType>& phi, ValueType&x, ValueType& y) // PRQA S 4211 # Technical debt L4 id=01beddca94aa05f343ef-4080ebe781a18381
{
    static_assert(TIsFloating<ValueType>::value, "invalid arithmetic used for TEllipse::evaluate_phi");
    const ValueType xe = this->m_a * static_cast<ValueType>(vfc::only_qm::cos(phi));
    const ValueType ye = this->m_b * static_cast<ValueType>(vfc::only_qm::sin(phi));

    x = xe * this->m_ct - ye * this->m_st + this->m_xc;
    y = xe * this->m_st + ye * this->m_ct + this->m_yc;
}

template <class ValueType>
void    vfc::only_qm::TEllipse<ValueType>::set
(   const ValueType& centerX,
    const ValueType& centerY,
    const ValueType& a,
    const ValueType& b,
    const TRadian<ValueType>& theta_rad
)
{
    static_assert(TIsFloating<ValueType>::value, "invalid arithmetic used for TEllipse::set");
    this->setCenter(centerX, centerY);
    this->setA(a);
    this->setB(b);
    setTheta(theta_rad);
}

template <class ValueType>
void    vfc::only_qm::TEllipse<ValueType>::setTheta(const TRadian<ValueType>& theta_rad)
{
    static_assert(TIsFloating<ValueType>::value, "invalid arithmetic used for TEllipse::setTheta");
    this->m_theta_rad = theta_rad;
    this->m_ct = static_cast<ValueType>(vfc::only_qm::cos(theta_rad));
    this->m_st = static_cast<ValueType>(vfc::only_qm::sin(theta_rad));
}

template <class ValueType>
inline
bool    vfc::only_qm::calcEllipseFromGeneralConic(const TConicSection<ValueType>& f_conicSection, TEllipse<ValueType>& f_ellipse)
{
    static_assert(TIsFloating<ValueType>::value, "invalid arithmetic used for calcEllipseFromGeneralConic");
    ValueType           xc;
    ValueType           yc;
    ValueType           a;
    ValueType           b;
    TRadian<ValueType>  theta;

    if (true == vfc::only_qm::calcEllipseFromGeneralConic(f_conicSection.coeffA(), f_conicSection.coeffB(), f_conicSection.coeffC(),
        f_conicSection.coeffD(), f_conicSection.coeffE(), f_conicSection.coeffF(),
        xc, yc, a, b, theta))
    {
        f_ellipse.setCenter(xc, yc);
        f_ellipse.setA(a);
        f_ellipse.setB(b);
        f_ellipse.setTheta(theta);
        return true;
    }
    else
    {
        return false;
    }
}

template <class ValueType>
inline
void    vfc::only_qm::calcGeneralConicFromEllipse(const TEllipse<ValueType>& f_ellipse, TConicSection<ValueType>&   f_conicSection)
{
    static_assert(TIsFloating<ValueType>::value, "invalid arithmetic used for calcGeneralConicFromEllipse");
    vfc::only_qm::calcGeneralConicFromEllipse(f_ellipse.getCenterX(), f_ellipse.getCenterY(),
        f_ellipse.getA(), f_ellipse.getB(),
        f_ellipse.getTheta(),
        f_conicSection.coeffA(), f_conicSection.coeffB(), f_conicSection.coeffC(),
        f_conicSection.coeffD(), f_conicSection.coeffE(), f_conicSection.coeffF()
    );
}
#endif

#endif // VFC_CONICS_INL_INCLUDED
