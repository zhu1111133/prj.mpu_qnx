#ifndef QNX_EXM_TEST_COMPONENT_FGCLT_GMOCK_EXTRA_ACTION_HPP_
#define QNX_EXM_TEST_COMPONENT_FGCLT_GMOCK_EXTRA_ACTION_HPP_

#include "gmock/gmock.h"

namespace testing {

// Extension to google test to save the address of the k-th (0-based) argument of the
// mock function to *pointer, thus pointer must be a pointer to a pointer.
ACTION_TEMPLATE(SaveRefPointee,
                HAS_1_TEMPLATE_PARAMS(int, k),
                AND_1_VALUE_PARAMS(pointer)) {
  *pointer = &(::testing::get<k>(args));
}

} //namespace testing



#endif // QNX_EXM_TEST_COMPONENT_FGCLT_GMOCK_EXTRA_ACTION_HPP_
