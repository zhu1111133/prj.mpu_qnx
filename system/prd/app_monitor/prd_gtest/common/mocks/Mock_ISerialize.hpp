#ifndef QNX_EXM_TEST_COMPONENT_UTILS_MOCKS_MOCK_ISERIALIZE_HPP_
#define QNX_EXM_TEST_COMPONENT_UTILS_MOCKS_MOCK_ISERIALIZE_HPP_

#include "gmock/gmock.h"
#include "utils/ISerialize.hpp"

namespace prd {

namespace testing {

class Mock_ISerialize : public utils::ISerialize {
public:
    MOCK_CONST_METHOD3(Serialize, bool(uint8_t* const buffer, uint32_t* offset, uint32_t maxSize));
    MOCK_METHOD3(DeSerialize, bool(const uint8_t* const buffer, uint32_t* offset, uint32_t maxSize));
    MOCK_CONST_METHOD0(GetSerializedSize, uint32_t());

};

}  // namespace testing

}  // namespace prd



#endif // QNX_EXM_TEST_COMPONENT_UTILS_MOCKS_MOCK_ISERIALIZE_HPP_
