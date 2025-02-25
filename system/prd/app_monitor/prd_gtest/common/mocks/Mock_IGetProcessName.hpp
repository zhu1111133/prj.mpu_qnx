#ifndef _COMMON_MOCKS_MOCK_IGETPROCESSNAME_HPP_
#define _COMMON_MOCKS_MOCK_IGETPROCESSNAME_HPP_

#include <stdint.h>

#include "log/IGetProcessName.hpp"
#include "gmock/gmock.h"

#include "utils/AppInstId.hpp"

namespace prd {
namespace testing {

class Mock_IGetProcessName : public log::IGetProcessName {
public:
    MOCK_CONST_METHOD2(get_process_name, bool(AppInstId app_id, char** process_name));
};

}}


#endif /* _COMMON_MOCKS_MOCK_IGETPROCESSNAME_HPP_ */
