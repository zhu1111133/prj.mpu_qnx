/*!
 * \file
 *
 * \brief      Wrapper to access specific UDS messages
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */
#ifndef _DIA_PLUGIN_ENGINE_UDS_MESSAGE_WRAPPER_H_
#define _DIA_PLUGIN_ENGINE_UDS_MESSAGE_WRAPPER_H_

#include <dia_MessageBuffer.h>
#include <dia_error.h>
#include <dia_defsUds.h>

namespace dia {

namespace engine {

class UdsWrapper
{
public:
   UdsWrapper( MessageBuffer const& msgBuffer )
      : m_MsgBuffer( msgBuffer )
   {
   }

   virtual ~UdsWrapper()
   {
   }

   virtual bool bIsCorrectServiceId() const = 0;

   virtual bool bIsSubfunctionAvailable() const
   {
      return false; // default
   }

protected:
   MessageBuffer const& m_MsgBuffer;
};

class UdsWrapperReadDtcInformation
   : public UdsWrapper
{
public:
   UdsWrapperReadDtcInformation( MessageBuffer const& msgBuffer )
      : UdsWrapper( msgBuffer )
   {
   }

   ~UdsWrapperReadDtcInformation() override
   {
   }

   bool bIsCorrectServiceId() const override
   {
      return( defsUds::DIA_C_U8_UDS_SID_READ_DTC_INFO == m_MsgBuffer.u8GetServiceId() );
   }

   bool bIsSubfunctionAvailable() const override
   {
      return( m_MsgBuffer.u32GetDataLength() >= 2U );
   }

   tDiaResult getMemSelectionValue( uint8_t& f_memSelection, bool& f_isNecessary ) const;
};

class UdsWrapperClearDtcInformation
   : public UdsWrapper
{
public:
   UdsWrapperClearDtcInformation( MessageBuffer const& msgBuffer )
      : UdsWrapper( msgBuffer )
   {
   }

   ~UdsWrapperClearDtcInformation() override
   {
   }

   bool bIsCorrectServiceId() const override
   {
      return( defsUds::DIA_C_U8_UDS_SID_CLEAR_DIAG_INFO == m_MsgBuffer.u8GetServiceId() );
   }

   tDiaResult getMemSelectionValue( uint8_t& f_memSelection, bool& f_available ) const;
};

class UdsWrapperRoutineControl
   : public UdsWrapper
{
public:
   UdsWrapperRoutineControl( MessageBuffer const& msgBuffer )
      : UdsWrapper( msgBuffer )
   {
   }

   ~UdsWrapperRoutineControl() override
   {
   }

   bool bIsCorrectServiceId() const override
   {
      return( defsUds::DIA_C_U8_UDS_SID_ROUTINE_CONTROL == m_MsgBuffer.u8GetServiceId() );
   }

   bool bIsSubfunctionAvailable() const override
   {
      return( m_MsgBuffer.u32GetDataLength() >= 2U );
   }

   tDiaResult getRoutineIdentifier( uint8_t& msb, uint8_t& lsb ) const;
};

class UdsWrapperDataByIdentifier
   : public UdsWrapper
{
public:
   UdsWrapperDataByIdentifier( MessageBuffer const& msgBuffer )
      : UdsWrapper( msgBuffer )
   {
   }

   ~UdsWrapperDataByIdentifier() override
   {
   }

   virtual tDiaResult getDataIdentifiers( std::vector<uint16_t>& ) const
   {
      return DIA_SUCCESS;
   }
};


class UdsWrapperReadDataByIdentifier
   : public UdsWrapperDataByIdentifier
{
public:
   UdsWrapperReadDataByIdentifier( MessageBuffer const& msgBuffer )
      : UdsWrapperDataByIdentifier( msgBuffer )
   {
   }

   ~UdsWrapperReadDataByIdentifier() override
   {
   }

   bool bIsCorrectServiceId() const override
   {
      return( defsUds::DIA_C_U8_UDS_SID_READ_DATA_BY_IDENTIFIER == m_MsgBuffer.u8GetServiceId() );
   }

    tDiaResult getDataIdentifiers( std::vector<uint16_t>& dataIDs ) const override;
};

class UdsWrapperWriteDataByIdentifier
   : public UdsWrapperDataByIdentifier
{
public:
   UdsWrapperWriteDataByIdentifier( MessageBuffer const& msgBuffer )
      : UdsWrapperDataByIdentifier( msgBuffer )
   {
   }

   ~UdsWrapperWriteDataByIdentifier() override
   {
   }

   bool bIsCorrectServiceId() const override
   {
      return( defsUds::DIA_C_U8_UDS_SID_WRITE_DATA_BY_IDENTIFIER == m_MsgBuffer.u8GetServiceId() );
   }

   tDiaResult getDataIdentifiers( std::vector<uint16_t>& dataIDs ) const override;
};

} // namespace engine

} // namespace dia
#endif // _DIA_PLUGIN_ENGINE_UDS_MESSAGE_WRAPPER_H_
