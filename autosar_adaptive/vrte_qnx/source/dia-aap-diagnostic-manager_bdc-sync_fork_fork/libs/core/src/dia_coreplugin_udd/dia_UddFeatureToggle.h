/*!
 * \file
 *
 * \brief      Feature Toggle class -- To enable/disable different Features
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_udd
 *
 * \copyright  (c) 2020 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_UDD_FEATURE_TOGGLE_H_INCLUDED
#define DIA_COREPLUGIN_UDD_FEATURE_TOGGLE_H_INCLUDED

namespace dia {

namespace udd {

//! This class encapsulate all Feature Toggle (Flags)
//!
//! - "#if feaature_1" (notice the typo in 'feaature') would just exclude some code silentely
//! - but "if (FeatureToggle::feaature_1)" (same typo) produces a compile error, which is better
class FeatureToggle
{
public:
// mrd6hi: All these if define will be moved into configuration file later!
};

} // namespace udd

} // namespace dia

#endif // DIA_COREPLUGIN_UDD_FEATURE_TOGGLE_H_INCLUDED
