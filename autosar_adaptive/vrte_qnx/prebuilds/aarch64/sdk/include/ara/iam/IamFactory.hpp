// @copyright (c) 2023 ETAS GmbH . All rights reserved.

#ifndef IAM_FACTORY_H
#define IAM_FACTORY_H

#include "iam.hpp"
namespace ara {
namespace iam {

Iam &GetIamInstance() {
  static Iam iamObj;
  return iamObj;
}

} // namespace iam
} // namespace ara

#endif // IAM_FACTORY_H
