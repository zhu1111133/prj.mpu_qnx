/// @copyright Copyright (C) 2020 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
///
/// @file
/// @brief Force-include file to be used in SCA runs.

#ifndef RB_VFC_FORCEINCLUDE_SCA_HPP_INCLUDED
#define RB_VFC_FORCEINCLUDE_SCA_HPP_INCLUDED

/// Force-include file for static code analysis (SCA).
/// Not meant to be used by `#include`! Not a real variation point!
///
/// Here definitions can be made which are common to all 'translated' files, just like they would be done on the command
/// line by the build system. This file will be included in every translation unit just like an `#include` in the very
/// first line would do.
///
/// In Perforce Helix the corresponding option is '-forceinclude', @see
/// file:///C:/TCC/Tools/helix_qac/2020.1_WIN64/components/qacpp-4.6.0/doc-en_US/doc/component_manual/html/AppxB/ForceInclude.html
///
/// Split this file if in future a forceinclude is also used by another tool than Helix.


/// The central flag!
#define RB_BUILD_SCA()          true

/// The flag indicating Perforce Helix.
#define RB_BUILD_SCA_HELIX()    true

#endif // RB_VFC_FORCEINCLUDE_SCA_HPP_INCLUDED
