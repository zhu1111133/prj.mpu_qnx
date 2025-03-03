/// @copyright (C) 2006-2022 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
/// @file

#ifndef VFC_IMAGEVIEW_INL_INCLUDED
#define VFC_IMAGEVIEW_INL_INCLUDED

#include "vfc/core/vfc_assert.hpp"

template <class PixelType>
inline
vfc::TImageView<PixelType>::TImageView(void)
: m_data_p(nullptr), m_width(0), m_height(0), m_stride(0)
{
    // do nothing
}

template <class PixelType>
inline
vfc::TImageView<PixelType>::TImageView(pointer f_data_p, int32_t f_width, int32_t f_height, int32_t f_stride)
: m_data_p(f_data_p), m_width (f_width), m_height (f_height), m_stride(f_stride)
{
    VFC_REQUIRE(0 <= f_width);
    VFC_REQUIRE(0 <= f_height);
    VFC_REQUIRE(f_width <= f_stride);
}

template <class PixelType>
inline
vfc::TImageView<PixelType>::TImageView(pointer f_data_p, int32_t f_width, int32_t f_height)
: m_data_p(f_data_p), m_width (f_width), m_height (f_height), m_stride(f_width)
{
    VFC_REQUIRE(0 <= f_width);
    VFC_REQUIRE(0 <= f_height);
}

// qacpp-2203-R1: Implicit conversion intended.
template <class PixelType>
template <class OtherValueType>
inline
vfc::TImageView<PixelType>::TImageView(const TImageView<OtherValueType>& f_other) // PRQA S 2203 # R1
:   m_data_p(f_other.getData()),
    m_width(f_other.getWidth()),
    m_height(f_other.getHeight()),
    m_stride(f_other.getStride())
{

}

template <class PixelType>
template <class OtherValueType>
inline
vfc::TImageView<PixelType>&
vfc::TImageView<PixelType>::operator=(const TImageView<OtherValueType>& f_other)
{
    m_data_p = f_other.getData();
    m_width  = f_other.getWidth();
    m_height = f_other.getHeight();
    m_stride = f_other.getStride();
    return *this;
}


template <class PixelType>
inline
void
vfc::TImageView<PixelType>::set(pointer f_data_p, int32_t f_width, int32_t f_height, int32_t f_stride)
{
    VFC_REQUIRE(0 <= f_width);
    VFC_REQUIRE(0 <= f_height);
    VFC_REQUIRE(f_width <= f_stride);

    m_data_p = f_data_p;
    m_width  = f_width;
    m_height = f_height;
    m_stride = f_stride;
}


template <class PixelType>
inline
typename vfc::TImageView<PixelType>::reference
vfc::TImageView<PixelType>::operator() (int32_t f_col, int32_t f_row) const
{
    VFC_REQUIRE(0 <= f_col);
    VFC_REQUIRE(0 <= f_row);
    VFC_REQUIRE(f_col < m_width);
    VFC_REQUIRE(f_row < m_height);

    // ImageViews have been designed to have pointer semantics because they are only references to image data.
    // Like pointers there are 4 combinations to express pointer/data constness:
    //
    // ValueType * - non-const pointer to non-const data
    // ValueType const * - non-const pointer to const data
    // ValueType * const - const pointer to non-const data
    // ValueType const * const - const pointer to const data
    //
    // this maps to imageviews:
    // TImageView<ValueType>
    // TImageView<const ValueType>
    // const TImageView<ValueType>
    // const TImageView<const ValueType>
    //
    // Please use the template argument to express const-ness of image data. This is similar to STL iterator
    // and const_iterator but we use only one class declaration for this.
    //
    // The QAC++ warning can be safely suppressed here:

    return m_data_p[f_row*m_stride+f_col]; // PRQA S 4623 # Technical debt L4 id=00c1763548244ff34bbd-7c7ace40a0b6f271
}

// object creation
/// returns an image container with given type and metrics
template <class ValueType>
inline
vfc::TImageView<ValueType>    vfc::makeImageView (ValueType* f_data_p, int32_t f_width, int32_t f_height, int32_t f_stride)
{
    return TImageView<ValueType>( f_data_p, f_width, f_height, f_stride);
}

/// returns an image container with given type and metrics
template <class ValueType>
inline
vfc::TImageView<ValueType>    vfc::makeImageView (ValueType* f_data_p, int32_t f_width, int32_t f_height)
{
    return TImageView<ValueType>( f_data_p, f_width, f_height, f_width);
}

/// returns reference to subimage - out of bounds conditions are NOT checked
template <class ValueType>
inline
vfc::TImageView<ValueType>    vfc::makeSubImageView    ( const TImageView<ValueType>& f_image,
                                                    int32_t f_xstart, int32_t f_ystart,
                                                    int32_t f_width, int32_t f_height)
{
    VFC_REQUIRE(0 <= f_xstart);
    VFC_REQUIRE(0 <= f_ystart);
    VFC_REQUIRE(f_image.getWidth() >= (f_xstart+f_width));
    VFC_REQUIRE(f_image.getHeight() >= (f_ystart+f_height));

    return TImageView<ValueType>(f_image.getData()+f_ystart*f_image.getStride()+f_xstart, // PRQA S 3705 # Technical debt L2 id=01bd980bab8cbc84428c-d675406685816bb0
                            f_width,
                            f_height,
                            f_image.getStride());
}

/// returns reference to subimage
template <class ValueType>
inline
vfc::TImageView<ValueType>    vfc::makeSubImageView    ( const TImageView<ValueType>& f_image,
                                                    const vfc::CRect& f_rect)
{
    return vfc::makeSubImageView(f_image, f_rect.left(), f_rect.top(), f_rect.width(), f_rect.height());
}

#endif // VFC_IMAGEVIEW_INL_INCLUDED
