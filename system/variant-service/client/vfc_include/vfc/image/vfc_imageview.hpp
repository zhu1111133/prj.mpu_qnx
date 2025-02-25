//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
//  Copyright (c) 2006 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
//=============================================================================
//  D E S C R I P T I O N
//-----------------------------------------------------------------------------
//       Projectname: vfc/image
//          Synopsis:
//  Target system(s):
//       Compiler(s): VS7.1
//=============================================================================
//  N O T E S
//-----------------------------------------------------------------------------
//  Notes:
//=============================================================================
//  I N I T I A L   A U T H O R   I D E N T I T Y
//-----------------------------------------------------------------------------
//        Name: zvh2hi
//  Department: CR/AEM
//=============================================================================
//  R E V I S I O N   I N F O R M A T I O N
//-----------------------------------------------------------------------------
/// @file
/// @par Revision History:
///     $Source: vfc_imageview.hpp $
///     $Revision: 1.18 $
///     $Author: Jaeger Thomas (CC-DA/ENV1) (JAT2HI) $
///     $Date: 2016/01/14 11:17:32MEZ $
///     $Locker:  $
///     $Name:  $
///     $State: in_work $
///
/// @par Review Information:
/// - Reviewed version:
/// - Type (use 'X' to mark):
///     - [ ] Formal Review
///     - [ ] Walkthrough
///     - [ ] Inspection
/// - State including date (DD.MM.YYYY)
///     - [--.--.----] Preparation
///     - [--.--.----] Review audit
///     - [--.--.----] Integration of findings
///     - [--.--.----] Test
///     - [--.--.----] Verification of integration of findings
///     - [--.--.----] Review release
/// - Responsible:
/// - Review-Document:
//=============================================================================

#ifndef VFC_IMAGEVIEW_HPP_INCLUDED
#define VFC_IMAGEVIEW_HPP_INCLUDED

#include "vfc/core/vfc_types.hpp"
#include "vfc/core/vfc_rect.hpp"   // used for makeSubImageView with CRect parameter

namespace vfc
{    // namespace vfc opened

    //=========================================================================
    /// @class TImageView
    /// @brief Image View class.
    /// @author zvh2hi
    /// @tparam PixelType value type for pixel
    /// @ingroup vfc_group_image_types
    //=========================================================================
    template <class PixelType>
    class  TImageView
    {
    public:

        using value_type = PixelType;

        using const_pointer = PixelType const *;
        using pointer = PixelType*;

        using const_reference = PixelType const &;
        using reference = PixelType&;

        using const_iterator = const_pointer;
        using iterator = pointer;

        using const_raw_iterator = const_pointer;
        using raw_iterator = pointer;

        using view_type = TImageView<PixelType>;
        using const_view_type = TImageView<const PixelType>;

    public:
        // c'tors

        /// default c'tor initialize all elements with 0
        /// @dspec{865}     The SW component "vfc" shall construct an image view where all
        ///                 dimensions and the stride is zero.
        /// @dsphinx{TImageView - default constructor, FUNC_SW_VFC_IMAGE_VIEW_DEFAULT_CONSTRUCTOR, closed, REQ_SW_VFC_IMAGE_ALGORITHM}
        TImageView(void);

        /// stores a reference to an image data block with given image metrics (data isn't copied!)
        /// @dspec{866}     The SW component "vfc" shall construct an image view with a given image
        ///                 data pointer, a given width, a given height, and a given or implied stride.
        /// @dsphinx{TImageView - parametrized constructor, FUNC_SW_VFC_IMAGE_VIEW_PARAMETRIZED_CONSTRUCTOR_IMAGE, closed, REQ_SW_VFC_IMAGE_ALGORITHM, REQ_SW_VFC_SECURITY_TESTS}
        /// @param f_data_p pointer to pixel type value
        /// @param f_width value of width
        /// @param f_height value of height
        /// @param f_stride value of stride
        TImageView(pointer f_data_p, int32_t f_width, int32_t f_height, int32_t f_stride);

        /// stores a reference to an image data block with given image metrics (data isn't copied!)
        /// @dspecref{866}
        /// @dsphinx{TImageView - parametrized constructor without stride, FUNC_SW_VFC_IMAGE_VIEW_PARAMETRIZED_CONSTRUCTOR_IMAGE_WO_STRIDE, closed, REQ_SW_VFC_IMAGE_ALGORITHM, REQ_SW_VFC_SECURITY_TESTS}
        /// @param f_data_p pointer to pixel type value
        /// @param f_width value of width
        /// @param f_height value of height
        TImageView(pointer f_data_p, int32_t f_width, int32_t f_height);

        /// template conversion c'tor, works with compatible value_types only
        /// @dspec{1362}     The SW component "vfc" shall construct an image view as a copy of
        ///                  a given image view with a possibly different pixel type.
        /// @dsphinx{TImageView - conversion constructor, FUNC_SW_VFC_IMAGE_VIEW_CONVERSION_CONSTRUCTOR, closed, REQ_SW_VFC_IMAGE_ALGORITHM}
        /// @tparam OtherValueType value type of other TImageView
        /// @param f_other reference of other image view
        /// @note only makes sense when ValueType is actually const OtherValueType
        template <class OtherValueType>
        TImageView(const TImageView<OtherValueType>& f_other);

        /// @dspecref{1362}
        /// @brief Request default copy constructor for non type-changing copies.
        /// @dsphinx{TImageView - default copy constructor, FUNC_SW_VFC_IMAGE_VIEW_DEFAULT_COPY_CONSTRUCTOR, closed, REQ_SW_VFC_IMAGE_ALGORITHM}
        TImageView(const TImageView& f_other) = default;

        /// @brief Request default destructor.
        ~TImageView() = default;

        /// @dspecref{1361}
        /// @dsphinx{TImageView - assignment operator same type, FUNC_SW_VFC_IMAGE_VIEW_ASSIGNMENT_OPERATOR_SAME_TYPE, closed, REQ_SW_VFC_IMAGE_ALGORITHM}
        /// @brief Request default assignment operator for non type-changing copies.
        TImageView& operator=(const TImageView& f_other) = default;

        /// assignment operator
        /// @dspec{1361}     The SW component "vfc" shall modify a given image view to be a copy
        ///                  of another given image view.
        /// @dsphinx{TImageView - assignment operator other type, FUNC_SW_VFC_IMAGE_VIEW_ASSIGNMENT_OPERATOR_OTHER_TYPE, closed, REQ_SW_VFC_IMAGE_ALGORITHM}
        /// @tparam OtherValueType value type of other TImageView
        /// @param f_other refernce of other image view
        template <class OtherValueType>
        TImageView& operator=(const TImageView<OtherValueType>& f_other);

        /// @dspec{1360}     The SW component "vfc" shall return a reference to the pixel at
        ///                  the given column and given row position of a given image view.
        /// @dsphinx{TImageView - function call operator, FUNC_SW_VFC_IMAGE_VIEW_FUNCTION_CALL_OPERATOR, closed, REQ_SW_VFC_IMAGE_ALGORITHM, REQ_SW_VFC_SECURITY_TESTS}
        /// \note image bounds are not checked!
        /// @param f_col value of column
        /// @param f_row value of row
        /// @returns a reference to the element at a specified location in the image.
        reference operator() (int32_t f_col, int32_t f_row) const;

        /// @dspec{1359}     The SW component "vfc" shall return the width of the given image view.
        /// @dsphinx{TImageView - getWidth(), FUNC_SW_VFC_IMAGE_VIEW_GET_WIDTH, closed, REQ_SW_VFC_IMAGE_ALGORITHM}
        /// @returns image width in pixel
        int32_t     getWidth    (void)  const    {    return m_width;}

        /// @dspec{1358}     The SW component "vfc" shall return the height of the given image view.
        /// @dsphinx{TImageView - getHeight(), FUNC_SW_VFC_IMAGE_VIEW_GET_HEIGHT, closed, REQ_SW_VFC_IMAGE_ALGORITHM}
        /// @returns image height in pixel
        int32_t     getHeight   (void)  const    {    return m_height;}

        /// @dspec{1357}     The SW component "vfc" shall return the stride parameter of the given
        ///                  image view.
        /// @dsphinx{TImageView - getStride(), FUNC_SW_VFC_IMAGE_VIEW_GET_STRIDE, closed, REQ_SW_VFC_IMAGE_ALGORITHM}
        /// @returns the stride of the image in pixel (pixel offset from one row to the next)
        int32_t     getStride   (void)  const    {    return m_stride;}

        /// @dspec{1356}     The SW component "vfc" shall return the product of the height and
        ///                  the stride parameters of the given image.
        /// @dsphinx{TImageView - getSize(), FUNC_SW_VFC_IMAGE_VIEW_GET_SIZE, closed, REQ_SW_VFC_IMAGE_ALGORITHM}
        /// @returns the raw size of the image (height*stride)
        int32_t     getSize     (void)  const    {    return getHeight()*getStride();}

        /// @dspec{1355}     The SW component "vfc" shall return a pointer to the start of the
        ///                  image data of the given image view.
        /// @dsphinx{TImageView - getSize(), FUNC_SW_VFC_IMAGE_VIEW_GET_DATA, closed, REQ_SW_VFC_IMAGE_ALGORITHM}
        /// @returns a pointer to the begin of the image data
        pointer     getData     (void)  const    {    return m_data_p;} // PRQA S 4626 # Technical debt L2 id=00c149b8654f8c6c400a-8509ce9df29f3ee5

        /// @dspec{1354}     The SW component "vfc" shall return an iterator to the first pixel
        ///                  of the given image view.
        /// @dsphinx{TImageView - begin_raw(), FUNC_SW_VFC_IMAGE_VIEW_BEGIN_RAW, closed, REQ_SW_VFC_IMAGE_ALGORITHM}
        /// @returns a random-access iterator to the first pixel in the unpadded (raw) image.
        raw_iterator    begin_raw   (void)  const   {   return getData();}

        /// @dspec{1353}     The SW component "vfc" shall return an iterator to the pixel after the
        ///                  last pixel of the given image view.
        /// @dsphinx{TImageView - end_raw(), FUNC_SW_VFC_IMAGE_VIEW_END_RAW, closed, REQ_SW_VFC_IMAGE_ALGORITHM}
        /// @returns a random-access iterator that points just beyond the last pixel of the unpadded (raw) image.
        raw_iterator    end_raw     (void)  const   {   return getData()+getSize();} // PRQA S 3705 # Technical debt L2 id=00c1c7b615dc65ca42a9-6f1a834ca1301e50 // PRQA S 2822 # Technical debt L5 id=00e48d0d451c263d4ef0-d90a53a09334a1fd

        /// sets image view parameters
        /// @dspec{1352}     The SW component "vfc" shall set the parameters of the given image
        ///                  view to the given data pointer, the given width, the given height,
        ///                  and the given or implied stride parameter values.
        /// @dsphinx{TImageView - set() without stride, FUNC_SW_VFC_IMAGE_VIEW_SET_WO_STRIDE, closed, REQ_SW_VFC_IMAGE_ALGORITHM}
        /// @param f_data_p pointer to pixel type value
        /// @param f_width value of width
        /// @param f_height value of height
        void set(pointer f_data_p, int32_t f_width, int32_t f_height)   { set( f_data_p, f_width, f_height, f_width);}

        /// sets image view parameters
        /// @dspecref{1352}
        /// @dsphinx{TImageView - set(), FUNC_SW_VFC_IMAGE_VIEW_SET, closed, REQ_SW_VFC_IMAGE_ALGORITHM, REQ_SW_VFC_SECURITY_TESTS}
        /// @param f_data_p pointer to pixel type value
        /// @param f_width value of width
        /// @param f_height value of height
        /// @param f_stride value of stride
        void set(pointer f_data_p, int32_t f_width, int32_t f_height, int32_t f_stride);

    private:
        // attributes
        pointer     m_data_p;       ///< reference image data block
        int32_t     m_width;        ///< image width
        int32_t     m_height;       ///< image heigth
        int32_t     m_stride;       ///< actual row width (may differ from image width)
    };

    // object creation

    //-------------------------------------------------------------------------
    /// returns an image view to a contiguous block of pixeldata of specified
    /// type and metric.
    /// @dspec{1706}     The SW component "vfc" shall create and return an image view instance
    ///                  with the given data pointer, the given width, the given height, and the
    ///                  given or implied stride parameter values.
    /// @dsphinx{TImageView - makeImageView(), FUNC_SW_VFC_IMAGE_VIEW_MAKE_IMAGE_VIEW, closed, REQ_SW_VFC_IMAGE_ALGORITHM}
    /// @ingroup vfc_group_image_types
    ///
    /// @tparam ValueType value type for pixel
    /// @param f_data_p pointer to pixel type value
    /// @param f_width value of width
    /// @param f_height value of height
    /// @param f_stride value of stride
    ///
    /// @return constructed image view with given parameters
    //-------------------------------------------------------------------------

    template <class ValueType>
    TImageView<ValueType>    makeImageView (ValueType* f_data_p, int32_t f_width, int32_t f_height, int32_t f_stride);

    //-------------------------------------------------------------------------
    /// returns an image view to a contiguous block of pixeldata of specified
    /// type and metric.
    /// @dspecref{1706}
    /// @dsphinx{TImageView - makeImageView() without stride, FUNC_SW_VFC_IMAGE_VIEW_MAKE_IMAGE_VIEW_WO_STRIDE, closed, REQ_SW_VFC_IMAGE_ALGORITHM}
    /// @ingroup vfc_group_image_types
    ///
    /// @tparam ValueType value type for pixel
    /// @param f_data_p pointer to pixel type value
    /// @param f_width value of width
    /// @param f_height value of height
    ///
    /// @return constructed image view with given parameters
    //-------------------------------------------------------------------------

    template <class ValueType>
    TImageView<ValueType>    makeImageView (ValueType* f_data_p, int32_t f_width, int32_t f_height);

    //-------------------------------------------------------------------------
    /// returns an image view to a subimage with specified position and extent.
    /// @dspec{1707}     The SW component "vfc" shall create and return an image view instance
    ///                  representing a rectangular area inside a given image view where the rectangle
    ///                  is specified by given x and y positions and given width and height values or
    ///                  by a given rectangle instance.
    /// @dsphinx{TImageView - makeSubImageView(), FUNC_SW_VFC_IMAGE_VIEW_MAKE_SUB_IMAGE_VIEW, closed, REQ_SW_VFC_IMAGE_ALGORITHM, REQ_SW_VFC_SECURITY_TESTS}
    /// @sa TImageView
    ///
    /// @tparam ValueType value type for pixel
    /// @param f_image reference to image view
    /// @param f_xstart value of x start coordinate
    /// @param f_ystart value of y start coordinate
    /// @param f_width value of width
    /// @param f_height value of height
    ///
    /// @return constructed image view with given parameters
    //-------------------------------------------------------------------------
    template <class ValueType>
    TImageView<ValueType>    makeSubImageView   (const TImageView<ValueType>& f_image,
                                            int32_t f_xstart, int32_t f_ystart,
                                            int32_t f_width, int32_t f_height);

    //-------------------------------------------------------------------------
    /// returns an image view to a subimage with specified position and extent.
    /// @dspecref{1707}
    /// @dsphinx{TImageView - makeSubImageView() from crect, FUNC_SW_VFC_IMAGE_VIEW_MAKE_SUB_IMAGE_VIEW_CRECT, closed, REQ_SW_VFC_IMAGE_ALGORITHM}
    /// @sa TImageView
    ///
    /// @tparam ValueType value type for pixel
    /// @param f_image reference to image view
    ///
    /// @return constructed image view with given parameters
    //-------------------------------------------------------------------------
    template <class ValueType>
    TImageView<ValueType>    makeSubImageView   (const TImageView<ValueType>& f_image,
                                            const vfc::CRect& f_rect);

}    // namespace vfc closed

#include "vfc/image/vfc_imageview.inl"

#endif //VFC_IMAGEVIEW_HPP_INCLUDED

//=============================================================================
//  R E V I S I O N   H I S T O R Y
//-----------------------------------------------------------------------------
//  $Log: vfc_imageview.hpp  $
//  Revision 1.18 2016/01/14 11:17:32MEZ Jaeger Thomas (CC-DA/ENV1) (JAT2HI)
//  - add version of vfc::makeImageView() with CRect parameter (mantis0002707)
//  Revision 1.17 2009/02/04 13:19:01MEZ gaj2kor
//  -Removal of QAC++ warnings.
//  (Mantis : 0002486)
//  Revision 1.16 2007/11/26 20:49:39IST Zitzewitz Henning von (CR/AEM5) (zvh2hi)
//  - removed dependencies to TPixelTraits (mantis1969)
//  Revision 1.15 2007/10/31 13:26:31CET vmr1kor
//  copy ctor and assop added
//  Mantis Id:- 0001709
//  Revision 1.14 2007/10/13 14:28:38IST Zitzewitz Henning von (CR/AEM5) (zvh2hi)
//  - added view_type and const_view_type (mantis1589)
//  Revision 1.13 2007/07/23 13:50:22CEST Zitzewitz Henning von (CR/AEM5) (zvh2hi)
//  - doxygen grouping (mantis1744)
//  Revision 1.12 2007/07/23 09:53:47CEST Zitzewitz Henning von (CR/AEM5) (zvh2hi)
//  - doxygen grouping (mantis1744)
//  Revision 1.11 2007/06/22 15:28:10CEST Jaeger Thomas (AE-DA/ESA3) (jat2hi)
//  - corrected redeclared function parameter names (mantis 1695)
//  - added _p suffix to pointer types (mantsi 1695)
//  Revision 1.10 2007/02/19 10:45:55CET Zitzewitz Henning von (CR/AEM5) (ZVH2HI)
//  - TImageView and TImage refactoring (mantis1432)
//  - adaption of image submodule to new error-handling (mantis1431)
//  Revision 1.9 2006/11/16 14:41:17CET Zitzewitz Henning von (CR/AEM5) (ZVH2HI)
//  - replaced tabs with 4 spaces (mantis1294)
//  Revision 1.8 2006/10/26 10:00:02CEST Zitzewitz Henning von (CR/AEM5) (ZVH2HI)
//  - added assertions to TImageView::operator() (mantis1242)
//  - replaced header/footer
//  Revision 1.7 2006/08/10 14:19:53CEST Zitzewitz Henning von (CR/AEM5) (ZVH2HI)
//  -added begin_raw(), end_raw() for STL compatibility (mantis1135)
//  Revision 1.6 2005/10/28 10:32:10CEST Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
//  -changed directory of core files to vfc\include\core\...
//  Revision 1.5 2005/10/12 10:36:03CEST Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
//  -changed subimage creation
//  Revision 1.4 2005/10/06 17:03:17CEST Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
//  Initial revision
//  Member added to project d:/MKS_Data/Projects/platform-components/ivs/algo/pc_ivs_vfc/include/vfc/image/image.pj
//  Revision 1.3 2005/09/30 15:28:50CEST zvh2hi
//  -added construction functions
//  Revision 1.2 2005/09/13 17:14:50CEST zvh2hi
//  -several changes
//=============================================================================
