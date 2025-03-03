//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2024 ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

#include <iostream>
#include <cstring>
#include <sstream>

#include "ara/core/initialization.h"
#include "ara/core/instance_specifier.h"
#include "ara/core/vector.h"
#include "pre_allocate.h"

using ara::core::heap::PoolAllocator;
using ara::core::heap::PoolTag;

void TestInstanceSpecifierClass() {
    using LeanBTInstanceSpecifier = ara::core::autosar::InstanceSpecifier;
    using Vector = ara::core::Vector<ara::core::StringView, PoolAllocator<ara::core::StringView, PoolTag>>;
    const Vector successTestSet = {"a/B/c/D",
                                                                     "E1/f2/G3/h4",
                                                                     "Ii0/J_j1/Kk_2/Ll3_/M_m_4/N_n_5_",
                                                                     "o0o1/P1P2/q3Q4/R5r6/s7s8/Tt9tT",
                                                                     "z_Z_9_/y_Y_8/xX7_/wW_6/v_V5/uU4",
                                                                     "Executables/ASWC1/Persistency_Process/DB1_R_PORT"};

    const Vector failureTestSet = {"", "1//y/z"};

    for (auto& test_str_view : successTestSet) {
        LeanBTInstanceSpecifier object_instancespecifier(test_str_view);
        //C reate(StringView metaModelIdentifier)
        auto is_char = object_instancespecifier.Create(test_str_view);

        // Copy Constructor - InstanceSpecifier(const InstanceSpecifier& other)
        LeanBTInstanceSpecifier copy_constructor_object(object_instancespecifier);

        // Move Constructor - InstanceSpecifier(InstanceSpecifier&& other) noexcept
        LeanBTInstanceSpecifier move_instancespecifier(std::move(copy_constructor_object));

        // Copy Assignment - InstanceSpecifier& operator=(const InstanceSpecifier& other)
        LeanBTInstanceSpecifier copy_assignmentobject(test_str_view);
        copy_assignmentobject = move_instancespecifier;

        // Move assignment - InstanceSpecifier& operator=(InstanceSpecifier&& other)
        LeanBTInstanceSpecifier move_assignmentobject(test_str_view);
        move_assignmentobject = std::move(move_instancespecifier);

        // ToString()
        auto to_string_object = object_instancespecifier.ToString();

        //operator==(InstanceSpecifier const& other) const noexcept
        auto is_equal_operator = (object_instancespecifier == copy_assignmentobject);

        //operator!=(InstanceSpecifier const& other)
        auto is_notequal_operator = (object_instancespecifier != copy_assignmentobject);

        //operator==(StringView other)
        auto is_equal_operator_sv = (object_instancespecifier == test_str_view);

        //operator!=(StringView other)
        auto is_notequal_operator_sv = (object_instancespecifier != test_str_view);

        //operator<(InstanceSpecifier const& other)
        auto is_lessthan_operator = (object_instancespecifier < copy_assignmentobject);

        //operator!=(StringView lhs, InstanceSpecifier const& rhs)
        auto is_notequal_operator_sv_is = (test_str_view != object_instancespecifier);

        //operator==(StringView lhs, InstanceSpecifier const& rhs)
        auto is_equaloperator_sv_is = (test_str_view == object_instancespecifier);
    }

    // Create(StringView metaModelIdentifier) for all failureTestSet cases
    for (auto& element : failureTestSet) {
        auto test_instance_specifier = ara::core::InstanceSpecifier::Create(element);
    }

    // Copy Assignment - if (mMetaModelIdentifier.compare(other.mMetaModelIdentifier) != 0) case
    {
        LeanBTInstanceSpecifier test_str_lhs("a/B/c/D");
        LeanBTInstanceSpecifier test_str_rhs("E1/f2/G3/h4");
        test_str_lhs = test_str_rhs;
    }
}


int main() {
    ara::core::pmr::GlobalSafeMemoryPool<ara::core::heap::PoolTag>::get().initialize(1000000); // needs to be called here.
    auto ret= ara::core::Initialize();
    if(!ret.HasValue()) {
        ara::core::Abort("Failed to Initialize");
    }

    TestInstanceSpecifierClass();

    ret = ara::core::Deinitialize();
    if(!ret.HasValue()) {
        ara::core::Abort("Failed to Deinitialize");
    }
    ara::core::pmr::GlobalSafeMemoryPool<ara::core::heap::PoolTag>::get().deinitialize();
    return 0;
}
