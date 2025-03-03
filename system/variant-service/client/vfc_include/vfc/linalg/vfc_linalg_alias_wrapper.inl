/// @copyright (C) 2006-2022 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
/// @file

#ifndef VFC_LINALG_ALIAS_WRAPPER_INL_INCLUDED
#define VFC_LINALG_ALIAS_WRAPPER_INL_INCLUDED

#include <functional>

namespace vfc
{   // namespace vfc opened

    namespace linalg
    {   // namespace linalg opened

        //-------------------------------------------------------------------------
        // conditional doxygen documentation
        /// @cond VFC_DOXY_INTERN
        //-------------------------------------------------------------------------

        namespace intern
        {   // namespace intern opened

            template<class ExpressionType>
            class TAliasWrapper
            {
            public:
                // qacpp-2203-R1: Implicit conversion intended.
                TAliasWrapper(ExpressionType& f_expr_r) : m_expr(f_expr_r) { } // PRQA S 2203 # R1

                TAliasWrapper(const TAliasWrapper& f_other) = default;

                ~TAliasWrapper() = default;

                template<class OtherExpressionType>
                ExpressionType& operator=(const OtherExpressionType& f_expr_r) // PRQA S 2074 # Technical debt L2 id=00c1f3b546a281374093-08e9575d97900ed1
                {
                    m_expr.assign(f_expr_r);
                    return m_expr; // PRQA S 4024 # Technical debt L2 id=00c1f47a6d324dd548b0-16335c12d207bc87
                }

                template<class OtherExpressionType>
                ExpressionType& operator+=(const OtherExpressionType& f_expr_r) // PRQA S 2074 # Technical debt L2 id=00c17930df00edfd401c-8ff8fa5028c6f2a8
                {
                    m_expr.opassign(f_expr_r, stlalias::plus<typename OtherExpressionType::value_type>());
                    return m_expr; // PRQA S 4024 # Technical debt L2 id=00c164e2722a04ac4d8b-16335c12d207bc87
                }

                template<class OtherExpressionType>
                ExpressionType& operator-=(const OtherExpressionType& f_expr_r) // PRQA S 2074 # Technical debt L2 id=00c12696bebb990e4524-605479e6d79d0780
                {
                    m_expr.opassign(f_expr_r, stlalias::minus<typename OtherExpressionType::value_type>());
                    return m_expr; // PRQA S 4024 # Technical debt L2 id=00c15995ac31d251472d-16335c12d207bc87
                }

                template<class OtherValueType>
                ExpressionType& operator*=(const OtherValueType& f_value_r) // PRQA S 2074 # Technical debt L2 id=00c19f61c4bdd95e49b3-c46bda4aeb308dd3 // PRQA S 4211 # Technical debt L4 id=00ddc161214ac1904a4e-34525805f67e1195
                {
                    m_expr.unaryOpassign(f_value_r, stlalias::multiplies<OtherValueType>());
                    return m_expr; // PRQA S 4024 # Technical debt L2 id=00c150e0cfbb67d442a1-16335c12d207bc87
                }

                template<class OtherValueType>
                ExpressionType& operator/=(const OtherValueType& f_value_r) // PRQA S 2074 # Technical debt L2 id=00c11b6e4eb684964183-8f633551345de6fd // PRQA S 4211 # Technical debt L4 id=00dd141ff3db47de4843-852dfcb84da8781c
                {
                    m_expr.unaryOpassign(f_value_r, stlalias::divides<OtherValueType>());
                    return m_expr; // PRQA S 4024 # Technical debt L2 id=00c11362492f0a7744bf-16335c12d207bc87
                }
            private:
                ExpressionType&           m_expr;

                /// No assignment operator.
                TAliasWrapper& operator=(const TAliasWrapper&) = delete;
            };

        }   // namespace intern closed

        //-------------------------------------------------------------------------
        /// @endcond
        // of VFC_DOXY_INTERN
        //-------------------------------------------------------------------------

    }   // namespace linalg closed

}   // namespace vfc closed

template<class ExpressionType>
vfc::linalg::intern::TAliasWrapper<ExpressionType>
vfc::linalg::alias(ExpressionType& f_expr_r)
{
    return intern::TAliasWrapper<ExpressionType>(f_expr_r);
}

#endif // VFC_LINALG_ALIAS_WRAPPER_INL_INCLUDED
