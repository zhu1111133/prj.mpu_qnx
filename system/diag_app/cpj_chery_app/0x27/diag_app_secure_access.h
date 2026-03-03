#ifndef LIBS_RB_DIAG_SRC_SECURITYACCESSAPPL_H_
#define LIBS_RB_DIAG_SRC_SECURITYACCESSAPPL_H_

//#include "CancellationHandlerTest.h"
#include <ara/diag/security_access.h>
#include <vector>
namespace ara {

namespace diag {

namespace swc1 {

class SecurityAccessAppl
   : public ara::diag::SecurityAccess
{
public:
   SecurityAccessAppl( ara::core::String context );

   ~SecurityAccessAppl() override;

   virtual ara::core::Future<ara::core::Span<std::uint8_t>> GetSeed( ara::core::Span<const std::uint8_t> security_access_data_record,
                                                                     const ara::diag::MetaInfo&          meta_info,
                                                                     ara::diag::CancellationHandler      cancellation_handler ) override;

   virtual ara::core::Future<KeyCompareResultType> CompareKey( ara::core::Span<const std::uint8_t> key, const ara::diag::MetaInfo& meta_info,
                                                               ara::diag::CancellationHandler cancellation_handler ) override;

   //! To record the CancellationHandler status for BT
   //! Status is:
   //!   - the value of CancellationHandler.IsCanceled()
   //!   - the callback that is registered with CancellationHandler.SetNotifier() is called or not
   //void setCancellationHandlerTest( CancellationHandlerTest* cancellation_handler_test );

private:
   //CancellationHandlerTest* m_cancellationHandlerTest; //!< Storage class of CancellationHandler status

   /*
    * Internal variables Seed/Key for SecurityAccess
    */
   // Those variables will be set and defined in constructor
   std::vector<uint8_t> m_OEMSeed;
   std::vector<uint8_t> m_OEMKey;

   /*
    * Used to track if the method getSeed has been successfully called.
    * This to avoid to call CompareKey without having sent a Seed
    * state = 0 NOT_CALLED, state = 1 CALLED
    */
   uint16_t m_getSeedCalled;
};

class SecurityAccessProg
   : public ara::diag::SecurityAccess
{
public:
   SecurityAccessProg( ara::core::String context );

   ~SecurityAccessProg() override;

   virtual ara::core::Future<ara::core::Span<std::uint8_t>> GetSeed( ara::core::Span<const std::uint8_t> security_access_data_record,
                                                                     const ara::diag::MetaInfo&          meta_info,
                                                                     ara::diag::CancellationHandler      cancellation_handler ) override;

   virtual ara::core::Future<KeyCompareResultType> CompareKey( ara::core::Span<const std::uint8_t> key, const ara::diag::MetaInfo& meta_info,
                                                               ara::diag::CancellationHandler cancellation_handler ) override;

private:

   std::vector<uint8_t> m_OEMSeed_Lev11;
   std::vector<uint8_t> m_OEMKey_Lev11;

   uint16_t m_getSeedCalled_Lev11;
};

} // namespace swc1

} // namespace diag

} // namespace ara
#endif // include protection
