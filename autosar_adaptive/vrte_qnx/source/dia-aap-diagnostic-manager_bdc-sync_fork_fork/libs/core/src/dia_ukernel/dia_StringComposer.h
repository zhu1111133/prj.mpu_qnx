/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2015-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_STRING_COMPOSER_H_INCLUDED
#define DIA_UCORE_STRING_COMPOSER_H_INCLUDED
// project headers
#include <dia_core.h>

// 3rd library headers

// C++ standard library headers
#include <string>


namespace dia {

namespace ukernel {

class StringComposer
{
   DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR( StringComposer );

public:
   std::string composeStlStringV( const char* f_format_p, va_list f_argumentList );

   //! class destructor
   virtual ~StringComposer() = default;

   //! compose a string a la
   virtual const char* composeStringV( const char* f_format_p, va_list f_argumentList );

protected:
   //! default constructor
   StringComposer() = default;

   static constexpr int32_t mDIA_C_STRING_COMPOSER_MAX_STRING_SIZE { 512 };
   char* trimString( const char* f_strBuffer, uint16_t f_strLength ) const;
};

StringComposer* getInstanceOfStringComposer();
void releaseInstanceOfStringComposer();

using t_StringComposerFunctionPointer = StringComposer * ( * ) ();

extern t_StringComposerFunctionPointer g_getInstanceOfStringComposerFP;
extern t_voidFP                        g_releaseInstanceOfStringComposerFP;

void dia_setStringComposerFunctionPointers
(
   t_StringComposerFunctionPointer getInstanceOfStringComposer,
   t_voidFP                        releaseInstanceOfStringComposer
);

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_STRING_COMPOSER_H_INCLUDED
