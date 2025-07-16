//! @copyright 2024 ETAS GmbH. All rights reserved.

#include "dia_PropertyManager.h"

namespace dia {

namespace props {

props::PropertyManager* getInstanceOfPropertyManager()
{
   return PropertyManagerMock::GetDelegatee().getInstanceOfPropertyManager();
}

} // namespace props

} // namespace dia
