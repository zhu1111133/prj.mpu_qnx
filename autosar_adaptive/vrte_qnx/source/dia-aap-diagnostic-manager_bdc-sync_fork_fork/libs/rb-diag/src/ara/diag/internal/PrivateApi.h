/**
 * \file
 *
 * \brief      Marks APIs for internal use with a variant of the Passkey idiom.
 *
 * This file should never be included in header files, only cpps.
 * Use forward declarations there instead.
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */

#ifndef LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_PRIVATEAPI_H
#define LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_PRIVATEAPI_H

namespace ara {

namespace diag {

namespace internal {

/// Passkey class to protect access to private APIs.
///
/// This is a variation of the normal Passkey idiom which would enforce the
/// protection by explicitly mentioning the class or method that is allowed to
/// get a key and making them a friend. Because of the coding rules, usage of
/// the friend keyword is not allowed and we instead use the fact that this
/// class definition is not exported via any public header file.
class PrivateApi final
{
public:
   PrivateApi() = default;

   ~PrivateApi() = default;

   PrivateApi( const PrivateApi& ) = delete;

   PrivateApi& operator=( const PrivateApi& ) = delete;

   PrivateApi( PrivateApi&& ) = delete;

   PrivateApi& operator=( PrivateApi&& ) = delete;
};

/// Eases the use of the PrivateApi token.
constexpr static PrivateApi s_privateApi {};

} // namespace internal

} // namespace diag

} // namespace ara

#endif // LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_PRIVATEAPI_H
