/********************************************************************
* C O P Y R I G H T
*--------------------------------------------------------------------
* Copyright (c) 2005 by Robert Bosch GmbH. All rights reserved.
*
* This file is property of Robert Bosch GmbH. Any unauthorised copy,
* use or distribution is an offensive act against international law
* and may me prosecuted under federal law. Its content is company
* confidential.
*--------------------------------------------------------------------
* D E S C R I P T I O N
*--------------------------------------------------------------------
*   Projectname: vfc
*      Synopsis:
* Target system:
*      Compiler: VS7.1
*--------------------------------------------------------------------
* N O T E S
*--------------------------------------------------------------------
* Notes:
*--------------------------------------------------------------------
* I N I T I A L   A U T H O R   I D E N T I T Y
*--------------------------------------------------------------------
*       Name:
* Department:
*--------------------------------------------------------------------
* R E V I S I O N   I N F O R M A T I O N
*------------------------------------------------------------------*/
/*!   \file
*     \par Revision History
*     $Source: vfc_image_ranaccess.hpp $
*     $Revision: 1.11 $
*     $Author: gaj2kor $
*     $Date: 2009/02/02 08:53:04MEZ $
*     $Locker:  $
*     $Name: 0032 RC1  $
*     $State: in_work $
*/
/*******************************************************************/

#ifndef VFC_IMAGE_RANACCESS_HPP_INCLUDED
#define VFC_IMAGE_RANACCESS_HPP_INCLUDED

#include "vfc/container/vfc_carray.hpp" // TCArray
#include "vfc/core/vfc_types.hpp"       // int32_t
#include "vfc/core/vfc_algorithm.hpp"   // contiguous_fill_zero_n()
#include "vfc/image/vfc_image.hpp"      // TImageView<ValueType>


namespace vfc
{    // namespace vfc opened

    //=========================================================================
    /// @class TRandomPixelAccess
    /// @brief Image Adapter for fast random pixel access.
    /// @tparam PixelType value type of pixel
    /// @tparam MaxRowValue maximum size of internal rowstart pointer array
    /// @ingroup vfc_group_image_types
    //=========================================================================

    template <class PixelType, vfc::int32_t MaxRowValue = 512>
    class TRandomPixelAccess
    {
    public:
        static_assert(0 < MaxRowValue, "MaxRowValue must be positive");

        enum {
            MaxRows = MaxRowValue,
        };

        using value_type = PixelType;
        using pointer = PixelType*;
        using const_pointer = const PixelType*;
        using reference = PixelType&;
        using const_reference = const PixelType&;

        /// @dspec{876}     The SW component "vfc" shall construct a new random pixel access
        /// @dsphinx{TRandomPixelAccess - default constructor, FUNC_SW_VFC_RANDOM_PIXEL_ACCESS_DEFAULT_CONSTRUCTOR, closed, REQ_SW_VFC_RANDOM_PIXEL_ACCESS}
        ///                 instance with a given number of rows.
        TRandomPixelAccess(void) = default;

        /// @dspecref{1709}
        /// @dsphinx{TRandomPixelAccess - default copy constructor, FUNC_SW_VFC_RANDOM_PIXEL_ACCESS_COPY_CONSTRUCTOR, closed, REQ_SW_VFC_RANDOM_PIXEL_ACCESS}
        /// @brief Request default copy constructor for non type-changing copies.
        TRandomPixelAccess(const TRandomPixelAccess&) = default;

        /// @dspec{1709}     The SW component "vfc" shall construct a new random pixel access
        ///                  instance to access the given image.
        /// @dsphinx{TRandomPixelAccess - parametrized constructor, FUNC_SW_VFC_RANDOM_PIXEL_PARAMETRIZED_CONSTRUCTOR_IMAGE, closed, REQ_SW_VFC_RANDOM_PIXEL_ACCESS}
        /// @tparam ImageType value type of image
        /// @param image reference to an image
        /// @pre the height of the image must be smaller or equal than MaxRowValue
        template <class ImageType>
        explicit
        TRandomPixelAccess(ImageType& image)    { init(image);}

        /// @brief Request default destructor.
        ~TRandomPixelAccess() = default;

        /// @dspec{877}     The SW component "vfc" shall return the reference to the pixel at the
        ///                 given column and given row positions of the given random pixel access
        ///                 instance.
        /// @dsphinx{TRandomPixelAccess - function call operator, FUNC_SW_VFC_RANDOM_PIXEL_FUNCTION_CALL_OPERATOR, closed, REQ_SW_VFC_RANDOM_PIXEL_ACCESS}
        /// @param col value of column
        /// @param row value of row
        /// @return reference to TRandomPixelAccess
        // qacpp-4211: This non const function is needed due to overload resolution
        reference       operator()(int32_t col, int32_t row); // PRQA S 4211

        /// @dspecref{877}
        /// @dsphinx{TRandomPixelAccess - const function call operator, FUNC_SW_VFC_RANDOM_PIXEL_CONST_FUNCTION_CALL_OPERATOR, closed, REQ_SW_VFC_RANDOM_PIXEL_ACCESS}
        /// @param col value of column
        /// @param row value of row
        /// @return const reference to TRandomPixelAccess
        const_reference operator()(int32_t col, int32_t row) const;

        /// @dspec{1710}     The SW component "vfc" shall initialize the row pointers of the given
        ///                  random pixel instance to the row positions of the given image.
        /// @dsphinx{TRandomPixelAccess - init raw pointer, FUNC_SW_VFC_RANDOM_PIXEL_INIT_RAW_POINTER, closed, REQ_SW_VFC_RANDOM_PIXEL_ACCESS, REQ_SW_VFC_SECURITY_TESTS}
        /// @tparam ImageType value type of image
        /// @param image reference to an image
        /// @pre the height of the image must be smaller or equal than MaxRowValue
        template <class ImageType>
        void init (ImageType& image);

    private:
        TCArray<pointer, MaxRows>    m_rows{};
    };

    //-------------------------------------------------------------------------
    /// convenience function for TRandomPixelAccess creation.
    /// @sa TRandomPixelAccess
    ///
    /// @tparam ValueType value type as parameter for TImageView
    /// @param ValueType img reference to an image view
    ///
    /// @return constructed random pixel access with given parameter
    //-------------------------------------------------------------------------

    template <class ValueType>
    inline
    TRandomPixelAccess<ValueType>    makeRandomPixelAccess (TImageView<ValueType>& img)
    {
        return TRandomPixelAccess<ValueType>(img);
    }

}    // namespace vfc closed

#include "vfc/image/vfc_image_ranaccess.inl"

#endif //VFC_IMAGE_RANACCESS_HPP_INCLUDED
