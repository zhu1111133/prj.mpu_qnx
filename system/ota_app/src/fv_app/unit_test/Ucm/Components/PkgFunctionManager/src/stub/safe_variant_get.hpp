#ifndef UCMM_SAFE_VARIANT_GET_HPP
#define UCMM_SAFE_VARIANT_GET_HPP

/* UT stub version: uses get_if<T>() from the test stub Variant. */
template <typename T, typename V>
T* safeVariantGet(V& variant)
{
    return variant.template get_if<T>();
}

#endif
