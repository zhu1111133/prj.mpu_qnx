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
*     $Source: vfc_image_ranaccess.inl $
*     $Revision: 1.9 $
*     $Author: Jaeger Thomas (CC-DA/ENV1) (JAT2HI) $
*     $Date: 2012/12/18 08:27:33MEZ $
*     $Locker:  $
*     $Name:  $
*     $State: in_work $
*/
/*******************************************************************/

#ifndef VFC_IMAGE_RANACCESS_INL_INCLUDED
#define VFC_IMAGE_RANACCESS_INL_INCLUDED

template <class PixelType, vfc::int32_t MaxRowValue> template <class ImageType>
void vfc::TRandomPixelAccess<PixelType,MaxRowValue>::init (ImageType& image) // PRQA S 4283 # Technical debt L2 id=00c1440e30b3db3946c1-7733b93318880eb9
{
    // cache image height
    const int32_t height = image.getHeight();

    // check bounds
    VFC_REQUIRE2(height <= MaxRows, "image height must be smaller than MaxRowValue");

    // grab first row
    int32_t    rowiter = 0;
    pointer imgiter = image.getData();

    // fill row array with rowstarts
    for (rowiter=0; rowiter < height; ++rowiter, imgiter += image.getStride()) // PRQA S 3705 # Technical debt L2 id=015846bb91d7f11f4738-405bd0afc48f9df2
    {
        m_rows[rowiter] = imgiter;
    }

    // reset remaining rows
    const uint32_t numFillRows = static_cast<uint32_t>(MaxRows) - static_cast<uint32_t>(height); // positive by precondition
    vfc::contiguous_fill_zero_n(&(m_rows[height]), numFillRows);
}

template <class PixelType, vfc::int32_t MaxRowValue>
auto
vfc::TRandomPixelAccess<PixelType,MaxRowValue>::operator()(vfc::int32_t col, vfc::int32_t row) -> reference
{
    pointer ptr = m_rows[row];
    VFC_REQUIRE2(nullptr != ptr, "Invalid row index given, row pointer has no valid entry.");
    return ptr[col];
}

template <class PixelType, vfc::int32_t MaxRowValue>
auto
vfc::TRandomPixelAccess<PixelType,MaxRowValue>::operator()(vfc::int32_t col, vfc::int32_t row) const -> const_reference
{
    pointer ptr = m_rows[row];
    VFC_REQUIRE2(nullptr != ptr, "Invalid row index given, row pointer has no valid entry.");
    return ptr[col];
}

#endif //VFC_IMAGE_RANACCESS_INL_INCLUDED
