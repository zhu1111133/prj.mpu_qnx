/*
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2020. All rights reserved. 
* The reproduction, distribution and utilization of this document as well as the communication of its contents to 
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages. 
* All rights reserved in the event of the grant of a patent, utility model or design. 
* 
**********************************************************************************************************************
*/
/**
 * \\file  updaterequest_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for UpdateRequest
 *
 */
#ifndef ARA_SM_UPDATE_REQUEST_UPDATEREQUEST_H_INCLUDED
#define ARA_SM_UPDATE_REQUEST_UPDATEREQUEST_H_INCLUDED

#include "ara/com/types.h"
#include "ara/runtime.h"
#include "utils/HashFnv1a.hpp"
#include "ara/com/exceptions.hpp"
//------------------
#include "ara/sm/impl_type_stmstatemanagementerrortype.h"
#include "ara/sm/impl_type_functiongrouplist.h"



   /**
   * Definition of application error kRejected
   */
    class kRejected : public ara::com::ApplicationErrorException {
    public:
        kRejected() :
            ara::com::ApplicationErrorException()
            {} 

            kRejected( std::string errorInfo ) :
                ara::com::ApplicationErrorException(),
                m_errorInfo(std::move(errorInfo))
            {

            }

		const std::string& get_kRejectedInfo() const { return m_errorInfo; }

		const char *what() const noexcept final override { return errorMessage_; }

    private:
      std::uint8_t errorCode_ = 5;
      static constexpr const char* errorMessage_ = "DemoApplicationError ErrorCode: 5";
      std::string m_errorInfo;

    };

   /**
   * Definition of application error kRejected
   */
   /**
   * Definition of application error kRejected
   */
   /**
   * Definition of application error kNotAllowedMultipleUpdateSessions
   */
    class kNotAllowedMultipleUpdateSessions : public ara::com::ApplicationErrorException {
    public:
        kNotAllowedMultipleUpdateSessions() :
            ara::com::ApplicationErrorException()
            {} 

            kNotAllowedMultipleUpdateSessions( std::string errorInfo ) :
                ara::com::ApplicationErrorException(),
                m_errorInfo(std::move(errorInfo))
            {

            }

		const std::string& get_kNotAllowedMultipleUpdateSessionsInfo() const { return m_errorInfo; }

		const char *what() const noexcept final override { return errorMessage_; }

    private:
      std::uint8_t errorCode_ = 9;
      static constexpr const char* errorMessage_ = "DemoApplicationError ErrorCode: 9";
      std::string m_errorInfo;

    };

   /**
   * Definition of application error kRejected
   */
   /**
   * Definition of application error kPrepareFailed
   */
    class kPrepareFailed : public ara::com::ApplicationErrorException {
    public:
        kPrepareFailed() :
            ara::com::ApplicationErrorException()
            {} 

            kPrepareFailed( std::string errorInfo ) :
                ara::com::ApplicationErrorException(),
                m_errorInfo(std::move(errorInfo))
            {

            }

		const std::string& get_kPrepareFailedInfo() const { return m_errorInfo; }

		const char *what() const noexcept final override { return errorMessage_; }

    private:
      std::uint8_t errorCode_ = 7;
      static constexpr const char* errorMessage_ = "DemoApplicationError ErrorCode: 7";
      std::string m_errorInfo;

    };

   /**
   * Definition of application error kRejected
   */
   /**
   * Definition of application error kVerifyFailed
   */
    class kVerifyFailed : public ara::com::ApplicationErrorException {
    public:
        kVerifyFailed() :
            ara::com::ApplicationErrorException()
            {} 

            kVerifyFailed( std::string errorInfo ) :
                ara::com::ApplicationErrorException(),
                m_errorInfo(std::move(errorInfo))
            {

            }

		const std::string& get_kVerifyFailedInfo() const { return m_errorInfo; }

		const char *what() const noexcept final override { return errorMessage_; }

    private:
      std::uint8_t errorCode_ = 6;
      static constexpr const char* errorMessage_ = "DemoApplicationError ErrorCode: 6";
      std::string m_errorInfo;

    };

   /**
   * Definition of application error kRejected
   */
   /**
   * Definition of application error kRollbackFailed
   */
    class kRollbackFailed : public ara::com::ApplicationErrorException {
    public:
        kRollbackFailed() :
            ara::com::ApplicationErrorException()
            {} 

            kRollbackFailed( std::string errorInfo ) :
                ara::com::ApplicationErrorException(),
                m_errorInfo(std::move(errorInfo))
            {

            }

		const std::string& get_kRollbackFailedInfo() const { return m_errorInfo; }

		const char *what() const noexcept final override { return errorMessage_; }

    private:
      std::uint8_t errorCode_ = 8;
      static constexpr const char* errorMessage_ = "DemoApplicationError ErrorCode: 8";
      std::string m_errorInfo;

    };


namespace ara {
namespace sm {
namespace update_request {

/**
 * Definition of output structures for methods.
 */

  /** Output structure for ResetMachine. **/
  using OutputResetMachine = struct OutputResetMachine {
      ara::sm::stmStateManagementErrorType stmerror;        
  };
  /** Output structure for StopUpdateSession. **/
  using OutputStopUpdateSession = struct OutputStopUpdateSession {
      ara::sm::stmStateManagementErrorType stmerror;        
  };
  /** Output structure for RequestUpdateSession. **/
  using OutputRequestUpdateSession = struct OutputRequestUpdateSession {
      ara::sm::stmStateManagementErrorType stmerror;        
  };
  /** Output structure for PrepareUpdate. **/
  using OutputPrepareUpdate = struct OutputPrepareUpdate {
      ara::sm::stmStateManagementErrorType stmerror;        
  };
  /** Output structure for VerifyUpdate. **/
  using OutputVerifyUpdate = struct OutputVerifyUpdate {
      ara::sm::stmStateManagementErrorType stmerror;        
  };
  /** Output structure for PrepareRollback. **/
  using OutputPrepareRollback = struct OutputPrepareRollback {
      ara::sm::stmStateManagementErrorType stmerror;        
  };

class UpdateRequest
{
public:
    static uint64_t GetServiceIdentifier()
    {
        uint64_t identifier = ::com::utils::HashFnv1a64("ara/sm/update_request/UpdateRequest");
        return identifier;
    }

    static const ara::com::ServiceIdentifier& GetServiceVersion()
    {
        static const ara::com::ServiceVersion version = "0.0";
        return version;
    }        

    static uint8_t GetMajorVersion()
    {
        uint8_t major = 1;
        return major;
    }

    static uint32_t GetMinorVersion()
    {
        uint32_t minor = 0;
        return minor;
    }

    static bool IsSerialized() {return false;}
};

} // namespace update_request
} // namespace sm
} // namespace ara

#endif
