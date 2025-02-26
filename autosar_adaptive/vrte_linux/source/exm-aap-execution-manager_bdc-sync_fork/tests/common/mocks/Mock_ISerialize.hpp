//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/*! \file
 *  \brief     
 *  \copyright Robert Bosch GmbH  2018
 *  \author    baetz
 *  \version
 *  \remarks   to be changed by user: no <BR>
 *             platform dependent:    no
 */
#ifndef QNX_EXM_TEST_COMPONENT_UTILS_MOCKS_MOCK_ISERIALIZE_HPP_
#define QNX_EXM_TEST_COMPONENT_UTILS_MOCKS_MOCK_ISERIALIZE_HPP_

#include "gmock/gmock.h"
#include "utils/ISerialize.hpp"

namespace exm {

namespace testing {

class Mock_ISerialize : public utils::ISerialize {
public:
    MOCK_CONST_METHOD3(Serialize, StdReturnType(uint8_t* const buffer, uint32_t* offset, uint32_t maxSize));
    MOCK_METHOD3(DeSerialize, StdReturnType(const uint8_t* const buffer, uint32_t* offset, uint32_t maxSize));
    MOCK_CONST_METHOD0(GetSerializedSize, uint32_t());

};

}  // namespace testing

}  // namespace exm



#endif // QNX_EXM_TEST_COMPONENT_UTILS_MOCKS_MOCK_ISERIALIZE_HPP_
