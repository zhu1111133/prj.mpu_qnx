/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base_UT
 *
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_MOCK_DEM_MESSAGE_H_INCLUDED
#define DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_MOCK_DEM_MESSAGE_H_INCLUDED

// C++ standard library headers
#include <stdint.h>

// 3rd library headers

// project headers


namespace dia {

namespace dem {

//! Base class for all events used in the diag session state machines
class MockDemMessage
   : public Message
{
public:
   //! ctor without argument, needed in the main thread loop to allocate memory for a generic event
   MockDemMessage() = delete;

   MockDemMessage( std::string const& f_Name )
      : Message( f_Name )
   {
   }

   //! ctor with event id and pointer to event parameter data
   MockDemMessage( std::string const& f_Name, std::shared_ptr<ukernel::Functor> /*f_pFunctor*/, intptr_t /*cookie*/ = 0 /*nullptr*/ )
      : Message( f_Name )
   {
   }

   //! destructor
   ~MockDemMessage() override
   {
   }

   //Mock methods
   MOCK_METHOD0( getCookie, intptr_t() );
   MOCK_METHOD0( hasFunctor, bool() );
   MOCK_METHOD0( execute, tDiaResult() );
};

} // namespace dem

} // namespace dia

#endif // DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_MOCK_DEM_MESSAGE_H_INCLUDED
