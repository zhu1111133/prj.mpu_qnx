/*!
 * \file
 *
 * \brief      single entrypoint to the Unified Diagnosis Driver framework
 *
 * \details    single entrypoint to the Unified Diagnosis Driver framework
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_udd
 *
 * \copyright  (c) 2011-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_UDD_UDD_DRIVER_FACADE_H_INCLUDED
#define DIA_COREPLUGIN_UDD_UDD_DRIVER_FACADE_H_INCLUDED

#include <dia_core.h>
#include "udd.h"

namespace dia {

namespace udd {

class CommChannel;

class DriverFacade
{
   DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR( DriverFacade );

public:
   //! assign a certain channel to the facade
   //!
   //! \param[in] f_UID     -- UID to identify channel
   //! \param[in] f_Channel -- Channel which will be added to Repo
   //!
   virtual tDiaResult addCommChannel( UID f_UID, CommChannel& f_Channel );

   //! query for a certain channel registered for a given UID
   //!
   //! \param[in] f_UID       -- UID to identify channel
   //! \param[out] f_pChannel -- Channel mapped to a given UID
   virtual tDiaResult queryCommChannel( UID f_UID, CommChannel** f_pChannel );

protected:
   //! default constructor
   DriverFacade();

   //! destructor
   virtual ~DriverFacade();

private:
   //! repository of available communication channels
   std::map<UID, CommChannel*> mChannelRep;
};

DriverFacade* getInstanceOfFacadeUDD();
void releaseInstanceOfFacadeUDD();

using t_DriverFacadeFP = DriverFacade * ( * ) ();
using t_voidFP         = void ( * ) ();
extern t_DriverFacadeFP g_getInstanceOfFacadeUDDFP;
extern t_voidFP         g_releaseInstanceOfFacadeUDDFP;
extern void setDriverFacadeFunctionPointers( t_DriverFacadeFP getInstanceOfFacadeUDD, t_voidFP releaseInstanceOfFacadeUDD );

} // namespace udd

} // namespace dia

#endif // DIA_COREPLUGIN_UDD_UDD_DRIVER_FACADE_H_INCLUDED
