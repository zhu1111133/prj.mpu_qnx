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
