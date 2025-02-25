/// @copyright Copyright (C) 2007-2020 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
///
/// @file

#ifndef RB_VFC_IMAGE_HPP_INCLUDED
#define RB_VFC_IMAGE_HPP_INCLUDED

#include "vfc/core/vfc_types.hpp"
#include "vfc/core/vfc_metaprog.hpp"
#include "vfc/core/vfc_type_traits.hpp"
#include "vfc/core/vfc_rect.hpp"   // used for makeSubImageView with CRect parameter
#include "vfc/image/vfc_imageview.hpp"    // TImageView<T>
#include "vfc/memory/vfc_freestore_allocator.hpp"   // used for TFreeStoreAllocator

namespace vfc
{    // namespace vfc opened

    //=========================================================================
    /// @class TImage
    /// @brief Image Container class.
    /// @par
    /// @image html image-image-01.png
    ///
    /// @tparam PixelType value type for pixel
    /// @tparam AllocatorType value type for allocator
    ///
    /// @author zvh2hi
    /// @ingroup vfc_group_image_types
    //=========================================================================

    template <class PixelType, class AllocatorType = TFreeStoreAllocator<PixelType> >
    class TImage
    {
        using alloc_type = AllocatorType;

        using hasTrivialCTor_t = typename TInt2Boolean<THasTrivialCTor<PixelType>::value>::type;
        using hasTrivialDTor_t = typename TInt2Boolean<THasTrivialDTor<PixelType>::value>::type;

    public:

        using view_type = TImageView<PixelType>;
        using const_view_type = TImageView<const PixelType>;

        using value_type = typename view_type::value_type;
        using pointer = typename view_type::pointer;
        using const_pointer = typename view_type::const_pointer;
        using reference = typename view_type::reference;
        using const_reference = typename view_type::const_reference;
        using iterator = typename view_type::iterator;
        using const_iterator = typename view_type::const_iterator;
        using raw_iterator = typename view_type::raw_iterator;
        using const_raw_iterator = typename view_type::const_raw_iterator;

        //---------------------------------------------------------------------
        /// default c'tor, constructs image object with zero width, height and stride
        /// @dspec{832}     The SW component "vfc" shall construct a new empty image.
        /// @dsphinx{TImage - default constructor, FUNC_SW_VFC_IMAGE_DEFAULT_CONSTRUCTOR, closed, REQ_SW_VFC_IMAGE}
        //---------------------------------------------------------------------
        TImage(void);

        //---------------------------------------------------------------------
        /// c'tor, constructs image object with zero width, height and stride
        /// Memory will be allocated via specified allocator object.
        /// @dspec{1700}     The SW component "vfc" shall construct a new empty image and
        ///                  setup the image to use a given allocator.
        /// @dsphinx{TImage - allocator constructor, FUNC_SW_VFC_IMAGE_ALLOCATOR_CONSTRUCTOR, closed, REQ_SW_VFC_IMAGE}
        /// @param f_alloc reference of allocator
        //---------------------------------------------------------------------
        explicit TImage(const alloc_type& f_alloc);

        /// copy c'tor.
        /// @dspec{833}     The SW component "vfc" shall construct a new image that will be
        ///                 initialized with the contents of a given image or image view.
        /// @dsphinx{TImage - copy constructor, FUNC_SW_VFC_IMAGE_COPY_CONSTRUCTOR, closed, REQ_SW_VFC_IMAGE}
        /// @param f_other TImage that serves as the source of the copy
        TImage (const TImage<PixelType,AllocatorType>& f_other);

        /// d'tor - frees memory.
        ~TImage(void) VFC_NOEXCEPT;

        /// assignment operator from an image with the same pixel and allocator type
        /// @dspec{1345}     The SW component "vfc" shall replace the content of a given image
        ///                  with the content of a given  image or a given image view.
        /// @dsphinx{TImage - assignment operator, FUNC_SW_VFC_IMAGE_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_IMAGE}
        /// @param f_other TImage that serves as the source of the assignment
        /// @return reference to modified TImage
        /// @note API is safe for fixed containers as we assume that the size
        ///  of each allocator instance is the same for the given AllocatorType
        TImage<PixelType,AllocatorType>& operator=(const TImage<PixelType,AllocatorType>& f_other);

        /// Assign contents of given TImageVIew to this image
        /// @dspecref{1345}
        /// @dsphinx{TImage - assignFrom(), FUNC_SW_VFC_IMAGE_ASSIGN_FROM, closed, REQ_SW_VFC_IMAGE}
        /// @param TImageView to copy into this image
        /// @return true if assignment was successfully performed, otherwise false
        bool assignFrom(const TImageView<PixelType>& f_view);

        /// @dspec{1344}     The SW component "vfc" shall return the memory capacity used by a
        ///                  given image.
        /// @dsphinx{TImage - getCapacity(), FUNC_SW_VFC_IMAGE_GET_CAPACITY, closed, REQ_SW_VFC_IMAGE}
        /// @returns current image capacity.
        int32_t    getCapacity() const    {    return m_capacity;}

        /// resizes image, allocates new memory if necessary.
        /// @dspec{1343}     The SW component "vfc" shall resize a given image to the given pixel width,
        ///                  the given pixel height and the given or implied stride parameter and return
        ///                  the boolean value "true" if the operation could be performed otherwise it
        ///                  shall return the boolean value "false"
        /// @dsphinx{TImage - resize(), FUNC_SW_VFC_IMAGE_RESIZE, closed, REQ_SW_VFC_IMAGE, REQ_SW_VFC_SECURITY_TESTS}
        /// @param f_width value of width
        /// @param f_height value of height
        /// @param f_stride value of stride
        bool resize (int32_t f_width, int32_t f_height, int32_t f_stride);

        /// resizes image, allocates memory via allocator object if necessary.
        /// @dspecref{1343}
        /// @dsphinx{TImage - resize() without stride, FUNC_SW_VFC_IMAGE_RESIZE_WO_STRIDE, closed, REQ_SW_VFC_IMAGE}
        /// @param f_width value of width
        /// @param f_height value of height
        bool resize (int32_t f_width, int32_t f_height) { return resize(f_width,f_height,f_width);}

        /// resizes image with compile-time known width, height and stride values
        /// The values will be statically checked and cause a compilation error
        /// if they would require more memory than allocator can guarantee to provide.
        /// @dspecref{1343}
        /// @dsphinx{TImage - resizeStatic() without stride, FUNC_SW_VFC_IMAGE_RESIZE_STATIC_WO_STRIDE, closed, REQ_SW_VFC_IMAGE}
        /// @tparam WidthValue new width value in pixels
        /// @tparam HeightValue new height value in pixels
        template<int32_t WidthValue, int32_t HeightValue>
        void resizeStatic() { resizeStatic<WidthValue, HeightValue, WidthValue>(); }

        /// resizes image with compile-time known width, height and stride values
        /// The values will be statically checked and cause a compilation error
        /// if they would require more memory than allocator can guarantee to provide.
        /// @dspecref{1343}
        /// @dsphinx{TImage - resizeStatic(), FUNC_SW_VFC_IMAGE_RESIZE_STATIC, closed, REQ_SW_VFC_IMAGE}
        /// @tparam WidthValue new width value in pixels
        /// @tparam HeightValue new height value in pixels
        /// @tparam StrideValue new stride value in pixels
        template<int32_t WidthValue, int32_t HeightValue, int32_t StrideValue>
        void resizeStatic();

        /// returns a reference to the element at a specified location in the image.
        /// @dspec{1342}     The SW component "vfc" shall return a reference to the pixel value
        ///                  at the given column and given row coordinates in the given image.
        /// @dsphinx{TImage - const function call operator, FUNC_SW_VFC_IMAGE_CONST_FUNCTION_CALL_OPERATOR, closed, REQ_SW_VFC_IMAGE}
        /// \note image bounds are not checked!
        /// @param f_col value of column
        /// @param f_row value of row
        /// @return const reference to TImage
        const_reference operator()(int32_t f_col, int32_t f_row) const { return m_view(f_col,f_row);}

        /// returns a reference to the element at a specified location in the image.
        /// @dspecref{1342}
        /// @dsphinx{TImage - function call operator, FUNC_SW_VFC_IMAGE_FUNCTION_CALL_OPERATOR, closed, REQ_SW_VFC_IMAGE}
        /// \note image bounds are not checked!
        /// @param f_col value of column
        /// @param f_row value of row
        /// @return reference to TImage
        // qacpp-4211: This non const function is needed due to overload resolution
        reference       operator()(int32_t f_col, int32_t f_row) { return m_view(f_col,f_row);} // PRQA S 4211

        /// @dspec{1341}    The SW component "vfc" shall return the current width of a given image.
        /// @dsphinx{TImage - getWidth(), FUNC_SW_VFC_IMAGE_GET_WIDTH, closed, REQ_SW_VFC_IMAGE}
        /// @returns image width in pixel.
        int32_t     getWidth    (void)  const    {    return m_view.getWidth();}

        /// @dspec{1340}     The SW component "vfc" shall return the current height of a given image.
        /// @dsphinx{TImage - getHeight(), FUNC_SW_VFC_IMAGE_GET_HEIGHT, closed, REQ_SW_VFC_IMAGE}
        /// @returns image height in pixel.
        int32_t     getHeight   (void)  const    {    return m_view.getHeight();}

        /// @dspec{1339}     The SW component "vfc" shall return the current stride parameter of a
        ///                  given image.
        /// @dsphinx{TImage - getStride(), FUNC_SW_VFC_IMAGE_GET_STRIDE, closed, REQ_SW_VFC_IMAGE}
        /// @returns the stride of the image in pixel (pixel offset from one row to the next).
        int32_t     getStride   (void)  const    {    return m_view.getStride();}

        /// @dspec{1918}     The SW component "vfc" shall return the raw size of a given image.
        /// @dsphinx{TImage - getSize(), FUNC_SW_VFC_IMAGE_GET_SIZE, closed, REQ_SW_VFC_IMAGE}
        /// @returns the raw size of the image (height*stride).
        int32_t     getSize     (void)  const    {    return m_view.getSize();}

        /// @dspec{1338}     The SW component "vfc" shall return a pointer to the pixel data of a
        ///                  given image.
        /// @dsphinx{TImage - const getData(), FUNC_SW_VFC_IMAGE_CONST_GET_DATA, closed, REQ_SW_VFC_IMAGE}
        /// @returns a pointer to the begin of the image data .
        const_pointer   getData     (void)  const     {    return m_view.getData();}

        /// @dspecref{1338}
        /// @returns a pointer to the begin of the image data .
        /// @dsphinx{TImage - getData(), FUNC_SW_VFC_IMAGE_GET_DATA, closed, REQ_SW_VFC_IMAGE}
        // qacpp-4211: This non const function is needed due to overload resolution
        pointer         getData     (void)            {    return m_view.getData();} // PRQA S 4211

        /// @dspec{1337}     The SW component "vfc" shall return an iterator pointing to the first
        ///                  pixel of the given image.
        /// @dsphinx{TImage - const begin_raw(), FUNC_SW_VFC_IMAGE_CONST_BEGIN_RAW, closed, REQ_SW_VFC_IMAGE}
        /// @returns a random-access iterator to the first pixel in the unpadded (raw) image.
        const_raw_iterator  begin_raw   (void)  const   {   return m_view.begin_raw();}

        /// @dspecref{1337}
        /// @dsphinx{TImage - begin_raw(), FUNC_SW_VFC_IMAGE_BEGIN_RAW, closed, REQ_SW_VFC_IMAGE}
        /// @returns a random-access iterator to the first pixel in the unpadded (raw) image.
        // qacpp-4211: This non const function is needed due to overload resolution
        raw_iterator        begin_raw   (void)          {   return m_view.begin_raw();} // PRQA S 4211

        /// @dspec{1336}     The SW component "vfc" shall return an iterator pointing to the pixel
        ///                  position after the last pixel in the given image.
        /// @dsphinx{TImage - const end_raw(), FUNC_SW_VFC_IMAGE_CONST_END_RAW, closed, REQ_SW_VFC_IMAGE}
        /// @returns a random-access iterator that points just beyond the last pixel of the unpadded (raw) image.
        const_raw_iterator  end_raw     (void)  const   {   return m_view.end_raw();}

        /// @dspecref{1336}
        /// @dsphinx{TImage - end_raw(), FUNC_SW_VFC_IMAGE_END_RAW, closed, REQ_SW_VFC_IMAGE}
        /// @returns a random-access iterator that points just beyond the last pixel of the unpadded (raw) image.
        // qacpp-4211: This non const function is needed due to overload resolution
        raw_iterator        end_raw     (void)          {   return m_view.end_raw();} // PRQA S 4211

        /// @dspec{1335}     The SW component "vfc" shall return an image view of the given image.
        /// @dsphinx{TImage - getView(), FUNC_SW_VFC_IMAGE_GET_VIEW, closed, REQ_SW_VFC_IMAGE}
        /// @returns the current view type instance.
        // qacpp-4211: This non const function is needed due to overload resolution
        view_type           getView     (void)          {   return m_view;} // PRQA S 4211

        /// @dspecref{1335}
        /// @dsphinx{TImage - const getView(), FUNC_SW_VFC_IMAGE_CONST_GET_VIEW, closed, REQ_SW_VFC_IMAGE}
        /// @returns the current const view type instance.
        const_view_type     getView     (void) const    {   return m_view;}

        /// @dspec{1334}     The SW component "vfc" shall swap the contents of two given images.
        /// @dsphinx{TImage - swap(), FUNC_SW_VFC_IMAGE_SWAP, closed, REQ_SW_VFC_IMAGE}
        /// @param f_other TImage which shall be swapped with the current view instance.
        void swap (TImage<PixelType, AllocatorType>& f_other);

    private:

        /// calls allocator::destroy() for each object in sequence [begin,end[.
        static void    destroy         (pointer, pointer, true_t);
        static void    destroy         (pointer begin, pointer end, false_t);

        /// calls allocator::construct for each object in sequence [begin,end[.
        static void    construct       (pointer , pointer , true_t);
        static void    construct       (pointer begin, pointer end, false_t);

        void           resize_and_copy (const view_type& f_view);

        // attributes
        alloc_type  m_alloc;
        view_type   m_view;
        int32_t     m_capacity;
    };

    //-------------------------------------------------------------------------
    /// swaps specified images.
    /// @dspecref{1334}
    /// @dsphinx{TImage - swap() global function, FUNC_SW_VFC_IMAGE_SWAP_GLOBAL, closed, REQ_SW_VFC_IMAGE}
    /// @sa TImage
    ///
    /// @tparam PixelType value type for pixel
    /// @tparam AllocatorType value type for allocator
    /// @param f_obj1 TImage which shall be swapped with f_obj2.
    /// @param f_obj2 TImage which shall be swapped with f_obj1.
    //-------------------------------------------------------------------------
    template <class PixelType, class AllocatorType>
    inline
    void swap ( TImage<PixelType,AllocatorType>& f_obj1, TImage<PixelType,AllocatorType>& f_obj2);

    // image view creation

    //-------------------------------------------------------------------------
    /// returns an image view to const pixel data of specified image.
    /// @dspecref{1335}
    /// @dsphinx{TImage - makeImageView(const image), FUNC_SW_VFC_IMAGE_VIEW_MAKE_IMAGE_VIEW_CONST_IMAGE, closed, REQ_SW_VFC_IMAGE}
    /// @sa TImage
    ///
    /// @tparam PixelType value type for pixel
    /// @tparam AllocatorType value type for allocator
    /// @param f_image const reference of image value
    ///
    /// @return constructed image view with given parameters
    //-------------------------------------------------------------------------
    template <class PixelType, class AllocatorType>
    inline
    TImageView<const PixelType> makeImageView (const TImage<PixelType, AllocatorType>& f_image);

    //-------------------------------------------------------------------------
    /// returns an image view to mutable pixel data of specified image.
    /// @dspecref{1335}
    /// @dsphinx{TImage - makeImageView(image), FUNC_SW_VFC_IMAGE_VIEW_MAKE_IMAGE_VIEW_IMAGE, closed, REQ_SW_VFC_IMAGE}
    /// @sa TImage
    ///
    /// @tparam PixelType value type for pixel
    /// @tparam AllocatorType value type for allocator
    /// @param f_image const reference of image value
    ///
    /// @return constructed image view with given parameters
    //-------------------------------------------------------------------------
    template <class PixelType, class AllocatorType>
    inline
    TImageView<PixelType>       makeImageView (TImage<PixelType, AllocatorType>& f_image);

    //-------------------------------------------------------------------------
    /// returns an image view to a const subimage with specified position and
    /// extent.
    /// @dspecref{1335}
    /// @dsphinx{TImage - makeSubImageView(const image\, area), FUNC_SW_VFC_IMAGE_VIEW_MAKE_SUB_IMAGE_VIEW_CONST_IMAGE_AREA, closed, REQ_SW_VFC_IMAGE, REQ_SW_VFC_SECURITY_TESTS}
    /// @sa TImage
    ///
    /// @tparam PixelType value type for pixel
    /// @tparam AllocatorType value type for allocator
    /// @param f_image const reference to image
    /// @param f_xstart value of x start coordinate
    /// @param f_ystart value of y start coordinate
    /// @param f_width value of width
    /// @param f_height value of height
    ///
    /// @return constructed image view with given parameters
    //-------------------------------------------------------------------------
    template <class PixelType, class AllocatorType>
    inline
    TImageView<const PixelType> makeSubImageView
        (   const TImage<PixelType, AllocatorType>& f_image,
            int32_t f_xstart, int32_t f_ystart,
            int32_t f_width, int32_t f_height);

    //-------------------------------------------------------------------------
    /// returns an image view to a mutable subimage with specified position and
    /// extent.
    /// @dspecref{1335}
    /// @dsphinx{TImage - makeSubImageView(image\, area), FUNC_SW_VFC_IMAGE_VIEW_MAKE_SUB_IMAGE_VIEW_IMAGE_AREA, closed, REQ_SW_VFC_IMAGE, REQ_SW_VFC_SECURITY_TESTS}
    /// @sa TImage
    ///
    /// @tparam PixelType value type for pixel
    /// @tparam AllocatorType value type for allocator
    /// @param f_image reference to image
    /// @param f_xstart value of x start coordinate
    /// @param f_ystart value of y start coordinate
    /// @param f_width value of width
    /// @param f_height value of height
    ///
    /// @return constructed image view with given parameters
    //-------------------------------------------------------------------------
    template <class PixelType, class AllocatorType>
    inline
    TImageView<PixelType>       makeSubImageView
        (   TImage<PixelType, AllocatorType>& f_image,
            int32_t f_xstart, int32_t f_ystart,
            int32_t f_width, int32_t f_height);

    //-------------------------------------------------------------------------
    /// returns an image view to a const subimage with specified position and
    /// extent from CRect parameter
    /// @dspecref{1335}
    /// @dsphinx{TImage - makeSubImageView(const image\, const rect), FUNC_SW_VFC_IMAGE_VIEW_MAKE_SUB_IMAGE_VIEW_CONST_IMAGE_RECT, closed, REQ_SW_VFC_IMAGE}
    /// @sa TImage
    ///
    /// @tparam PixelType value type for pixel
    /// @tparam AllocatorType value type for allocator
    /// @param f_image const reference to image
    /// @param f_rect const reference of rectangle
    ///
    /// @return constructed image view with given parameters
    //-------------------------------------------------------------------------
    template <class PixelType, class AllocatorType>
    inline
    TImageView<const PixelType> makeSubImageView
        (   const TImage<PixelType, AllocatorType>& f_image,
            const vfc::CRect& f_rect);

    //-------------------------------------------------------------------------
    /// returns an image view to a mutable subimage with specified position and
    /// extent from CRect parameter
    /// @dspecref{1335}
    /// @dsphinx{TImage - makeSubImageView(image\, rect), FUNC_SW_VFC_IMAGE_VIEW_MAKE_SUB_IMAGE_VIEW_IMAGE_RECT, closed, REQ_SW_VFC_IMAGE}
    /// @sa TImage
    ///
    /// @tparam PixelType value type for pixel
    /// @tparam AllocatorType value type for allocator
    /// @param f_image reference to image
    /// @param f_rect const reference of rectangle
    ///
    /// @return constructed image view with given parameters
    //-------------------------------------------------------------------------
    template <class PixelType, class AllocatorType>
    inline
    TImageView<PixelType>       makeSubImageView
        (   TImage<PixelType, AllocatorType>& f_image,
            const vfc::CRect& f_rect);


}    // namespace vfc closed

#include "vfc/image/vfc_image.inl"

#endif // RB_VFC_IMAGE_HPP_INCLUDED
