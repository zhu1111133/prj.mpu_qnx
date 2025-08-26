/*!
 * \file
 *
 * \brief      Mock for IDem
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_MOCK_IDEM_H_INCLUDED
#define DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_MOCK_IDEM_H_INCLUDED

// C++ standard library headers
#include <memory>
#include <vector>

// 3rd library headers
#include "gmock/gmock.h" // Brings in Google Mock.

// project headers
#include "dia_IDem.h"
#include <dia_Event.h>


namespace dia {

namespace ukernel {

class MockIDem
   : public IDem
{
public:
   MOCK_METHOD( tDiaResult, finalize, ( ), ( override ) );
   MOCK_METHOD( tDiaResult, reportTestResult, ( std::shared_ptr<dem::TestReport> f_report ), ( override ) );
   MOCK_METHOD( tDiaResult, clearDTC, ( std::vector<uint16_t> const& f_memIds, uint32_t f_groupOfDtc ), ( override ) );
   MOCK_METHOD( tDiaResult, postGetStatusByDtc, ( uint16_t const f_memId, uint32_t const f_dtc ), ( override ) );
   MOCK_METHOD( tDiaResult, postGetStatusByItc, ( uint16_t const f_memId, uint32_t const f_itc ), ( override ) );
   MOCK_METHOD( tDiaResult, postReadDtcByStatusMask, ( uint16_t f_memId, uint8_t f_statusMask ), ( override ) );
   MOCK_METHOD( tDiaResult, postReadNoOfDtcByStatusMask, ( uint16_t const f_memId, uint8_t const f_statusMask ), ( override ) );
   MOCK_METHOD( tDiaResult, postReadSupportedDtc, ( uint16_t f_memId ), ( override ) );
   MOCK_METHOD( tDiaResult, postReadDTCFaultDetectionCounter, ( uint16_t const f_memId ), ( override ) );
   MOCK_METHOD( tDiaResult, postGetFdcByDtc, ( uint32_t f_dtc ), ( override ) );
   MOCK_METHOD( tDiaResult, postGetFdcByItc, ( uint32_t f_itc ), ( override ) );
   MOCK_METHOD( tDiaResult, postGetSnapShotDataByDtcNumber, ( uint16_t const f_memId, uint32_t const f_dtcMaskRecord, uint8_t const f_dtcSnapshotRecordNumber ), ( override ) );
   MOCK_METHOD( tDiaResult, postGetSnapShotIdentification, ( uint16_t const f_memId ), ( override ) );
   MOCK_METHOD( tDiaResult, postGetExtendedDataByDtcNumber, ( uint16_t const f_memId, uint32_t const f_dtcMaskRecord, uint8_t const f_dtcExtDataRecordNumber ), ( override ) );
   MOCK_METHOD( tDiaResult, postControlDtcSetting, ( uint8_t, std::vector<uint32_t> ), ( override ) );
   MOCK_METHOD( tDiaResult, postEvent, ( std::shared_ptr<ukernel::Event> ), ( override ) );
   MOCK_METHOD( tDiaResult, postEvent, ( std::vector<std::shared_ptr<ukernel::Event>> ), ( override ) );
};

} // namespace dem

} // namespace dia

#endif // DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_MOCK_IDEM_H_INCLUDED
