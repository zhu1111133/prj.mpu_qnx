/*!
 * \file
 *
 * \brief      DEM Actions Interface
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base
 *
 * \copyright  (c) 2018-2019 Robert Bosch GmbH. All rights reserved.
 */

#ifndef __INCLUDED_IDEM_ACTIONS__
#define __INCLUDED_IDEM_ACTIONS__

namespace dia {

namespace dem {

/// @brief IActions class
/// @version IActions_MAJOR_1
/// @version IActions_MINOR_0
class IActions
{
public:
   virtual void clear()                                               = 0;
   virtual void clearAging( bool f_resetBitTestFailedSinceLastClear ) = 0;
   virtual void pass()                                                = 0;
   virtual void fail()                                                = 0;
   virtual void confirm()                                             = 0;

   virtual void resettestfail()                      = 0;
   virtual tDiaResult operationCycleStart()          = 0;
   virtual tDiaResult operationCycleEnd( UID f_uid ) = 0;
};

}

}

#endif // __INCLUDED_IDEM_ACTIONS__
