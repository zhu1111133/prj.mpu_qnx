#ifndef UCMM_SAFE_VARIANT_GET_HPP
#define UCMM_SAFE_VARIANT_GET_HPP

/* Helper to get a typed pointer from ara::core::Variant.
   - In UT builds (stub Variant has get_if<T>()): returns nullptr on type mismatch.
   - In production builds (AUTOSAR Variant): uses &get<T>() which throws on mismatch. */
#ifdef __has_include
#if __has_include("test_types.hpp")
#define UCMM_SAFE_VARIANT_GET_UT 1
#endif
#endif

#ifdef UCMM_SAFE_VARIANT_GET_UT
template <typename T, typename V>
T* safeVariantGet(V& variant)
{
    return variant.template get_if<T>();
}
#else
/* PRQA S 2000 8 # Template utility used across namespaces; global scope is intentional */
template <typename T, typename V>
T* safeVariantGet(V& variant)
{
    /* PRQA S 4639 4 # Defensive catch: ara::core::get may throw on variant type mismatch */
    try {
        return &ara::core::get<T>(variant);
    }
    catch (...) {
        return nullptr;
    }
}
#endif

#endif
