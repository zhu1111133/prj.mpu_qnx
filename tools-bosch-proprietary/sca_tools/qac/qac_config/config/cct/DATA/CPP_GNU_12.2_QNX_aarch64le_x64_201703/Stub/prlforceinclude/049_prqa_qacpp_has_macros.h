#ifndef PRQA_QACPP_HAS_MACROS_H
#define PRQA_QACPP_HAS_MACROS_H

// has_builtin
#define PRQA_BUILTIN__is_pod 1
#define PRQA_BUILTIN__is_trivial 1
#define PRQA_BUILTIN__make_integer_seq 1
#define PRQA_BUILTIN__is_trivially_destructible 1

// has_feature. Technically, we should check the C++ version (rvalue_references only
// work in C++11 for example)
// We use the same list for has_extension. It's very similar to has_feature but it's possible a feature will be
// enabled as an extension even though the language version doesn't allow it.
#define PRQA_FEATUREis_final 1
#define PRQA_FEATURE__is_final__ 1
#define PRQA_FEATUREis_literal 1
#define PRQA_FEATURE__is_literal__ 1
#define PRQA_FEATUREis_sealed 0
#define PRQA_FEATURE__is_sealed__ 0
#define PRQA_FEATUREis_trivial 1
#define PRQA_FEATURE__is_trivial__ 1
#define PRQA_FEATUREis_trivially_assignable 1
#define PRQA_FEATURE__is_trivially_assignable__ 1
#define PRQA_FEATUREis_trivially_constructible 1
#define PRQA_FEATURE__is_trivially_constructible__ 1
#define PRQA_FEATUREis_trivially_destructible__ 1
#define PRQA_FEATURE__is_trivially_destructible__ 1
#define PRQA_FEATUREis_trivially_copyable 1
#define PRQA_FEATURE__is_trivially_copyable__ 1
#define PRQA_FEATUREmodules 0
#define PRQA_FEATURE__modules__ 0
#define PRQA_FEATUREunderlying_type 1
#define PRQA_FEATURE__underlying_type__ 1
#define PRQA_FEATUREcxx_nullptr 1
#define PRQA_FEATURE__cxx_nullptr__ 1
#define PRQA_FEATUREcxx_auto_type 1
#define PRQA_FEATURE__cxx_auto_type__ 1
#define PRQA_FEATUREcxx_variable_templates 1
#define PRQA_FEATURE__cxx_variable_templates__ 1
#define PRQA_FEATUREcxx_variadic_templates 1
#define PRQA_FEATURE__cxx_variadic_templates__ 1
#define PRQA_FEATUREcxx_generalized_initializers 1
#define PRQA_FEATURE__cxx_generalized_initializers__ 1
#define PRQA_FEATUREcxx_constexpr 1
#define PRQA_FEATURE__cxx_constexpr__ 1
#define PRQA_FEATUREcxx_decltype 1
#define PRQA_FEATURE__cxx_decltype__ 1
#define PRQA_FEATUREcxx_decltype_auto 1
#define PRQA_FEATURE__cxx_decltype_auto__ 1
#define PRQA_FEATUREcxx_rvalue_references 1
#define PRQA_FEATURE__cxx_rvalue_references__ 1
#define PRQA_FEATUREcxx_atomic 1
#define PRQA_FEATURE__cxx_atomic__ 1
#define PRQA_FEATUREcxx_alignas 1
#define PRQA_FEATURE__cxx_alignas__ 1
#define PRQA_FEATUREcxx_exceptions 1
#define PRQA_FEATURE__cxx_exceptions__ 1
#define PRQA_FEATUREcxx_rtti 1
#define PRQA_FEATURE__cxx_rtti__ 1
#define PRQA_FEATUREcxx_strong_enums 1
#define PRQA_FEATURE__cxx_strong_enums__ 1
#define PRQA_FEATUREcxx_attributes 0
#define PRQA_FEATURE__cxx_attributes__ 0
#define PRQA_FEATUREcxx_defaulted_functions 1
#define PRQA_FEATURE__cxx_defaulted_functions__ 1
#define PRQA_FEATUREcxx_deleted_functions 1
#define PRQA_FEATURE__cxx_deleted_functions__ 1
#define PRQA_FEATUREcxx_lambdas 1
#define PRQA_FEATURE__cxx_lambdas__ 1
#define PRQA_FEATUREcxx_relaxed_constexpr 1
#define PRQA_FEATURE__cxx_relaxed_constexpr__ 1
#define PRQA_FEATUREcxx_noexcept 1
#define PRQA_FEATURE__cxx_noexcept__ 1
#define PRQA_FEATUREcxx_explicit_conversions 1
#define PRQA_FEATURE__cxx_explicit_conversions__ 1
#define PRQA_FEATUREcxx_user_literals 1
#define PRQA_FEATURE__cxx_user_literals__ 1
#define PRQA_FEATUREcxx_alias_templates 1
#define PRQA_FEATURE__cxx_alias_templates 1
#define PRQA_FEATUREcxx_reference_qualified_functions 1
#define PRQA_FEATURE__cxx_reference_qualified_functions 1
#define PRQA_FEATUREcxx_static_assert 1
#define PRQA_FEATURE__cxx_static_assert 1

// We have __qacpp versions of these in qa_clang.h
#define PRQA_FEATUREis_abstract 1
#define PRQA_FEATURE__is_abstract__ 1
#define PRQA_FEATUREis_aggregate 1
#define PRQA_FEATURE__is_aggregate__ 1
#define PRQA_FEATUREis_base_of 1
#define PRQA_FEATURE__is_base_of__ 1
#define PRQA_FEATUREis_class 1
#define PRQA_FEATURE__is_class__ 1
#define PRQA_FEATUREis_constructible 1
#define PRQA_FEATURE__is_constructible__ 1
#define PRQA_FEATUREis_convertible_to 1
#define PRQA_FEATURE__is_convertible_to__ 1
#define PRQA_FEATUREis_empty 1
#define PRQA_FEATURE__is_empty__ 1
#define PRQA_FEATUREis_enum 1
#define PRQA_FEATURE__is_enum__ 1
#define PRQA_FEATUREis_pod 1
#define PRQA_FEATURE__is_pod__ 1
#define PRQA_FEATUREis_polymorphic 1
#define PRQA_FEATURE__is_polymorphic__ 1
#define PRQA_FEATUREis_standard_layout 1
#define PRQA_FEATURE__is_standard_layout__ 1
#define PRQA_FEATUREis_union 1
#define PRQA_FEATURE__is_union__ 1

#endif
