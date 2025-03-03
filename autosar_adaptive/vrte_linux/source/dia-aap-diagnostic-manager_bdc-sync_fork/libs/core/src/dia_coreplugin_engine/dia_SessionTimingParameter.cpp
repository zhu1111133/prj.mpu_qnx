/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2014-2016 Robert Bosch GmbH. All rights reserved.
 */

#include <dia_core.h>
#include "dia_defsUds.h"
#include "dia_EngineServer.h"
#include "dia_EngineServerConfiguration.h"
#include "dia_ServiceAccessInfo.h"
#include "dia_LookupKey.h"
#include "dia_Session.h"
#include "dia_MessageBuffer.h"

#include <dia_security.h>
#include "dia_SessionTimingParameter.h"

namespace dia {

namespace engine {

/**
 * setter for P2Ext timing value
 *
 * Checks automatically the value range of p2Ext.
 * In case of invalid input values the stored values for p2Ext
 * will be corrected and a warning trace will be given out.
 *
 **/
void SessionTimingParameter::setP2ExtValue( const uint32_t value )
{
   if( value <= m_P2ExtServerMax_RangeMax )
   {
      m_P2ExtServerMax = value;
   }
   else
   {
      m_P2ExtServerMax = m_P2ExtServerMax_RangeMax;
      DIA_TR_WRN( "invalid value for p2Ext (%d), will be limited to max allowed value (%d)", value, m_P2ExtServerMax );
   }
}

/**
 * setter for P2Ext timing threshold value
 *
 * Checks automatically the value range of p2Ext.
 * In case of invalid input values the stored values for p2Ext
 * will be corrected and a warning trace will be given out.
 * Works similar to setP2ExtValue and uses the same Range constant.
 *
 **/
void SessionTimingParameter::setP2ExtThresholdValue( const uint32_t value )
{
   if( value <= m_P2ExtServerMax_RangeMax )
   {
      m_P2ExtServerThreshold = value;
   }
   else
   {
      m_P2ExtServerThreshold = m_P2ExtServerMax_RangeMax;
      DIA_TR_WRN( "invalid value for p2ExtThreshold (%d), will be limited to max allowed value (%d)", value, m_P2ExtServerThreshold );
   }
}

//! Returns m_P2ServerMax subtracted by m_P2ServerThreshold. If the result would be negative, return 0.
uint16_t SessionTimingParameter::getP2ValueReducedByThreshold() const
{
   uint16_t returnValue = 0U;

   if( m_P2ServerThreshold <= m_P2ServerMax )
   {
      returnValue = static_cast<uint16_t>( m_P2ServerMax - m_P2ServerThreshold );
   }
   else
   {
      DIA_TR_ERR( "invalid combination of P2ServerMax(%d) and P2ServerThreshold(%d)", m_P2ServerMax, m_P2ServerThreshold );
   }

   return returnValue;
}

//! Returns m_P2ExtServerMax subtracted by m_P2ExtServerThreshold. If the result would be negative, return 0.
uint32_t SessionTimingParameter::getP2ExtValueReducedByThreshold() const
{
   uint32_t returnValue = 0U;

   if( m_P2ExtServerThreshold <= m_P2ExtServerMax )
   {
      returnValue = m_P2ExtServerMax - m_P2ExtServerThreshold;
   }
   else
   {
      DIA_TR_ERR( "invalid combination of P2ExtServerMax(%u) and P2ExtServerThreshold(%u)", m_P2ExtServerMax, m_P2ExtServerThreshold );
   }

   return returnValue;
}

} // namespace engine

} // namespace dia
