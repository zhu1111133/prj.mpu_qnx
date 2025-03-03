/*!
 * \file
 *
 * \brief      Container for p2/p2Ext timing parameter
 *
 * \details    Container for p2/p2Ext timing parameter
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2014-2020 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_COREPLUGIN_ENGINE_DIA_SESSION_TIMING_PARAMETER_H_INCLUDED
#define DIA_COREPLUGIN_ENGINE_DIA_SESSION_TIMING_PARAMETER_H_INCLUDED

#include <dia_core.h>
#include <map>

namespace dia {

namespace engine {

/*!
 * \class      SessionTimingParameter
 *
 * \brief      container for p2/p2Ext timing parameter
 *
 * ISO14229 defines sessionParameterRecord as follows:
 * P2_Server_max:
 *    Default P2 Server_max timing supported by the
 *    server for the activated diagnostic session.
 *    Resolution: [1 ms], min. value: 0ms, max. value: 65535ms
 * P2*_Server_max:
 *    Enhanced (NRC 0x78) P2 Server_max supported
 *    by the server for the activated diagnostic
 *    session.
 *    Resolution: [10 ms], min. value: 0ms, max. value: 655350ms
 *
 *    HINT: P2ExtServerMax will configured and stored in [ms] here !
 */
class SessionTimingParameter
{
public:

   /*!
    * Constructor
    *
    * \param[in] p2ServerMax
    *            p2 timing in [ms], value range: 0-65535
    * \param[in] p2ExtServerMax
    *            extended p2 timing in [ms], value range: 0-655350
    *
    */
   SessionTimingParameter( uint16_t const p2ServerMax, uint32_t const p2ExtServerMax, uint16_t const p2ServerThreshold,
                           uint32_t const p2ExtServerThreshold )
   {
      setP2Value( p2ServerMax );
      setP2ExtValue( p2ExtServerMax );
      setP2ThresholdValue( p2ServerThreshold );
      setP2ExtThresholdValue( p2ExtServerThreshold );
   }

   /*!
    * Default constructor
    */
   SessionTimingParameter()
      : m_P2ServerMax( 0U ),
        m_P2ExtServerMax( 0U ),
        m_P2ServerThreshold( 0U ),
        m_P2ExtServerThreshold( 0U )
   {
   }

   //! Copy constructor
   SessionTimingParameter( const SessionTimingParameter& other )
      : m_P2ServerMax( other.m_P2ServerMax ),
        m_P2ExtServerMax( other.m_P2ExtServerMax ),
        m_P2ServerThreshold( other.m_P2ServerThreshold ),
        m_P2ExtServerThreshold( other.m_P2ExtServerThreshold )
   {
   }

   //! operator=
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

   //! operator==
   bool operator==( SessionTimingParameter const& rValue ) const
   {
      return ( m_P2ServerMax == rValue.m_P2ServerMax ) && ( m_P2ExtServerMax == rValue.m_P2ExtServerMax ) &&
             ( m_P2ServerThreshold == rValue.m_P2ServerThreshold ) && ( m_P2ExtServerThreshold == rValue.m_P2ExtServerThreshold );
   }

   //! operator !=
   bool operator!=( SessionTimingParameter const& rValue ) const
   {
      return !operator==( rValue );
   }

   //! getter for P2 timing value in [ms]
   //!
   //! \return P2 timing value in [ms]
   uint16_t getP2Value() const
   {
      return m_P2ServerMax;
   }

   //! Getter for P2 timing threshold value in [ms]
   //!
   //! \return P2 timing threshold value in [ms]
   uint16_t getP2ThresholdValueIn_ms() const
   {
      return m_P2ServerThreshold;
   }

   //! getter for P2Ext timing value in [ms]
   //!
   //! \return P2Ext timing value in [ms]
   uint32_t getP2ExtValueIn_ms() const
   {
      return m_P2ExtServerMax;
   }

   //! getter for P2Ext timing threshold value in [ms]
   //!
   //! \return P2Ext timing threshold value in [ms]
   uint32_t getP2ExtThresholdValueIn_ms() const
   {
      return m_P2ExtServerThreshold;
   }

   //! Getter for value in [10ms]
   //!
   //! \return P2Ext timing value in [10ms]
   uint32_t getP2ExtValueIn_10ms() const
   {
      return m_P2ExtServerMax / m_FactorP2Ext;
   }

   //! setter for P2 timing value in [ms], the complete range of uint16_t is valid
   //!
   //! \param[in] f_Value -- new value for m_P2ServerMax
   void setP2Value( uint16_t const f_Value )
   {
      m_P2ServerMax = f_Value;
   }

   //! setter for P2 timing threshold value in [ms], the complete range of uint16_t is valid
   //!
   //! \param[in] f_Value -- new value for m_P2ServerThreshold
   void setP2ThresholdValue( uint16_t const f_Value )
   {
      m_P2ServerThreshold = f_Value;
   }

   //! setter for P2Ext timing value
   //!
   //! \param[in] f_Value -- new value for m_P2ExtServerMax
   void setP2ExtValue( uint32_t const f_Value );

   //! setter for P2Ext timing threshold value
   //!
   //! \param[in] f_Value -- new value for m_P2ExtServerThreshold
   void setP2ExtThresholdValue( uint32_t const f_Value );

   //! Returns m_P2ServerMax subtracted by m_P2ServerThreshold. If the result would be negative, return 0.
   uint16_t getP2ValueReducedByThreshold() const;

   //! Returns m_P2ExtServerMax subtracted by m_P2ExtServerThreshold. If the result would be negative, return 0.
   uint32_t getP2ExtValueReducedByThreshold() const;

private:
   static constexpr uint32_t m_FactorP2Ext             = 10U;     //! divide by 10 for resolution [10ms]
   static constexpr uint32_t m_P2ExtServerMax_RangeMax = 655350U; //! Range is in [ms]

   uint16_t m_P2ServerMax;                                        //! p2 timing [ms]
   uint32_t m_P2ExtServerMax;                                     //! extended p2 timing [ms]
   uint16_t m_P2ServerThreshold;                                  //! p2 timing threshold [ms]
   uint32_t m_P2ExtServerThreshold;                               //! extended p2 timing threshold [ms]
};

typedef std::map<uint8_t, SessionTimingParameter> t_SessionTimingParameterMap;

} // namespace engine

} // namespace dia

#endif // DIA_COREPLUGIN_ENGINE_DIA_SESSION_TIMING_PARAMETER_H_INCLUDED
