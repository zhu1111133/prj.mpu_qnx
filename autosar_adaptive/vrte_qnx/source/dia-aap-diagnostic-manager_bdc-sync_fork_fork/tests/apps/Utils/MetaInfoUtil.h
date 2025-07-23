//! @copyright 2023 ETAS GmbH. All rights reserved.

#ifndef TESTS_APPS_UTILS_METAINFOUTIL_INCLUDED
#define TESTS_APPS_UTILS_METAINFOUTIL_INCLUDED

#include <cstdint>
#include <ara/core/string.h>
#include <ara/diag/meta_info.h>

namespace ara {

namespace diag {

namespace swc1 {

class MetaInfoUtil
{
public:

   static void setMetaInfoOfLastUdsRequest( const ara::diag::MetaInfo& f_meta_info );

   static void eraseMetaInfoOfLastUdsRequest();

   static const ara::core::String& getMetaInfoOfLastUdsRequest();

private:
   static ara::core::String m_metaInfoString;
};

} // namespace swc1

} // namespace diag

} // namespace ara

#endif /* TESTS_APPS_UTILS_METAINFOUTIL_INCLUDED */
