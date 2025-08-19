//! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_DIA_ENGINECONFIG_UT_MOCKS_DIA_SESSIONTIMINGPARAMETER_H_INCLUDED
#define TESTS_VRTE_UT_DIA_ENGINECONFIG_UT_MOCKS_DIA_SESSIONTIMINGPARAMETER_H_INCLUDED

#include <dia_core.h>
#include <map>

namespace dia {

namespace engine {

class SessionTimingParameter
{
public:
   SessionTimingParameter( uint16_t const p2ServerMax, uint32_t const p2ExtServerMax, uint16_t const p2ServerThreshold,
                           uint32_t const p2ExtServerThreshold )
   {
      setP2Value( p2ServerMax );
      setP2ExtValue( p2ExtServerMax );
      setP2ThresholdValue( p2ServerThreshold );
      setP2ExtThresholdValue( p2ExtServerThreshold );
   }

   SessionTimingParameter()
      : m_P2ServerMax( 0U ),
        m_P2ExtServerMax( 0U ),
        m_P2ServerThreshold( 0U ),
        m_P2ExtServerThreshold( 0U )
   {
   }

   SessionTimingParameter& operator=( SessionTimingParameter const& rValue )
   {
      if( this != &rValue )
      {
         m_P2ServerMax          = rValue.m_P2ServerMax;
         m_P2ExtServerMax       = rValue.m_P2ExtServerMax;
         m_P2ServerThreshold    = rValue.m_P2ServerThreshold;
         m_P2ExtServerThreshold = rValue.m_P2ExtServerThreshold;
      }

      return *this;
   }

   bool operator==( SessionTimingParameter const& rValue ) const
   {
      return ( m_P2ServerMax == rValue.m_P2ServerMax ) && ( m_P2ExtServerMax == rValue.m_P2ExtServerMax ) &&
             ( m_P2ServerThreshold == rValue.m_P2ServerThreshold ) && ( m_P2ExtServerThreshold == rValue.m_P2ExtServerThreshold );
   }

   bool operator!=( SessionTimingParameter const& rValue ) const
   {
      return !operator==( rValue );
   }

   uint16_t getP2Value() const
   {
      return m_P2ServerMax;
   }

   uint16_t getP2ThresholdValueIn_ms() const
   {
      return m_P2ServerThreshold;
   }

   uint32_t getP2ExtValueIn_ms() const
   {
      return m_P2ExtServerMax;
   }

   uint32_t getP2ExtThresholdValueIn_ms() const
   {
      return m_P2ExtServerThreshold;
   }

   void setP2Value( uint16_t const f_Value )
   {
      m_P2ServerMax = f_Value;
   }

   void setP2ThresholdValue( uint16_t const f_Value )
   {
      m_P2ServerThreshold = f_Value;
   }

   void setP2ExtValue( uint32_t const f_Value )
   {
      m_P2ExtServerMax = f_Value;
   }

   void setP2ExtThresholdValue( uint32_t const f_Value )
   {
      m_P2ExtServerThreshold = f_Value;
   }

   uint16_t m_P2ServerMax;          //! p2 timing [ms]
   uint32_t m_P2ExtServerMax;       //! extended p2 timing [ms]
   uint16_t m_P2ServerThreshold;    //! p2 timing threshold [ms]
   uint32_t m_P2ExtServerThreshold; //! extended p2 timing threshold [ms]
};

typedef std::map<uint8_t, SessionTimingParameter> t_SessionTimingParameterMap;

} // namespace engine

} // namespace dia

#endif // TESTS_VRTE_UT_DIA_ENGINECONFIG_UT_MOCKS_DIA_SESSIONTIMINGPARAMETER_H_INCLUDED
