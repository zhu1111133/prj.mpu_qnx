//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

#ifndef PHMECUCFGTRANSLATOR_HPP_INCLUDED
#define PHMECUCFGTRANSLATOR_HPP_INCLUDED

#include <ara/core/string.h>

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace factory
{

/// @brief Translator of PHM configuration reading for EcuCfg AR20-11 format
/// @details A helper class providing utility methods of performing common conversions on
///          the read configuration parameters.
class PhmEcuCfgTranslator
{
public:
    /// No constructor
    /// No constructor is required for the class as it provides only static methods
    PhmEcuCfgTranslator() = delete;

    /// Copy and Move operations on the class objects are not intended, hence not supported
    PhmEcuCfgTranslator(const PhmEcuCfgTranslator&) = delete;
    PhmEcuCfgTranslator& operator=(const PhmEcuCfgTranslator&) = delete;
    PhmEcuCfgTranslator(PhmEcuCfgTranslator&&) = delete;
    PhmEcuCfgTranslator& operator=(PhmEcuCfgTranslator&&) = delete;

    // Default destructor
    virtual ~PhmEcuCfgTranslator() = default;

    /// Converts the given ECUCFG instance reference context key to a ara::com instance specifier path string.
    /// @note During conversion it is checked that the context key starts and ends with a "dollar" and has at least
    ///       2 characters. If the check fails the method call is not successful.
    /// @param [in] f_iRefContextKey_p  ECUCFG context key of a instance reference. Null or a 0-terminated C-string.
    /// @param [out] f_returnInstanceSpecifierString_r  Converted instance specifier stringified path. Must be
    ///                                                 an empty string.
    /// @return bool  Indication if the conversion was successfull or not (true: successful and output contains
    ///               at least one character, false: otherwise)
    static bool toComInstanceSpecifier(const char* const f_iRefContextKey_p,
                                       ara::core::String& f_returnInstanceSpecifierString_r);
};

}  // namespace factory
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
