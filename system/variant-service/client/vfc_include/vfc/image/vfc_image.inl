/// @copyright Copyright (C) 2007-2020 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.

#ifndef RB_VFC_IMAGE_INL_INCLUDED
#define RB_VFC_IMAGE_INL_INCLUDED

#include "vfc/core/vfc_algorithm.hpp"    // contiguous_copy_n()
#include "vfc/core/vfc_assert.hpp"       // VFC_ASSERT()
#include "vfc/core/vfc_util.hpp"         // nop()

#include "vfc/image/vfc_image_traits.hpp"   // used for TImageRawIteratorTraits
#include "vfc/memory/vfc_fixedblock_allocator.hpp"   // used for TFixedBlockAllocator

namespace vfc
{   // namespace vfc opened

    namespace intern
    {
        /// class TMaxImageSize
        /// provide maximum static guaranteed image size of allocator
        template<typename Allocator>
        struct TMaxImageSize
        {
            static constexpr bool isFixedAlloc = false;
            static constexpr int32_t value = 0;
        };

        /// TMaxImageSize specialization for TFreeStoreAllocator
        template< typename ValueType >
        struct TMaxImageSize< TFreeStoreAllocator<ValueType> >
        {
            static constexpr bool isFixedAlloc = false;
            static constexpr int32_t value = (stlalias::numeric_limits<int32_t>::max)() / sizeof (ValueType);
        };

        /// TMaxImageSize specialization for TFixedBlockAllocator
        template<typename ValueType, int32_t SizeValue>
        struct TMaxImageSize<TFixedBlockAllocator<ValueType, SizeValue> >
        {
            static constexpr bool isFixedAlloc = true;
            static constexpr int32_t value = SizeValue;
        };
    }

    /// @cond VFC_DOXY_SPECIALIZATIONS
        //========================================================================
        //  TImageRawIteratorTraits
        //-------------------------------------------------------------------------
        /// Specialization for const TImage<>.
        /// $Source: vfc_image.inl $
        /// @author zvh2hi
        /// @ingroup vfc_group_image_types
        //========================================================================
        template <class PixelType, class AllocatorType>
        struct TImageRawIteratorTraits< const TImage<PixelType, AllocatorType> >
        {
            using raw_iterator = typename TImage<PixelType,AllocatorType>::const_raw_iterator;
        };
    /// @endcond

}   // namespace vfc closed

template <class PixelType, class AllocatorType>
inline
vfc::TImage<PixelType,AllocatorType>::TImage(void)
:   m_alloc(), m_view(), m_capacity(0)
{
    // do nothing
}

template <class PixelType, class AllocatorType>
inline
vfc::TImage<PixelType,AllocatorType>::TImage(const alloc_type& f_alloc)
:   m_alloc(), m_view(), m_capacity(0)
{
    // do nothing
    vfc::nop(f_alloc);
}


template <class PixelType, class AllocatorType>
inline
vfc::TImage<PixelType,AllocatorType>::TImage (const TImage<PixelType,AllocatorType>& f_other)
:   m_alloc(), m_view(), m_capacity(0)
{
    // we assume that this is always safe for "fixed" allocators
    // as source and destination have the same type and hence the same capacity
    resize_and_copy(f_other.m_view);
}


template <class PixelType, class AllocatorType>
inline
vfc::TImage<PixelType,AllocatorType>&
vfc::TImage<PixelType,AllocatorType>::operator=(const TImage<PixelType,AllocatorType>& f_other)
{
    if (&f_other != this)
    {
        resize_and_copy(f_other.m_view);
    }
    return *this;
}


template <class PixelType, class AllocatorType>
vfc::TImage<PixelType,AllocatorType>::~TImage(void) VFC_NOEXCEPT
{
    // destroy and deallocate if data has been allocated previously

    const pointer data_begin = getData();
    if ( nullptr != data_begin )
    {
        const int32_t oldCapacity = getCapacity();
        const pointer data_end    = end_raw();

        destroy(data_begin, data_end, hasTrivialDTor_t());
        m_alloc.deallocate(data_begin, oldCapacity);
    }
}

template <class PixelType, class AllocatorType>
bool    vfc::TImage<PixelType,AllocatorType>::assignFrom(const vfc::TImageView<PixelType>& f_view)
{
    const int32_t l_viewWidth  = f_view.getWidth();
    const int32_t l_viewHeight = f_view.getHeight();
    const int32_t l_viewStride = f_view.getStride();

    if (false==resize(l_viewWidth, l_viewHeight, l_viewStride))
    {
        // resize has failed, signal failure and do not change data
        return false;
    }
    const const_pointer viewData = f_view.getData();
    const uint32_t newSize = static_cast<uint32_t>(getSize());
    const pointer data     = getData();

    if (newSize > 0) // only copy if there is there something to copy
    {
        contiguous_copy_n( viewData, data, newSize);
    }
    return true;
}

template <class PixelType, class AllocatorType>
void    vfc::TImage<PixelType,AllocatorType>::resize_and_copy (const view_type& f_view)
{
    const bool resizeOk = resize( f_view.getWidth(), f_view.getHeight(), f_view.getStride());
    VFC_ASSERT2(resizeOk, "resize_and_copy failed");

    if (resizeOk) {
        const uint32_t newSize = static_cast<uint32_t>(getSize());
        const pointer data     = getData();

        if (newSize > 0) // only copy if there is there something to copy
        {
            contiguous_copy_n( f_view.getData(), data, newSize);
        }
    }
}

template <class PixelType, class AllocatorType>
bool vfc::TImage<PixelType,AllocatorType>::resize(int32_t f_width, int32_t f_height, int32_t f_stride)
{
    VFC_REQUIRE( (0<=f_width) && (0<=f_height) && (f_width<=f_stride) );

    const int32_t newSize     = f_height * f_stride;

    const int32_t oldSize     = getSize();
    const int32_t oldCapacity = getCapacity();
    pointer data              = getData();

    bool success = false;

    if (newSize <= getCapacity())
    {
        if (newSize <= oldSize)
        {   // destroy not needed objects

            // set image to smaller dimensions first
            m_view.set( data, f_width, f_height, f_stride);

            // now destroy unneeded content
            destroy     (data+newSize, data+oldSize, hasTrivialDTor_t()); // PRQA S 3705 # Technical debt L2 id=00c10415ac02c35144f9-98755da33e52759c
        }
        else
        {    // construct new objects
            construct   (data+oldSize, data+newSize, hasTrivialCTor_t()); // PRQA S 3705 # Technical debt L2 id=00c12122c7fc5a9747d4-c5631c49d034d8fc

            // construction successful, set new image dimensions
            m_view.set( data, f_width, f_height, f_stride);
        }

        success = true;
    }
    else
    {
        // for smaller memory footprint: destroy first, allocate second
        // but current image is lost if allocation throws an exception

        // first reset image container state
        m_view.set(nullptr,0,0,0);
        m_capacity = 0;

        // destroy and deallocate if data has been allocated previously
        if (nullptr != data)
        {
            // destroy old objects
            destroy(data, data+oldSize, hasTrivialDTor_t()); // PRQA S 3705 # Technical debt L2 id=00c12f862cedf63c4df5-199855abbaa2db55

            // free old memory
            m_alloc.deallocate(data, oldCapacity);
        }

        // check allocator capacity
        if ( intern::TMaxImageSize<AllocatorType>::value >= newSize )
        {
            data    = m_alloc.allocate(newSize);

            // check if allocations was successful
            if (nullptr != data)
            {
                // construct new objects
                construct(data, data+newSize, hasTrivialCTor_t()); // PRQA S 3705 # Technical debt L2 id=00c1e785d68929094c08-78d7ccace98abe49

                // update state
                m_capacity    = newSize;
                m_view.set(data, f_width, f_height, f_stride);

                success = true;
            }
        }
    }

    VFC_ENSURE(((nullptr==getData()) && (0==getWidth()) && (0==getHeight()) && (0==getStride())) \
                 || ((nullptr!=getData()) && (f_width==getWidth()) && (f_height==getHeight()) && (f_stride == getStride())));

    return success;
}

template <class PixelType, class AllocatorType>
template<int32_t WidthValue, int32_t HeightValue, int32_t StrideValue>
inline
void    vfc::TImage<PixelType,AllocatorType>::resizeStatic()
{
    static_assert(0 <= WidthValue,  "WidthValue must not be negative");
    static_assert(0 <= HeightValue, "HeightValue must not be negative");
    static_assert(0 <= StrideValue, "StrideValue must not be negative");
    static_assert(WidthValue <= StrideValue, "WidthValue must not be greater than StrideValue");
    using Trait = intern::TMaxImageSize<AllocatorType>;
    static_assert( Trait::isFixedAlloc, "Use resizeStatic only with TFixedBlockAllocator.");
    static_assert( HeightValue*StrideValue <= Trait::value, "Illegal resize operation, Height*Stride exceeds capacity of allocator.");
    const bool resizeOk = resize(WidthValue, HeightValue, StrideValue);
    vfc::nop(resizeOk);
}

template <class PixelType, class AllocatorType>
inline
void    vfc::TImage<PixelType,AllocatorType>::destroy        (pointer , pointer , true_t)
{
    // do nothing - fundamental type
}

template <class PixelType, class AllocatorType>
inline
void    vfc::TImage<PixelType,AllocatorType>::destroy        (pointer begin, pointer end, false_t) // PRQA S 1724 # Technical debt L2 id=00c1353818c5e12b41b0-7f12e0f7e866059f
{
    for (;begin!=end;++begin)
    {
        begin->~PixelType(); // PRQA S 3803 # Technical debt L2 id=00c124cbf5c1cdf94532-a36ee99b88fd954c
    }
}

template <class PixelType, class AllocatorType>
inline
void    vfc::TImage<PixelType,AllocatorType>::construct    (pointer , pointer , true_t)
{
    // do nothing - fundamental type
}

template <class PixelType, class AllocatorType>
inline
void    vfc::TImage<PixelType,AllocatorType>::construct    (pointer begin, pointer end, false_t) // PRQA S 1724 # Technical debt L2 id=00c16d8845307bff402b-44a71d7fe3150347
{
    for (;begin!=end;++begin)
    {
        new (begin) PixelType;
    }
}

template <class PixelType, class AllocatorType>
void vfc::TImage<PixelType,AllocatorType>::swap (TImage<PixelType, AllocatorType>& f_other)
{
    // do we have the same allocator strategy here?
    if (m_alloc == f_other.m_alloc)
    {
        // we do, so just do a shallow swap by swapping control information
        const view_type tmpView(m_view);
        m_view = f_other.m_view;
        f_other.m_view = tmpView;

        const vfc::int32_t tmpCapacity(m_capacity);
        m_capacity = f_other.m_capacity;
        f_other.m_capacity = tmpCapacity;
    }
    else
    {
        // we don't, so we need a deep swap
        const TImage<PixelType, AllocatorType> tmpImage(*this);
        *this = f_other;
        f_other = tmpImage;
    }
}

template <class PixelType, class AllocatorType>
inline
void vfc::swap ( vfc::TImage<PixelType,AllocatorType>& f_obj1, vfc::TImage<PixelType,AllocatorType>& f_obj2)
{
    f_obj1.swap(f_obj2);
}

template <class PixelType, class AllocatorType>
inline
vfc::TImageView<const PixelType> vfc::makeImageView (const TImage<PixelType, AllocatorType>& f_image)
{
    return f_image.getView();
}


template <class PixelType, class AllocatorType>
inline
vfc::TImageView<PixelType>       vfc::makeImageView (TImage<PixelType, AllocatorType>& f_image)
{
    return f_image.getView();
}


template <class PixelType, class AllocatorType>
inline
vfc::TImageView<const PixelType> vfc::makeSubImageView
(   const TImage<PixelType, AllocatorType>& f_image,
    int32_t f_xstart, int32_t f_ystart,
    int32_t f_width, int32_t f_height
)
{
    VFC_REQUIRE ( (0 <= f_xstart) && (0 <= f_ystart));
    VFC_REQUIRE ( (f_image.getWidth() >= (f_xstart+f_width)) && (f_image.getHeight() >= (f_ystart+f_height)));

    return TImageView<const PixelType>(     f_image.getData()+f_ystart*f_image.getStride()+f_xstart, // PRQA S 3705 # Technical debt L2 id=00c1434e3a3db89b4dfb-03fe38b521bda747
                                    f_width,
                                    f_height,
                                    f_image.getStride());
}


template <class PixelType, class AllocatorType>
inline
vfc::TImageView<PixelType>       vfc::makeSubImageView
(   TImage<PixelType, AllocatorType>& f_image,
    int32_t f_xstart, int32_t f_ystart,
    int32_t f_width, int32_t f_height
)
{
    VFC_REQUIRE ( (0 <= f_xstart) && (0 <= f_ystart));
    VFC_REQUIRE ( (f_image.getWidth() >= (f_xstart+f_width)) && (f_image.getHeight() >= (f_ystart+f_height)));


    const int32_t stride = f_image.getStride();
    const typename TImage<PixelType, AllocatorType>::pointer data = f_image.getData();

    return TImageView<PixelType>((data+(f_ystart*stride))+f_xstart, // PRQA S 3705 # Technical debt L2 id=00c1dcfa4b4503f243e3-0d1360ebcacd7bfd
                                  f_width,
                                  f_height,
                                  stride);
}


template <class PixelType, class AllocatorType>
inline
vfc::TImageView<const PixelType> vfc::makeSubImageView
(   const TImage<PixelType, AllocatorType>& f_image,
    const vfc::CRect& f_rect
)
{
    return vfc::makeSubImageView(f_image, f_rect.left(), f_rect.top(), f_rect.width(), f_rect.height());
}


template <class PixelType, class AllocatorType>
inline
vfc::TImageView<PixelType>       vfc::makeSubImageView
(   TImage<PixelType, AllocatorType>& f_image,
    const vfc::CRect& f_rect
)
{
    return vfc::makeSubImageView(f_image, f_rect.left(), f_rect.top(), f_rect.width(), f_rect.height());
}

#endif // RB_VFC_IMAGE_INL_INCLUDED
