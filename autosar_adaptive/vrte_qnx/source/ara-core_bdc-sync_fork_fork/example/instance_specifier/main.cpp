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

#include <cstdio>
#include <iostream>

#include <ara/core/instance_specifier.h>

ara::core::Result<ara::core::noncompliant::InstanceSpecifier> GetServiceIdentifierNonCompliant() {
    ara::core::StringView sv = "com/provider";
    std::cout << "Creating Non-Compliant InstanceSpecifier: " << sv.data() << std::endl;
    return ara::core::noncompliant::InstanceSpecifier::Create(sv);
}

ara::core::Result<ara::core::autosar::InstanceSpecifier> GetServiceIdentifierAutosar() {
    ara::core::StringView sv = "com/subscriber";
    std::cout << "Creating AUTOSAR InstanceSpecifier: " << sv.data() << std::endl;
    return ara::core::autosar::InstanceSpecifier::Create(sv);
}

template <typename T>
void InformUser(ara::core::StringView msg, const T& val, const char* func = __builtin_FUNCTION()) {
    std::cout << "Inside API " << func << "(), Processing " << msg.data() << " InstanceSpecifier: " << val.ToString().data() << std::endl;
}

bool ProcessServiceIdentifierNonCompliant(ara::core::StringView msg, const ara::core::noncompliant::InstanceSpecifier& nc_instance_specifier) {
    // business logic
    InformUser<ara::core::noncompliant::InstanceSpecifier>(msg, nc_instance_specifier);
    return false;
}

bool ProcessServiceIdentifierAutosar(ara::core::StringView msg, const ara::core::autosar::InstanceSpecifier& ar_instance_specifier) {
    // business logic
    InformUser<ara::core::autosar::InstanceSpecifier>(msg, ar_instance_specifier);
    return true;
}


int main() {
    // A noncompliant::InstanceSpecifier CANNOT be captured in an autosar::InstanceSpecifier
    // Providers of APIs that return the noncompliant::InstanceSpecifier should offer an overload that also returns
    // autosar::InstanceSpecifier, that can be captured appropriately by the user
    // ara::core::autosar::InstanceSpecifier autosar_instance_specifier1 = GetServiceIdentifierNonCompliant().Value();  //ERROR
    ara::core::noncompliant::InstanceSpecifier noncompliant_instance_specifier1 {GetServiceIdentifierNonCompliant().Value()};

    // An autosar::InstanceSpecifier CANNOT be captured in a noncompliant::InstanceSpecifier
    // One would have to create the instance by accessing the underlying mMetaModelIdentifier data member!
    ara::core::noncompliant::InstanceSpecifier noncompliant_instance_specifier2 {GetServiceIdentifierAutosar().Value().ToString()};
    ara::core::autosar::InstanceSpecifier autosar_instance_specifier2 = GetServiceIdentifierAutosar().Value();
    ara::core::autosar::InstanceSpecifier autosar_instance_specifier3{"noslash"};

    std::ignore = ProcessServiceIdentifierNonCompliant("Non-Compliant", noncompliant_instance_specifier1);
    std::ignore = ProcessServiceIdentifierNonCompliant("Non-Compliant", noncompliant_instance_specifier2);

    // Since autosar_instance_specifier1 is created from GetServiceIdentifierNonCompliant(), the StringView "com/provider"
    // that it points to would have gone out of scope - the below call will result in a stack-use-after-scope issue!
    // std::ignore = ProcessServiceIdentifierAutosar("AUTOSAR", autosar_instance_specifier1);   // ERROR

    std::ignore = ProcessServiceIdentifierAutosar("AUTOSAR", autosar_instance_specifier2);
    std::ignore = ProcessServiceIdentifierAutosar("AUTOSAR", autosar_instance_specifier3);

    // A noncompliant::InstanceSpecifier CANNOT be passed to an API that accepts autosar::InstanceSpecifier
    // std::ignore = ProcessServiceIdentifierAutosar("Non-Compliant", noncompliant_instance_specifier1);   // ERROR
    // std::ignore = ProcessServiceIdentifierAutosar("Non-Compliant", noncompliant_instance_specifier2);   // ERROR

    // An autosar::InstanceSpecifier CANNOT be passed to an API that accepts noncompliant::InstanceSpecifier!
    // One would have to construct an intermediate noncompliant::InstanceSpecifier instance from the autosar::InstanceSpecifier
    auto noncompliant_instance_specifier4 = ara::core::noncompliant::InstanceSpecifier::Create(autosar_instance_specifier2.ToString()).Value();
    std::ignore = ProcessServiceIdentifierNonCompliant("Non-Compliant InstanceSpecifier created from an AUTOSAR", noncompliant_instance_specifier4);

    return 0;
}
