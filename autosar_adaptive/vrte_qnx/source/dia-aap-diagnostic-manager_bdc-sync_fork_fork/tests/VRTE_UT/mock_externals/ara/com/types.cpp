#include "types.h"

namespace ara {

namespace com {

ara::core::Result<InstanceIdentifier> InstanceIdentifier::Create( ara::core::StringView serializedFormat ) noexcept
{
   return InstanceIdentifierMock::GetDelegatee().Create( serializedFormat );
}

} // namespace com

} // namespace ara
