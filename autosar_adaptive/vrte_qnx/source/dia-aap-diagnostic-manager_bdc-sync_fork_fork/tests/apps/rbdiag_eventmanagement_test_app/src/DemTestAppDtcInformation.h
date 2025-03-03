//! @copyright 2018-2023 Robert Bosch GmbH. All rights reserved.

#ifndef DEMTESTAPPDTCINFORMATIONRAPPER_H_
#define DEMTESTAPPDTCINFORMATIONRAPPER_H_

#include <ara/diag/dtc_information.h>
#include <map>

namespace ara {

namespace diag {

namespace test {

typedef uint16_t dtcAppIdtype;
struct DtcStatus
{
   uint32_t dtc;
   uint8_t  status;
   bool     wasDTCStatusChangedNotifierCalled;
};

class DemTestAppDTCInformation
{
private:
   static std::shared_ptr<DemTestAppDTCInformation> m_Instance;

public:
   static std::shared_ptr<DemTestAppDTCInformation> getInstance()
   {
      if( nullptr == m_Instance )
      {
         m_Instance = std::make_shared<DemTestAppDTCInformation>();
      }

      return m_Instance;
   }

   static std::shared_ptr<DemTestAppDTCInformation> getInstanceOfDemTestAppDTCInformation()
   {
      return DemTestAppDTCInformation::getInstance();
   }

   static void deleteInstanceOfDemTestAppDTCInformation()
   {
      m_Instance = nullptr;
   }

   DemTestAppDTCInformation()
   {
   }

   bool checkIdValidity( dtcAppIdtype id );
   void setNotifier( dtcAppIdtype id, std::function<void ( std::uint32_t dtc, ara::diag::DTCInformation::UdsDtcStatusByteType udsStatusByteOld,
                                                           ara::diag::DTCInformation::UdsDtcStatusByteType udsStatusByteNew )> notifier );
   uint8_t clear( dtcAppIdtype id, std::uint32_t dtc_group, std::uint8_t msgRcvdExpectResult );
   uint8_t getCurrentStatus( dtcAppIdtype id, std::uint32_t dtc );

   std::map<dtcAppIdtype, std::shared_ptr<ara::diag::DTCInformation>> m_MapDtcInformation;
   DtcStatus                                                          m_DtcStatus;
};

void onDTCStatusChange( std::uint32_t dtc, ara::diag::DTCInformation::UdsDtcStatusByteType udsStatusByteOld,
                        ara::diag::DTCInformation::UdsDtcStatusByteType udsStatusByteNew );

} // namespace test

} // namespace diag

} // namespace ara
#endif /* DEMTESTAPPDTCINFORMATIONRAPPER_H_ */
