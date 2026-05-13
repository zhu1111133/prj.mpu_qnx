#ifndef UCMM_SAFE_VARIANT_GET_HPP
#define UCMM_SAFE_VARIANT_GET_HPP

/* Helper to get a typed pointer from ara::core::Variant.
   - In UT builds (stub Variant has get_if<T>()): returns nullptr on type mismatch.
   - In production builds (AUTOSAR Variant): uses &get<T>() which throws on mismatch. */
#if __has_include("test_types.hpp")
template <typename T, typename V>
T* safeVariantGet(V& variant)
{
    return variant.template get_if<T>();
}
#else
template <typename T, typename V>
T* safeVariantGet(V& variant)
{
    try {
        return &ara::core::get<T>(variant);
    }
    catch (...) {
        return nullptr;
    }
}
#endif

#endif
