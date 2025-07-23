/*
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2022. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of
 * its contents to others without explicit authorization is prohibited. Offenders will be held liable
 * for the payment of damages. All rights reserved in the event of the grant of a patent, utility
 * model or design.
 *
 **********************************************************************************************************************
 */

#ifndef MOCK_FLATBUFFER_H
#define MOCK_FLATBUFFER_H

#include "dltd_flatcfg_generated.h"
#include "log_flatcfg_generated.h"

static bool is_dltd_flatbuffer_mocked = false;
static bool is_log_flatbuffer_mocked = false;

namespace DLTDFlatBuffer {
inline const DLTDEcuCfg *MockedGetDLTDEcuCfg(const void *buf) {
    return is_dltd_flatbuffer_mocked ? nullptr : flatbuffers::GetRoot<DLTDFlatBuffer::DLTDEcuCfg>(buf);
}
}  // namespace DLTDFlatBuffer

namespace LOGFlatBuffer {
inline const LOGEcuCfg *MockedGetLOGEcuCfg(const void *buf) {
    return is_log_flatbuffer_mocked ? nullptr : flatbuffers::GetRoot<LOGFlatBuffer::LOGEcuCfg>(buf);
}
}  // namespace LOGFlatBuffer

#define GetDLTDEcuCfg MockedGetDLTDEcuCfg
#define GetLOGEcuCfg MockedGetLOGEcuCfg

#endif /* MOCK_FLATBUFFER_H */
