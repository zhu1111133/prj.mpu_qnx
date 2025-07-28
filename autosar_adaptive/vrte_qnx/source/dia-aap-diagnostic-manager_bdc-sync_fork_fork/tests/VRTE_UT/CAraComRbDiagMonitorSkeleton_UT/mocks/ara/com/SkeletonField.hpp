#ifndef SKELETONFIELD_HPP_INCLUDED
#define SKELETONFIELD_HPP_INCLUDED
#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <ara/core/result.h>
#include <ara/core/future.h>

namespace ara {

namespace com {

template<typename FieldType_T, bool HasGetter = true, bool HasSetter = true, bool HasNotifier = true>
class SkeletonField
{
public:
   using FieldType = FieldType_T;

   MOCK_METHOD( ara::core::Result<void>, RegisterGetHandler, ( std::function<ara::core::Future<FieldType>( )> getHandler ) );
   MOCK_METHOD( ara::core::Result<void>, Update, ( const FieldType& value ) );
};

} // ara

} // com
#endif /* SKELETONFIELD_HPP_INCLUDED */
