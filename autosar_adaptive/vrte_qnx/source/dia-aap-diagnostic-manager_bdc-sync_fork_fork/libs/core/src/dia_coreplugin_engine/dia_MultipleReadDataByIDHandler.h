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
 * \copyright  (c) 2015-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_ENGINE_DIA_MULTIPLE_READ_DATA_BY_ID_HANDLER_H_INCLUDED
#define DIA_PLUGIN_ENGINE_DIA_MULTIPLE_READ_DATA_BY_ID_HANDLER_H_INCLUDED

// C++ standard library headers
#include <memory>
#include <vector>

// project headers
#include <dia_core.h>
#include <dia_MicroCore.h>
#include <dia_Factory.h>
#include <dia_Message.h>
#include <dia_MessageHandler.h>
#include <dia_MultipleReadFSM.h>
#include <dia_ITimerListener.h>
#include <dia_Lock.h>


namespace dia {

namespace engine {

class EngineUds;
constexpr uint32_t DIA_C_U32_MULTIPLE_DID_READ_TIMEOUT = 15000U;  //!< Timeout value for Read multiple DIDs
constexpr uint16_t DIA_C_U16_MAX_DID_TO_READ_DEFAULT   = 0xFFFFU; //!< Default value of Max no of DID to read

class MessageBuffer;

class MultipleReadDataByIDHandler
   : public ukernel::MessageHandler,
     public dia_MultipleReadFSM::FsmBehaviour,
     public ukernel::ITimerListener
{
   DECL_DEPRECATED_COPYCONSTRUCTOR_AND_ASSIGNMENTOPERATOR( MultipleReadDataByIDHandler );

public:
   struct DIDWorkItem
   {
      DIDWorkItem( uint16_t f_Did, bool f_IsInternal = true, bool f_IsValidationSuppressed = true );

      uint16_t             m_DID;
      std::vector<uint8_t> m_Response;
      bool                 m_isInternal { false };
      bool                 m_isValidationSuppressed { false };
   };

   //! class constructor
   MultipleReadDataByIDHandler();

   MultipleReadDataByIDHandler( uint32_t f_ProcessingTimeout );

   //! class constructor with next hanndler passed
   MultipleReadDataByIDHandler( std::shared_ptr<ukernel::MessageHandler> f_NextHandler );

   //! class destructor
   ~MultipleReadDataByIDHandler() override;

   //! list of work items (DIDs) to be processed
   std::list<DIDWorkItem*> const& getWorkItems() const
   {
      return m_WorkItems;
   }

   //! list of processed work items containing the work item response
   std::list<DIDWorkItem*> const& getProcessedWorkItems() const
   {
      return m_ProcessedWorkItems;
   }

   //! method to be implemented by concrete handlers for processing incoming messages. Return value of DIA_SUCCESS indicates that the message was handled within the chain of handlers
   tDiaResult handleMessage( std::shared_ptr<ukernel::Message> f_msg_sp ) override;
   tDiaResult handleSingleDIDMessage( std::shared_ptr<ukernel::Message> f_msg_sp );

   //! \brief Cancel processing message
   //!
   //! \details Cancel processing message
   //!
   //! \return Result of processing cancel
   //! \retval DIA_SUCCESS indicates that the cancellation was processed
   //! \retval DIA_E_NOT_AVAILABLE indicates that the cancellation was not processed
   tDiaResult cancelMessage( uint16_t const f_msgIdentifier ) override;

   //! overloaded method from class dia_ITimerListener
   void vOnTimerElapsed( ukernel::TimerID f_Id ) override;

   //! callback method used by DID read service handlers
   // static void onDIDResponse ( const uint8_t au8MsgBuffer[], uint16_t u16Length, tCookieType cookie );
   static void onDIDResponse( engine::MessageBuffer const* const f_pMsgBuffer );

   //! Give the name of the method which shall be used during response handling. We will check if the method exists
   //! before we assign it. Therefore, the method needs to be registered to the uCore first!
   //!
   //! \param[in] f_Name -- Name of the registered method which shall be used.
   //!
   //! \return DIA_SUCCESS           -- if method with f_Name is available
   //!         DIA_FAILED            -- if method with f_Name do not exists
   //!         DIA_E_INVALID_POINTER -- if uCore is not available
   tDiaResult setCustomResponseMethod( std::string f_Name );

protected:
   //! setup method for the application
   tDiaResult setup();

   //! shutdown method for the application
   tDiaResult tearDown();

   //! returns the currently processing tester address
   uint16_t getActiveTesterAddress() const;

   void clearWorkItems();
   void clearProcessedWorkItems();

   // FSM actions

   //! \brief Canel processing
   //!
   //! \param[in] pArg - void pointer
   //!
   //! \details Cancel processing
   void vFsmCancelProcessing( void* pArg ) override;
   void vFsmEvaluateResponse( void* pArg ) override;
   void vFsmPrepareProcessing( void* pArg ) override;
   void vFsmProcessDID( void* pArg ) override;
   void vFsmReset( void* pArg ) override;
   void vFsmSendResponse( void* pArg ) override;
   void vFsmSetErrCode_Timeout( void* pArg ) override;
   void vFsmSetNextDID( void* pArg ) override;
   void vFsmStartProcessingTimer( void* pArg ) override;
   void vFsmStopProcessingTimer( void* pArg ) override;

   // FSM guards
   bool bIsProcessingComplete( void* pArg ) override;

   //! initialize the UDS engine
   void initializeEngineUds();

protected:
   ukernel::Lock*                    m_pSyncObj { nullptr };                                      //!< synchronization object used to synchronize concurrent access from multiple threads
   bool                              m_isSetupDone { false };                                     //!< Shall be set after setup is done correctly
   dia_MultipleReadFSM::Fsm*         m_pFSM { nullptr };                                          //!< pointer to generated state machine
   ukernel::Timer                    m_Timer;                                                     //!< timer used when rolling out a system setting
   uint32_t                          m_ProcessingTimeout { DIA_C_U32_MULTIPLE_DID_READ_TIMEOUT }; //!< processing timeout value
   tDiaResult                        m_ErrorCode { DIA_SUCCESS };                                 //!< internal
   std::shared_ptr<ukernel::Message> m_activeMessageBuffer_sp { nullptr };                        //!< active diagnosis request
   uint16_t                          m_NumOfDIDs { 0U };                                          //!< number of DIDs extracted from original UDS request
   uint16_t                          m_MaxDidToRead { DIA_C_U16_MAX_DID_TO_READ_DEFAULT };        //!< Max no of DID to read (maxDidToRead)
   DIDWorkItem*                      m_pActiveWorkItem { nullptr };                               //!< currently processed work item
   std::list<DIDWorkItem*>           m_WorkItems;                                                 //!< list of work items (DIDs) to be processed
   std::list<DIDWorkItem*>           m_ProcessedWorkItems;                                        //!< list of processed work items containing the work item response
   std::vector<uint8_t>              m_DIDResponseVec;                                            //!< response buffer for the result of one DID
   EngineUds*                        m_engineUds_p { nullptr };                                   //!< pointer to the UDS engine

private:
   std::string m_CustomResponseMethodName;
};

} // namespace engine

} // namespace dia

#endif // DIA_PLUGIN_ENGINE_DIA_MULTIPLE_READ_DATA_BY_ID_HANDLER_H_INCLUDED
