#ifndef BT_FIELD_SKELETON_IMPL_HPP
#define BT_FIELD_SKELETON_IMPL_HPP

#include "com/testing/bt/fields/ifield_skeleton.h"

#include <tuple>
#include <vector>

using namespace com::testing::bt::fields;
using namespace com::testing::bt::fields::skeleton;
using namespace ara::com::e2e;

class FieldSkeleton : public IFieldSkeleton
{
public:
    using IFieldSkeleton::IFieldSkeleton;

    
    pipc::utils::Semaphore sem{0, false};
};

#endif
