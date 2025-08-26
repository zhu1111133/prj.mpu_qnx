/*!
 * \file
 *
 * \brief      utilities for unit-testing
 *
 * \details    -
 *
 * \component  Diagnosis
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_UTESTS_MOCKS_DIA_UT_HELPERS_H_INCLUDED
#define DIA_UCORE_UTESTS_MOCKS_DIA_UT_HELPERS_H_INCLUDED

#include <vector>
#include <dia_utilities.h>

namespace dia {

namespace ukernel {

namespace ut {

namespace {

static dia::ukernel::LogContextID gLogCtxtID { dia::ukernel::Logger::getTraceContext("ukernel") };

}

// ----------------------------------------------------------------------------------------------------------------- //

//! check if uint8-vectors are equal in print content side by side to ease comparing in case of errors
//! Therefore, we walk through the complete vector (!NO early exit is wanted!)
template<typename T>
inline bool checkVectors( std::vector<T> const& f_UdsExpect, std::vector<T> const& f_UdsActual )
{
   DIA_TR_SCOPE_CTXT(gLogCtxtID);

   bool retCode { true };

   DIA_TR_CTXT_INF( gLogCtxtID, "     Expect Actual \n" );
   DIA_TRACE_CTXT( TR_LEVEL_INF, gLogCtxtID, "size %4u %4u", static_cast<uint32_t>( f_UdsExpect.size() ), static_cast<uint32_t>( f_UdsActual.size() ) );

   if( f_UdsExpect.size() != f_UdsActual.size() )
   {
      retCode = false;
      DIA_TRACE_CTXT( TR_LEVEL_INF, gLogCtxtID, "   !" );
   }
   DIA_TRACE_CTXT( TR_LEVEL_INF, gLogCtxtID, "\n" );

   size_t numBytes { ( f_UdsExpect.size() > f_UdsActual.size() ) ?  f_UdsExpect.size() : f_UdsActual.size() };

   for( size_t i { 0U }; i < numBytes; ++i )
   {
      if( ( f_UdsExpect.size() > i ) && ( f_UdsActual.size() > i ) )
      {
         DIA_TRACE_CTXT( TR_LEVEL_INF, gLogCtxtID, "[%3u]   %0*x    %0*x",
                     static_cast<uint32_t>( i ),
                     2U * sizeof( T ),
                     f_UdsExpect[i],
                     2U * sizeof( T ),
                     f_UdsActual[i] );

         if( f_UdsExpect[i] != f_UdsActual[i] )
         {
            DIA_TRACE_CTXT( TR_LEVEL_INF, gLogCtxtID, "   !" );
            retCode = false;
         }
      }
      else if( f_UdsExpect.size() > i )
      {
         DIA_TRACE_CTXT( TR_LEVEL_INF, gLogCtxtID, "[%3u]   %0*x    nil",
                     static_cast<uint32_t>( i ),
                     2U * sizeof( T ),
                     f_UdsExpect[i] );
      }
      else
      {
         DIA_TRACE_CTXT( TR_LEVEL_INF, gLogCtxtID, "[%3u]   nil  %0*x",
                     static_cast<uint32_t>( i ),
                     2U * sizeof( T ),
                     f_UdsActual[i] );
      }
      DIA_TRACE_CTXT( TR_LEVEL_INF, gLogCtxtID, "\n" );
   }

   return retCode;
}

// ----------------------------------------------------------------------------------------------------------------- //

inline void setRawData( std::vector<uint8_t>& f_rawData, size_t f_len )
{
   f_rawData.clear();
   f_rawData.reserve( f_len );

   for( size_t i { 0U }; i < f_len; ++i )
   {
      f_rawData.push_back( static_cast<uint8_t>( i ) );
   }
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace ut

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_UTESTS_MOCKS_DIA_UT_HELPERS_H_INCLUDED
