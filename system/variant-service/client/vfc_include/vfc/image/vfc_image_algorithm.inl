/// @copyright Copyright (C) 2007-2021 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.


#ifndef VFC_IMAGE_ALGORITHM_INL_INCLUDED
#define VFC_IMAGE_ALGORITHM_INL_INCLUDED

#include "vfc/core/vfc_static_assert.hpp"
#include "vfc/core/vfc_assert.hpp"

#include "vfc/image/vfc_image_traits.hpp"   // used for TImageRawIteratorTraits
#include "vfc/core/vfc_math.hpp"            // used for notPositive

template <  class ImageType,
            class FunctorType>
void    vfc::for_each_pixel (   ImageType& f_img, // PRQA S 2755 # Technical debt L6 id=00c1d56df39cc6c04cec-aa88f3fb51841932 // PRQA S 4283 # Technical debt L2 id=00c188a9554495954267-9ba2f71f96431c26
                                FunctorType& f_func)
{
    using raw_iterator_type = typename TImageRawIteratorTraits<ImageType>::raw_iterator;

    raw_iterator_type rowiter   = f_img.begin_raw();
    raw_iterator_type rowend    = f_img.end_raw();

    // calc unaligned span length
    int32_t    unaligned = (f_img.getWidth()&0x0F); // PRQA S 3003 # Technical debt L2 id=00c1a1aff6b856bf481f-5e4dcf4c43e49f5f

    for (;rowiter != rowend; rowiter += f_img.getStride()) // PRQA S 4296 # Technical debt L3 id=00c1a846537b37374bf1-2c9bcb5138c58fce // PRQA S 3705 # Technical debt L2 id=01587fe619e2551e444c-065fa20fe1a2022d
    {
        raw_iterator_type coliter            = rowiter;
        raw_iterator_type colendunaligned    = rowiter + unaligned; // PRQA S 3705 # Technical debt L2 id=00c1ad7a463facac4720-081b9658a38aa894
        raw_iterator_type colend             = rowiter + f_img.getWidth(); // PRQA S 3705 # Technical debt L2 id=00c19cbb4b317f8f4f83-8824e280edbc6518

        // single step for unaligned pixels
        for(;   coliter != colendunaligned;
                ++coliter)
        {
            f_func(coliter);
        }

        // pixels are 16 aligned now
        for(;   coliter != colend;
                coliter += 16) // PRQA S 3705 # Technical debt L2 id=015809bb5c785dc94f4b-28dbba0aa7a58863
        {
            f_func(coliter);    f_func(coliter+1);  f_func(coliter+2);  f_func(coliter+3); // PRQA S 3705 # Technical debt L2 id=00c1570ac3ffc3d14bfe-8519e5f933534ca1
            f_func(coliter+4);  f_func(coliter+5);  f_func(coliter+6);  f_func(coliter+7); // PRQA S 3705 # Technical debt L2 id=00c1d10bf9e7bfb24042-74eec12e807e932f
            f_func(coliter+8);  f_func(coliter+9);  f_func(coliter+10); f_func(coliter+11); // PRQA S 3705 # Technical debt L2 id=00c149304bc38ebb4dec-9f2f4c868649df63
            f_func(coliter+12); f_func(coliter+13); f_func(coliter+14); f_func(coliter+15); // PRQA S 3705 # Technical debt L2 id=00c1fd803fe0f7764cc9-e1683460782eaa1c
        }
    }

}

template <  class Image1Type, class Image2Type,
            class FunctorType>
void    vfc::for_each_pixel    (    Image1Type& f_img1, Image2Type& f_img2, // PRQA S 2755 # Technical debt L6 id=00c16701337322ca44c5-d007b5b7b74c4142 // PRQA S 4283 # Technical debt L2 id=00c1e242543d445b4f8f-53ca64309c6e5139
                                    FunctorType& f_func)
{
    VFC_REQUIRE((f_img1.getWidth() == f_img2.getWidth())
        && (f_img1.getHeight()== f_img2.getHeight()));

    using first_raw_iterator_type = typename TImageRawIteratorTraits<Image1Type>::raw_iterator;
    using second_raw_iterator_type = typename TImageRawIteratorTraits<Image2Type>::raw_iterator;

    first_raw_iterator_type rowiter1    = f_img1.begin_raw();
    first_raw_iterator_type rowend1     = f_img1.end_raw();

    second_raw_iterator_type rowiter2    = f_img2.begin_raw();
    second_raw_iterator_type coliter2    = second_raw_iterator_type();

    // calc unaligned span length
    int32_t    unaligned = (f_img1.getWidth()&0x0F); // PRQA S 3003 # Technical debt L2 id=00c1a18419b7fcc74c2d-fdef1b1c9bdf80e7

    for (;  rowiter1 != rowend1; // PRQA S 4296 # Technical debt L3 id=00c1c77c740a30b240af-904ebf3d7314eb51
            rowiter1 += f_img1.getStride(), rowiter2 += f_img2.getStride()) // PRQA S 3705 # Technical debt L2 id=01589b4fc745f6b84d3f-483876bdc6e328c0
    {
        first_raw_iterator_type coliter1        = rowiter1;
        first_raw_iterator_type colendunaligned1= rowiter1 + unaligned; // PRQA S 3705 # Technical debt L2 id=00c1ef355c2d200f423e-2802652821128791
        first_raw_iterator_type colend1         = rowiter1 + f_img1.getWidth(); // PRQA S 3705 # Technical debt L2 id=00c17bb69f927f3145fb-1d95f8e87b856002

        coliter2        = rowiter2;

        // single step for unaligned pixels
        for(;   coliter1 != colendunaligned1;
                ++coliter1, ++coliter2)
        {
            f_func(coliter1,coliter2); // PRQA S 3803 # Technical debt L2 id=00c1ce6470bbd0814e6d-1b2a7c707efa4120
        }

        // pixels are now 16 aligned
        for(;   coliter1 != colend1;
                coliter1 += 16, coliter2 += 16) // PRQA S 3705 # Technical debt L2 id=0158bc9c225311d345fc-4a1d44f53bfb42bb
        {
            f_func( coliter1,    coliter2);    f_func( coliter1+1,  coliter2+1); // PRQA S 3803 # Technical debt L2 id=00c15d8e7a6a328c4014-e1bc85399ad7ebfd // PRQA S 3705 # Technical debt L2 id=00c1e06b1e2ea2db43da-b9741cbae61dd312
            f_func( coliter1+2,  coliter2+2);  f_func( coliter1+3,  coliter2+3); // PRQA S 3803 # Technical debt L2 id=00c1054ac54246a746d9-3cd92820898443c0 // PRQA S 3705 # Technical debt L2 id=00c19078bc6d6d324045-3001ec5cd1c58ae6
            f_func( coliter1+4,  coliter2+4);  f_func( coliter1+5,  coliter2+5); // PRQA S 3803 # Technical debt L2 id=00c1e93ae84895ae411d-c915edd70d56efdf // PRQA S 3705 # Technical debt L2 id=00c1d2f7dbef365e4468-ae429b87262b9d9e
            f_func( coliter1+6,  coliter2+6);  f_func( coliter1+7,  coliter2+7); // PRQA S 3803 # Technical debt L2 id=00c16d08c5d1fc2246ab-359879768680db2e // PRQA S 3705 # Technical debt L2 id=00c1a26ddd6b827f4a06-751427e500bc93f9
            f_func( coliter1+8,  coliter2+8);  f_func( coliter1+9,  coliter2+9); // PRQA S 3803 # Technical debt L2 id=00c1e9b9f96379fd4714-45053f9be4d458cd // PRQA S 3705 # Technical debt L2 id=00c10f50c64ea8ac4ddd-4cb75580d2c62684
            f_func( coliter1+10, coliter2+10); f_func( coliter1+11, coliter2+11); // PRQA S 3803 # Technical debt L2 id=00c1acfe10b4d0484ebf-4442724446cef3ff // PRQA S 3705 # Technical debt L2 id=00c1dd70ef505ca34a39-2a93bb74812b7959
            f_func( coliter1+12, coliter2+12); f_func( coliter1+13, coliter2+13); // PRQA S 3803 # Technical debt L2 id=00c137102a24536f4aaa-f3334d6abab0f705 // PRQA S 3705 # Technical debt L2 id=00c16eb899a3f3e24dd3-bf034d280f568514
            f_func( coliter1+14, coliter2+14); f_func( coliter1+15, coliter2+15); // PRQA S 3803 # Technical debt L2 id=00c1e975f837b5144c87-6dff59145b6a3b31 // PRQA S 3705 # Technical debt L2 id=00c155ef1bb968284e27-3c89acda71630018
        }
    }

}

template <  class Image1Type, class Image2Type, class Image3Type,
            class FunctorType>
void    vfc::for_each_pixel (   Image1Type& f_img1, Image2Type& f_img2, Image3Type& f_img3, // PRQA S 2755 # Technical debt L6 id=00c188b08edb11c04a21-0014ba6abc3cd44e // PRQA S 4283 # Technical debt L2 id=00c17470ef4363f844f4-0444331327634bd5
                                FunctorType& f_func)
{
    VFC_REQUIRE(    (f_img1.getWidth()  == f_img2.getWidth())
        &&  (f_img1.getWidth()  == f_img3.getWidth())
        &&  (f_img1.getHeight() == f_img2.getHeight())
        &&  (f_img1.getHeight() == f_img3.getHeight()));

    using first_raw_iterator_type = typename TImageRawIteratorTraits<Image1Type>::raw_iterator;
    using second_raw_iterator_type = typename TImageRawIteratorTraits<Image2Type>::raw_iterator;
    using third_raw_iterator_type = typename TImageRawIteratorTraits<Image3Type>::raw_iterator;

    first_raw_iterator_type rowiter1    = f_img1.begin_raw();
    first_raw_iterator_type rowend1     = f_img1.end_raw();

    second_raw_iterator_type rowiter2   = f_img2.begin_raw();

    third_raw_iterator_type rowiter3    = f_img3.begin_raw();

    // calc unaligned span length
    int32_t    unaligned = (f_img1.getWidth()&0x0F); // PRQA S 3003 # Technical debt L2 id=00c1d08c683261014154-fdef1b1c9bdf80e7

    for (;  rowiter1 != rowend1; // PRQA S 4296 # Technical debt L3 id=00c1fde06d27679e4c54-904ebf3d7314eb51
            rowiter1 += f_img1.getStride(), rowiter2 += f_img2.getStride(), // PRQA S 3705 # Technical debt L2 id=0158aff3295f1dae413d-a6fef6bfad67c6ad
            rowiter3 += f_img3.getStride()) // PRQA S 3705 # Technical debt L2 id=0158fcaa9155fff344b2-b7539fdf6d9a988c
    {
        first_raw_iterator_type coliter1        = rowiter1;
        first_raw_iterator_type colendunaligned1= rowiter1 + unaligned; // PRQA S 3705 # Technical debt L2 id=00c1c34eda6bad9b458a-2802652821128791
        first_raw_iterator_type colend1         = rowiter1 + f_img1.getWidth(); // PRQA S 3705 # Technical debt L2 id=00c1161826ce80b64589-1d95f8e87b856002

        second_raw_iterator_type coliter2        = rowiter2;
        third_raw_iterator_type coliter3        = rowiter3;

        // single step for unaligned pixels
        for(;   coliter1 != colendunaligned1;
                ++coliter1, ++coliter2,
                ++coliter3)
        {
            f_func(coliter1, coliter2, coliter3);
        }

        // pixels are now 16 aligned ...
        for(;   coliter1 != colend1;
                coliter1 += 16, coliter2 += 16, // PRQA S 3705 # Technical debt L2 id=0158117cf5914cbe4ac6-242615bd6e820180
                coliter3 += 16) // PRQA S 3705 # Technical debt L2 id=0158a9ee33ac897f460c-151b5a3ad4b9b1b8
        {
            f_func( coliter1,    coliter2,    coliter3);    f_func(coliter1+1,  coliter2+1,  coliter3+1); // PRQA S 3705 # Technical debt L2 id=00c11b07676a9d594921-3a6856fe85e2d9d0
            f_func( coliter1+2,  coliter2+2,  coliter3+2);  f_func(coliter1+3,  coliter2+3,  coliter3+3); // PRQA S 3705 # Technical debt L2 id=00c1425cb660c5754b6d-b5c2b8a461055263
            f_func( coliter1+4,  coliter2+4,  coliter3+4);  f_func(coliter1+5,  coliter2+5,  coliter3+5); // PRQA S 3705 # Technical debt L2 id=00c1185608efc86e4d03-29d160604e2c071f
            f_func( coliter1+6,  coliter2+6,  coliter3+6);  f_func(coliter1+7,  coliter2+7,  coliter3+7); // PRQA S 3705 # Technical debt L2 id=00c13902f66f05514030-b3dd327586c84bc3
            f_func( coliter1+8,  coliter2+8,  coliter3+8);  f_func(coliter1+9,  coliter2+9,  coliter3+9); // PRQA S 3705 # Technical debt L2 id=00c1e23ca559497d401b-9f436b1ecf1a078c
            f_func( coliter1+10, coliter2+10, coliter3+10); f_func(coliter1+11, coliter2+11, coliter3+11); // PRQA S 3705 # Technical debt L2 id=00c1d7e919a533174107-205d173caee3de10
            f_func( coliter1+12, coliter2+12, coliter3+12); f_func(coliter1+13, coliter2+13, coliter3+13); // PRQA S 3705 # Technical debt L2 id=00c189c5a896adac40f5-8f44985972add1d8
            f_func( coliter1+14, coliter2+14, coliter3+14); f_func(coliter1+15, coliter2+15, coliter3+15); // PRQA S 3705 # Technical debt L2 id=00c18a9892bd8d474505-16bbb40318d5082a
        }
    }

}

template <  class Image1Type, class Image2Type, class Image3Type,
            class Image4Type,
            class FunctorType>
void    vfc::for_each_pixel (   Image1Type& f_img1, Image2Type& f_img2, Image3Type& f_img3, // PRQA S 2755 # Technical debt L6 id=00c1b8272bff26cf470c-0014ba6abc3cd44e // PRQA S 4283 # Technical debt L2 id=00c17f0a1925d53c4230-0444331327634bd5
                                Image4Type& f_img4, // PRQA S 4283 # Technical debt L2 id=00c13c933f2dc2054167-14fa5f3d04c2d8f4
                                FunctorType& f_func)
{
    VFC_REQUIRE((f_img1.getWidth()  == f_img2.getWidth())
        &&  (f_img1.getWidth()  == f_img3.getWidth())
        &&  (f_img1.getWidth()  == f_img4.getWidth())
        &&  (f_img1.getHeight() == f_img2.getHeight())
        &&  (f_img1.getHeight() == f_img3.getHeight())
        &&  (f_img1.getHeight() == f_img4.getHeight()));
    using first_raw_iterator_type = typename TImageRawIteratorTraits<Image1Type>::raw_iterator;
    using second_raw_iterator_type = typename TImageRawIteratorTraits<Image2Type>::raw_iterator;
    using third_raw_iterator_type = typename TImageRawIteratorTraits<Image3Type>::raw_iterator;
    using fourth_raw_iterator_type = typename TImageRawIteratorTraits<Image4Type>::raw_iterator;

    first_raw_iterator_type rowiter1= f_img1.begin_raw();
    first_raw_iterator_type rowend1 = f_img1.end_raw();


    second_raw_iterator_type rowiter2   = f_img2.begin_raw();

    third_raw_iterator_type rowiter3    = f_img3.begin_raw();

    fourth_raw_iterator_type rowiter4   = f_img4.begin_raw();

    // calc unaligned span length
    int32_t    unaligned = (f_img1.getWidth()&0x0F); // PRQA S 3003 # Technical debt L2 id=00c1a839525ea9684130-fdef1b1c9bdf80e7

    for (;  rowiter1 != rowend1; // PRQA S 4296 # Technical debt L3 id=00c1b9de3d6ac2d842e8-904ebf3d7314eb51
            rowiter1 += f_img1.getStride(), rowiter2 += f_img2.getStride(), // PRQA S 3705 # Technical debt L2 id=0158eb3ac35dfb9c4081-a6fef6bfad67c6ad
            rowiter3 += f_img3.getStride(), rowiter4 += f_img4.getStride()) // PRQA S 3705 # Technical debt L2 id=0158f9218e12ecd24cec-a37f3c48634f3f8a
    {
        first_raw_iterator_type coliter1        = rowiter1;
        first_raw_iterator_type colendunaligned1= rowiter1 + unaligned; // PRQA S 3705 # Technical debt L2 id=00c1152e8d7560244a76-2802652821128791
        first_raw_iterator_type colend1         = rowiter1 + f_img1.getWidth(); // PRQA S 3705 # Technical debt L2 id=00c10d20b88d745c481b-1d95f8e87b856002

        second_raw_iterator_type coliter2        = rowiter2;
        third_raw_iterator_type  coliter3        = rowiter3;
        fourth_raw_iterator_type coliter4        = rowiter4;

        for(;    coliter1 != colendunaligned1;
                ++coliter1, ++coliter2,
                ++coliter3, ++coliter4)
        {
            f_func(coliter1, coliter2, coliter3, coliter4);
        }

        for(;   coliter1 != colend1;
                coliter1 += 16, coliter2 += 16, // PRQA S 3705 # Technical debt L2 id=0158921985f604d44dce-242615bd6e820180
                coliter3 += 16, coliter4 += 16) // PRQA S 3705 # Technical debt L2 id=015827a819f8240046fd-1575bbac4d1b4657
        {
            f_func( coliter1,    coliter2,    coliter3,    coliter4);
            f_func( coliter1+1,  coliter2+1,  coliter3+1,  coliter4+1); // PRQA S 3705 # Technical debt L2 id=00c1cdab65b79f024644-f1d87c9860ff6359
            f_func( coliter1+2,  coliter2+2,  coliter3+2,  coliter4+2); // PRQA S 3705 # Technical debt L2 id=00c1de4b7485148f427a-a33696940186040b
            f_func( coliter1+3,  coliter2+3,  coliter3+3,  coliter4+3); // PRQA S 3705 # Technical debt L2 id=00c1fd186226519b40ae-13d1a30368dcf812
            f_func( coliter1+4,  coliter2+4,  coliter3+4,  coliter4+4); // PRQA S 3705 # Technical debt L2 id=00c13e16b1fca9d6404c-c76bd8fc17c6bd21
            f_func( coliter1+5,  coliter2+5,  coliter3+5,  coliter4+5); // PRQA S 3705 # Technical debt L2 id=00c1597312f6d7c9480c-bd849140ba727b99
            f_func( coliter1+6,  coliter2+6,  coliter3+6,  coliter4+6); // PRQA S 3705 # Technical debt L2 id=00c1a757f88418634fd1-cc90fc5a9ba6d597
            f_func( coliter1+7,  coliter2+7,  coliter3+7,  coliter4+7); // PRQA S 3705 # Technical debt L2 id=00c1614775d2bb9d4a20-dfe7c145b40dc82f
            f_func( coliter1+8,  coliter2+8,  coliter3+8,  coliter4+8); // PRQA S 3705 # Technical debt L2 id=00c196fcd5c83a174352-4aa021b093af38e4
            f_func( coliter1+9,  coliter2+9,  coliter3+9,  coliter4+9); // PRQA S 3705 # Technical debt L2 id=00c12a88e25c5a604e11-5d7600bcabdad135
            f_func( coliter1+10, coliter2+10, coliter3+10, coliter4+10); // PRQA S 3705 # Technical debt L2 id=00c141ab1ebeb87b420a-7d49f8b10c6f10ff
            f_func( coliter1+11, coliter2+11, coliter3+11, coliter4+11); // PRQA S 3705 # Technical debt L2 id=00c1c6dff6a968c1448d-6b6c328ae552ecec
            f_func( coliter1+12, coliter2+12, coliter3+12, coliter4+12); // PRQA S 3705 # Technical debt L2 id=00c114ebc29b7ad04bba-8f18915bf00d6deb
            f_func( coliter1+13, coliter2+13, coliter3+13, coliter4+13); // PRQA S 3705 # Technical debt L2 id=00c1e1a511dbac304eef-08edbb62fa6cf942
            f_func( coliter1+14, coliter2+14, coliter3+14, coliter4+14); // PRQA S 3705 # Technical debt L2 id=00c1c2630e81591e4be3-51edaf1acd06207e
            f_func( coliter1+15, coliter2+15, coliter3+15, coliter4+15); // PRQA S 3705 # Technical debt L2 id=00c19ce24fde8d4d4d88-ecf6fc9d85c74891
        }
    }

}

template <  class Image1Type, class Image2Type, class Image3Type,
            class Image4Type, class Image5Type,
            class FunctorType>
void    vfc::for_each_pixel    (    Image1Type& f_img1, Image2Type& f_img2, Image3Type& f_img3, // PRQA S 2755 # Technical debt L6 id=00c167801d9e006a445b-0014ba6abc3cd44e // PRQA S 4283 # Technical debt L2 id=00c13f0c3eafe69646f0-0444331327634bd5
                                    Image4Type& f_img4, Image5Type& f_img5, // PRQA S 4283 # Technical debt L2 id=00c117c90596878443bb-cda06d51386ed96d
                                    FunctorType& f_func)
{
    // soft stop
    VFC_REQUIRE((f_img1.getWidth()  == f_img2.getWidth())
            &&  (f_img1.getWidth()  == f_img3.getWidth())
            &&  (f_img1.getWidth()  == f_img4.getWidth())
            &&  (f_img1.getWidth()  == f_img5.getWidth())
            &&  (f_img1.getHeight() == f_img2.getHeight())
            &&  (f_img1.getHeight() == f_img3.getHeight())
            &&  (f_img1.getHeight() == f_img4.getHeight())
            &&  (f_img1.getHeight() == f_img5.getHeight()));

    using first_raw_iterator_type = typename TImageRawIteratorTraits<Image1Type>::raw_iterator;
    using second_raw_iterator_type = typename TImageRawIteratorTraits<Image2Type>::raw_iterator;
    using third_raw_iterator_type = typename TImageRawIteratorTraits<Image3Type>::raw_iterator;
    using fourth_raw_iterator_type = typename TImageRawIteratorTraits<Image4Type>::raw_iterator;
    using fifth_raw_iterator_type = typename TImageRawIteratorTraits<Image5Type>::raw_iterator;

    first_raw_iterator_type rowiter1    = f_img1.begin_raw();
    first_raw_iterator_type rowend1     = f_img1.end_raw();


    second_raw_iterator_type rowiter2   = f_img2.begin_raw();

    third_raw_iterator_type rowiter3    = f_img3.begin_raw();

    fourth_raw_iterator_type rowiter4   = f_img4.begin_raw();

    fifth_raw_iterator_type rowiter5    = f_img5.begin_raw();

    // calc unaligned span length
    int32_t    unaligned = (f_img1.getWidth()&0x0F); // PRQA S 3003 # Technical debt L2 id=00c1df3323f06c4f40fa-fdef1b1c9bdf80e7

    for (;      rowiter1 != rowend1; // PRQA S 4296 # Technical debt L3 id=00c1ce51baa585e840ff-904ebf3d7314eb51
                rowiter1 += f_img1.getStride(), rowiter2 += f_img2.getStride(), // PRQA S 3705 # Technical debt L2 id=0158db0ad103fb844789-a6fef6bfad67c6ad
                rowiter3 += f_img3.getStride(), rowiter4 += f_img4.getStride(), // PRQA S 3705 # Technical debt L2 id=0158910e11adb11d48c6-f05451c684451074
                rowiter5 += f_img5.getStride()) // PRQA S 3705 # Technical debt L2 id=01585cfd2359dee141c9-2fab9318d3cf6c66
    {
        first_raw_iterator_type coliter1        = rowiter1;
        first_raw_iterator_type colendunaligned1= rowiter1 + unaligned; // PRQA S 3705 # Technical debt L2 id=00c1cf05f92ea2f04754-2802652821128791
        first_raw_iterator_type colend1         = rowiter1 + f_img1.getWidth(); // PRQA S 3705 # Technical debt L2 id=00c1bd9e66d502c943f6-1d95f8e87b856002

        second_raw_iterator_type coliter2        = rowiter2;
        third_raw_iterator_type  coliter3        = rowiter3;
        fourth_raw_iterator_type coliter4        = rowiter4;
        fifth_raw_iterator_type  coliter5        = rowiter5;

        for(;   coliter1 != colendunaligned1;
                ++coliter1, ++coliter2,
                ++coliter3, ++coliter4,
                ++coliter5)
        {
            f_func(coliter1, coliter2, coliter3, coliter4, coliter5);
        }

        for(;   coliter1 != colend1;
                coliter1 += 16, coliter2 += 16, // PRQA S 3705 # Technical debt L2 id=0158ce7240cb897540c5-242615bd6e820180
                coliter3 += 16, coliter4 += 16, // PRQA S 3705 # Technical debt L2 id=015875c751f6d15f4c46-cc7a35c093b49b91
                coliter5 += 16) // PRQA S 3705 # Technical debt L2 id=0158e5baab34c63445ef-b701c55a925d78ac
        {
            f_func(coliter1,    coliter2,    coliter3,    coliter4,     coliter5    );
            f_func(coliter1+1,  coliter2+1,  coliter3+1,  coliter4+1,   coliter5+1  ); // PRQA S 3705 # Technical debt L2 id=00c1665ac2dc380a4960-5c3b4d05a49d3e98
            f_func(coliter1+2,  coliter2+2,  coliter3+2,  coliter4+2,   coliter5+2  ); // PRQA S 3705 # Technical debt L2 id=00c19b508bccade44d5c-2a5233cb56081f18
            f_func(coliter1+3,  coliter2+3,  coliter3+3,  coliter4+3,   coliter5+3  ); // PRQA S 3705 # Technical debt L2 id=00c13a429d1a7d144a9a-f01de3ebb8e08096
            f_func(coliter1+4,  coliter2+4,  coliter3+4,  coliter4+4,   coliter5+4  ); // PRQA S 3705 # Technical debt L2 id=00c155433fec0a61443d-3922d334a73f9ada
            f_func(coliter1+5,  coliter2+5,  coliter3+5,  coliter4+5,   coliter5+5  ); // PRQA S 3705 # Technical debt L2 id=00c1abe41ff28e124b37-41d1ee8fdc6979b9
            f_func(coliter1+6,  coliter2+6,  coliter3+6,  coliter4+6,   coliter5+6  ); // PRQA S 3705 # Technical debt L2 id=00c19d10e80f55f84502-93fe8ce02f08b3a3
            f_func(coliter1+7,  coliter2+7,  coliter3+7,  coliter4+7,   coliter5+7  ); // PRQA S 3705 # Technical debt L2 id=00c161bb427db6474c9b-3a562a48e58fdaf8
            f_func(coliter1+8,  coliter2+8,  coliter3+8,  coliter4+8,   coliter5+8  ); // PRQA S 3705 # Technical debt L2 id=00c18f43741de2384ff4-d26262d4e5b6f665
            f_func(coliter1+9,  coliter2+9,  coliter3+9,  coliter4+9,   coliter5+9  ); // PRQA S 3705 # Technical debt L2 id=00c156daafd7b6c946fa-40518b059d7e7e72
            f_func(coliter1+10, coliter2+10, coliter3+10, coliter4+10,  coliter5+10 ); // PRQA S 3705 # Technical debt L2 id=00c11f735173d2af4f6e-880bd4c1252fdea0
            f_func(coliter1+11, coliter2+11, coliter3+11, coliter4+11,  coliter5+11 ); // PRQA S 3705 # Technical debt L2 id=00c1e5996b7690234ab7-6a89523f33de70b0
            f_func(coliter1+12, coliter2+12, coliter3+12, coliter4+12,  coliter5+12 ); // PRQA S 3705 # Technical debt L2 id=00c198dbf01f61d14d54-63de660cf2bddc56
            f_func(coliter1+13, coliter2+13, coliter3+13, coliter4+13,  coliter5+13 ); // PRQA S 3705 # Technical debt L2 id=00c1e55e746363174303-5ebb353f71beda9f
            f_func(coliter1+14, coliter2+14, coliter3+14, coliter4+14,  coliter5+14 ); // PRQA S 3705 # Technical debt L2 id=00c1aab3e495c28e43f2-1049b19ae4447bf0
            f_func(coliter1+15, coliter2+15, coliter3+15, coliter4+15,  coliter5+15 ); // PRQA S 3705 # Technical debt L2 id=00c1affa6910c2be464b-1b4ac540a9ac6b29
        }
    }

}

template <  class Image1Type, class Image2Type, class Image3Type,
            class Image4Type, class Image5Type, class Image6Type,
            class FunctorType>
void    vfc::for_each_pixel    (    Image1Type& f_img1, Image2Type& f_img2, Image3Type& f_img3, // PRQA S 2755 # Technical debt L6 id=00c1e5badcfaf02140c1-0014ba6abc3cd44e // PRQA S 4283 # Technical debt L2 id=00c142a7b106a9844eba-0444331327634bd5
                                    Image4Type& f_img4, Image5Type& f_img5, Image6Type& f_img6, // PRQA S 4283 # Technical debt L2 id=00c1ee3c6b3ac27e49f0-25a1ef18680ad60d
                                    FunctorType& f_func)
{
    // soft stop
    VFC_REQUIRE((f_img1.getWidth()  == f_img2.getWidth())
            &&  (f_img1.getWidth()  == f_img3.getWidth())
            &&  (f_img1.getWidth()  == f_img4.getWidth())
            &&  (f_img1.getWidth()  == f_img5.getWidth())
            &&  (f_img1.getWidth()  == f_img6.getWidth())
            &&  (f_img1.getHeight() == f_img2.getHeight())
            &&  (f_img1.getHeight() == f_img3.getHeight())
            &&  (f_img1.getHeight() == f_img4.getHeight())
            &&  (f_img1.getHeight() == f_img5.getHeight())
            &&  (f_img1.getHeight() == f_img6.getHeight()));

    using first_raw_iterator_type = typename TImageRawIteratorTraits<Image1Type>::raw_iterator;
    using second_raw_iterator_type = typename TImageRawIteratorTraits<Image2Type>::raw_iterator;
    using third_raw_iterator_type = typename TImageRawIteratorTraits<Image3Type>::raw_iterator;
    using fourth_raw_iterator_type = typename TImageRawIteratorTraits<Image4Type>::raw_iterator;
    using fifth_raw_iterator_type = typename TImageRawIteratorTraits<Image5Type>::raw_iterator;
    using sixth_raw_iterator_type = typename TImageRawIteratorTraits<Image6Type>::raw_iterator;

    first_raw_iterator_type rowiter1    = f_img1.begin_raw();
    first_raw_iterator_type rowend1     = f_img1.end_raw();


    second_raw_iterator_type rowiter2   = f_img2.begin_raw();

    third_raw_iterator_type rowiter3    = f_img3.begin_raw();

    fourth_raw_iterator_type rowiter4   = f_img4.begin_raw();

    fifth_raw_iterator_type rowiter5    = f_img5.begin_raw();

    sixth_raw_iterator_type rowiter6    = f_img6.begin_raw();

    // calc unaligned span length
    int32_t    unaligned = (f_img1.getWidth()&0x0F); // PRQA S 3003 # Technical debt L2 id=00c128c7be9cefa144b8-fdef1b1c9bdf80e7

    for (;      rowiter1 != rowend1; // PRQA S 4296 # Technical debt L3 id=00c167a0021b3dee4f41-904ebf3d7314eb51
                rowiter1 += f_img1.getStride(), rowiter2 += f_img2.getStride(), // PRQA S 3705 # Technical debt L2 id=01581ee68105b20f45cf-a6fef6bfad67c6ad
                rowiter3 += f_img3.getStride(), rowiter4 += f_img4.getStride(), // PRQA S 3705 # Technical debt L2 id=01580a5abc82ee6f4cca-f05451c684451074
                rowiter5 += f_img5.getStride(), rowiter6 += f_img6.getStride()) // PRQA S 3705 # Technical debt L2 id=01586cfd026227e04aac-bcbd53bdce4c0d9f
    {
        first_raw_iterator_type coliter1        = rowiter1;
        first_raw_iterator_type colendunaligned1= rowiter1 + unaligned; // PRQA S 3705 # Technical debt L2 id=00c1392ab0d66de048c2-2802652821128791
        first_raw_iterator_type colend1         = rowiter1 + f_img1.getWidth(); // PRQA S 3705 # Technical debt L2 id=00c1131683e6bb374a7c-1d95f8e87b856002

        second_raw_iterator_type coliter2        = rowiter2;
        third_raw_iterator_type coliter3        = rowiter3;
        fourth_raw_iterator_type coliter4        = rowiter4;
        fifth_raw_iterator_type coliter5        = rowiter5;
        sixth_raw_iterator_type coliter6        = rowiter6;

        for(;   coliter1 != colendunaligned1;
                ++coliter1, ++coliter2,
                ++coliter3, ++coliter4,
                ++coliter5, ++coliter6)
        {
            f_func(coliter1, coliter2, coliter3, coliter4, coliter5, coliter6);
        }

        for(;   coliter1 != colend1;
                coliter1 += 16, coliter2 += 16, // PRQA S 3705 # Technical debt L2 id=01587af47d7ce89540f6-242615bd6e820180
                coliter3 += 16, coliter4 += 16, // PRQA S 3705 # Technical debt L2 id=01581e776761504c4e8a-cc7a35c093b49b91
                coliter5 += 16, coliter6 += 16) // PRQA S 3705 # Technical debt L2 id=015827bc7b4183914b0b-fe4043490733810d
        {
            f_func( coliter1,    coliter2,    coliter3,    coliter4,    coliter5,    coliter6    );
            f_func( coliter1+1,  coliter2+1,  coliter3+1,  coliter4+1,  coliter5+1,  coliter6+1  ); // PRQA S 3705 # Technical debt L2 id=00c1d0b7b73278c14822-081381ac1eb1e63a
            f_func( coliter1+2,  coliter2+2,  coliter3+2,  coliter4+2,  coliter5+2,  coliter6+2  ); // PRQA S 3705 # Technical debt L2 id=00c158cfc538a67c45ba-2b88d56f1bd32358
            f_func( coliter1+3,  coliter2+3,  coliter3+3,  coliter4+3,  coliter5+3,  coliter6+3  ); // PRQA S 3705 # Technical debt L2 id=00c1ae54db2dff6448d3-f48f0e920ec16866
            f_func( coliter1+4,  coliter2+4,  coliter3+4,  coliter4+4,  coliter5+4,  coliter6+4  ); // PRQA S 3705 # Technical debt L2 id=00c1000ef0e8c1dc49e2-c7de710143e7c0f9
            f_func( coliter1+5,  coliter2+5,  coliter3+5,  coliter4+5,  coliter5+5,  coliter6+5  ); // PRQA S 3705 # Technical debt L2 id=00c139901ed713ee44f7-5bed421e3adedda3
            f_func( coliter1+6,  coliter2+6,  coliter3+6,  coliter4+6,  coliter5+6,  coliter6+6  ); // PRQA S 3705 # Technical debt L2 id=00c11a276ff9596e4706-a354a82efcf9077b
            f_func( coliter1+7,  coliter2+7,  coliter3+7,  coliter4+7,  coliter5+7,  coliter6+7  ); // PRQA S 3705 # Technical debt L2 id=00c1e2646035aa0445cd-6a1b26c47567eb52
            f_func( coliter1+8,  coliter2+8,  coliter3+8,  coliter4+8,  coliter5+8,  coliter6+8  ); // PRQA S 3705 # Technical debt L2 id=00c1be6059545eef4b5a-029c0e95b9a1c2fd
            f_func( coliter1+9,  coliter2+9,  coliter3+9,  coliter4+9,  coliter5+9,  coliter6+9  ); // PRQA S 3705 # Technical debt L2 id=00c17eb03cf60fa54b1d-df6ba710356d169a
            f_func( coliter1+10, coliter2+10, coliter3+10, coliter4+10, coliter5+10, coliter6+10 ); // PRQA S 3705 # Technical debt L2 id=00c10f982a32e51c4090-4446a9f282275cc5
            f_func( coliter1+11, coliter2+11, coliter3+11, coliter4+11, coliter5+11, coliter6+11 ); // PRQA S 3705 # Technical debt L2 id=00c103cbb59319be4c21-7f05c03819aaf318
            f_func( coliter1+12, coliter2+12, coliter3+12, coliter4+12, coliter5+12, coliter6+12 ); // PRQA S 3705 # Technical debt L2 id=00c1815fafbc19b44227-f02b86337fd33083
            f_func( coliter1+13, coliter2+13, coliter3+13, coliter4+13, coliter5+13, coliter6+13 ); // PRQA S 3705 # Technical debt L2 id=00c12b29c71274a34da8-8561c25376dda7eb
            f_func( coliter1+14, coliter2+14, coliter3+14, coliter4+14, coliter5+14, coliter6+14 ); // PRQA S 3705 # Technical debt L2 id=00c18cef460d52254a59-b0d12b848ae78c2c
            f_func( coliter1+15, coliter2+15, coliter3+15, coliter4+15, coliter5+15, coliter6+15 ); // PRQA S 3705 # Technical debt L2 id=00c17db06fe390ff4263-eceffa0b1efab0b1
        }
    }

}

template <class ImageType, class FunctorType>
void    vfc::for_each_pixel_backward    (ImageType& f_img, FunctorType& f_func) // PRQA S 4283 # Technical debt L2 id=00c199f90490eaba41cd-e749dd6f03c9b206
{
    if (vfc::notPositive(f_img.getSize()))
    {
        return; // early return if size would lead to invalid pointers
    }

    using raw_iterator_type = typename TImageRawIteratorTraits<ImageType>::raw_iterator;

    // qacpp-3705-R4: This is pointer arithmetic because the iterator happens to be a raw pointer.
    // A valid pointer is ensured (either at runtime or by assertion) before calculation happens.
    raw_iterator_type rowiter = f_img.getData() + f_img.getSize() - (f_img.getStride() - f_img.getWidth()) - 1; // PRQA S 3705 # R4
    raw_iterator_type rowend    = rowiter-f_img.getSize(); // PRQA S 3705 # Technical debt L2 id=00c1e15d06663dbe4022-06198c36fd7df4de

    // calc unaligned span length
    int32_t    unaligned = (f_img.getWidth()&0x0F); // PRQA S 3003 # Technical debt L2 id=00c1bbf8e02aeb464c61-5e4dcf4c43e49f5f

    for (;  rowiter != rowend; // PRQA S 4296 # Technical debt L3 id=00c167e2c10729664143-9d0da2b940bf13de
            rowiter -= f_img.getStride()) // PRQA S 3705 # Technical debt L2 id=0158583f0f270b3e461d-c9f4b07755869b72
    {
        raw_iterator_type coliter         = rowiter;
        raw_iterator_type colendunaligned = rowiter - unaligned; // PRQA S 3705 # Technical debt L2 id=00c171349cd23d5a4c6e-e77cdee83874f2f1
        raw_iterator_type colend          = rowiter - f_img.getWidth(); // PRQA S 3705 # Technical debt L2 id=00c1e15792b5f8a44683-97d2c15b68f05050

        for(;   coliter != colendunaligned;
                --coliter) // PRQA S 2933 # Technical debt L5 id=00e4213e8b2e63994ae1-52d6510c1006c9f8
        {
            f_func(coliter);
        }

        for(;   coliter != colend;
                coliter -= 16) // PRQA S 2933 # Technical debt L5 id=00e49c48df7bc3ae4622-98732d16c8c542e5 // PRQA S 3705 # Technical debt L2 id=01583edaa73215ad4003-43d797bb29676ac4
        {
            f_func(coliter);    f_func(coliter-1);  f_func(coliter-2);  f_func(coliter-3); // PRQA S 3705 # Technical debt L2 id=00c1bf6a29b875b7423e-36b26fa564f8b07e
            f_func(coliter-4);  f_func(coliter-5);  f_func(coliter-6);  f_func(coliter-7); // PRQA S 3705 # Technical debt L2 id=00c120324c341a6a4823-eb499bf10b66d1a7
            f_func(coliter-8);  f_func(coliter-9);  f_func(coliter-10); f_func(coliter-11); // PRQA S 3705 # Technical debt L2 id=00c10dada7bfb9d54367-d34b30754a945e8d
            f_func(coliter-12); f_func(coliter-13); f_func(coliter-14); f_func(coliter-15); // PRQA S 3705 # Technical debt L2 id=00c1d79717be62c640c4-79482a1a901ffe8f
        }
    }

}

template <class Image1Type, class Image2Type, class FunctorType>
void    vfc::for_each_pixel_backward    (Image1Type& f_img1, Image2Type& f_img2, FunctorType& f_func) // PRQA S 2755 # Technical debt L6 id=00c1f487793ef7dc4fd5-9dca5f9ce0980ea1 // PRQA S 4283 # Technical debt L2 id=00c1494c73c1c92f44ee-02f6741a7adc15ef
{
    VFC_REQUIRE ((f_img1.getWidth()  == f_img2.getWidth())
            &&  (f_img1.getHeight() == f_img2.getHeight()));

    if (vfc::notPositive(f_img1.getSize()))
    {
        return; // early return if size would lead to invalid pointers
    }
    using first_raw_iterator_type = typename TImageRawIteratorTraits<Image1Type>::raw_iterator;
    using second_raw_iterator_type = typename TImageRawIteratorTraits<Image2Type>::raw_iterator;

    // qacpp-3705-R4: This is pointer arithmetic because the iterator happens to be a raw pointer.
    // A valid pointer is ensured (either at runtime or by assertion) before calculation happens.
    first_raw_iterator_type rowiter1 = f_img1.getData() + f_img1.getSize() - (f_img1.getStride() - f_img1.getWidth()) - 1; // PRQA S 3705 # R4
    first_raw_iterator_type rowend1     = rowiter1-f_img1.getSize(); // PRQA S 3705 # Technical debt L2 id=00c100ec028400b345af-7373fa0952bf1268

    second_raw_iterator_type rowiter2 = f_img2.getData() + f_img2.getSize() - (f_img2.getStride() - f_img2.getWidth()) - 1; // PRQA S 3705 # R4

    // calc unaligned span length
    int32_t    unaligned = (f_img1.getWidth()&0x0F); // PRQA S 3003 # Technical debt L2 id=00c1b62f52c2dfd44d5a-fdef1b1c9bdf80e7

    for (;  rowiter1 != rowend1; // PRQA S 4296 # Technical debt L3 id=00c1ccaa47f66ae849a8-904ebf3d7314eb51
            rowiter1 -= f_img1.getStride(), rowiter2 -= f_img2.getStride()) // PRQA S 3705 # Technical debt L2 id=01583c8ca82f2fbe4466-6589dd868198cf4c
    {
        first_raw_iterator_type coliter1        = rowiter1;
        first_raw_iterator_type colendunaligned1= rowiter1 - unaligned; // PRQA S 3705 # Technical debt L2 id=00c1164dfe7872a84e73-721dad2d897f0a55
        first_raw_iterator_type colend1         = rowiter1 - f_img1.getWidth(); // PRQA S 3705 # Technical debt L2 id=00c1a0dc8c576e8644b7-ced922eaca53c387

        second_raw_iterator_type coliter2        = rowiter2;

        for(;   coliter1 != colendunaligned1;
                --coliter1, --coliter2)
        {
            f_func( coliter1, coliter2);
        }

        for(;   coliter1 != colend1;
                coliter1 -= 16, coliter2 -= 16) // PRQA S 3705 # Technical debt L2 id=01588eb1a56e2e5a40a4-91da5342c15ce224
        {
            f_func( coliter1,    coliter2);    f_func( coliter1-1,  coliter2-1); // PRQA S 3705 # Technical debt L2 id=00c1cc31bb7a0ead4cc1-9040cde3d253f697
            f_func( coliter1-2,  coliter2-2);  f_func( coliter1-3,  coliter2-3); // PRQA S 3705 # Technical debt L2 id=00c1a598269c0cd64f77-ab2fb185b0918413
            f_func( coliter1-4,  coliter2-4);  f_func( coliter1-5,  coliter2-5); // PRQA S 3705 # Technical debt L2 id=00c1fa0b0b623ea848a4-ae4ef2c6a04ebdad
            f_func( coliter1-6,  coliter2-6);  f_func( coliter1-7,  coliter2-7); // PRQA S 3705 # Technical debt L2 id=00c1c89a6f18786b4646-b749e2bfccd13eaf
            f_func( coliter1-8,  coliter2-8);  f_func( coliter1-9,  coliter2-9); // PRQA S 3705 # Technical debt L2 id=00c17a5d9d6f6a304ce1-0b422a6d78238d36
            f_func( coliter1-10, coliter2-10); f_func( coliter1-11, coliter2-11); // PRQA S 3705 # Technical debt L2 id=00c14c67e0e9da3c4243-676825dd9011479b
            f_func( coliter1-12, coliter2-12); f_func( coliter1-13, coliter2-13); // PRQA S 3705 # Technical debt L2 id=00c1d031d5e21ae14de1-f83a473b1b436a75
            f_func( coliter1-14, coliter2-14); f_func( coliter1-15, coliter2-15); // PRQA S 3705 # Technical debt L2 id=00c176bfe8d8c2fa448e-78191640488041d7
        }
    }
}

template <  vfc::int32_t SkipValue,
            class ImageType,
            class FunctorType>
void    vfc::for_each_nth_pixel (   ImageType& f_img, // PRQA S 4283 # Technical debt L2 id=00c1e0a462c223c04f50-c3e607290ddbe428
                                    FunctorType& f_func)
{
    //SkipValue should greater than 0
    VFC_STATIC_ASSERT(SkipValue > 0);

    using raw_iterator_type = typename TImageRawIteratorTraits<ImageType>::raw_iterator;

    raw_iterator_type rowiter   = f_img.begin_raw();
    raw_iterator_type rowend    = f_img.end_raw();

    // calc unaligned span length
    const int32_t rowskip = SkipValue * f_img.getStride();

    for (;  rowiter < rowend;
            rowiter += rowskip) // PRQA S 3705 # Technical debt L2 id=01585b1004460e5e4fa6-eb4129c1d564624c
    {
        raw_iterator_type coliter = rowiter;
        raw_iterator_type colend  = rowiter + f_img.getWidth(); // PRQA S 3705 # Technical debt L2 id=00c15cc8945c4b65470c-8824e280edbc6518

        for(;   coliter < colend;
                coliter += SkipValue) // PRQA S 3705 # Technical debt L2 id=01581f3b5d1305f344b3-b423b5f7645e7779
        {
            f_func(coliter);
        }
    }
}

template <  vfc::int32_t SkipValue,
            class Image1Type, class Image2Type,
            class FunctorType>
void    vfc::for_each_nth_pixel (   Image1Type& f_img1, Image2Type& f_img2, // PRQA S 4283 # Technical debt L2 id=00c1d778ea04a1ab43e8-f6ab4fd67b06867d
                                    FunctorType& f_func)
{
    //SkipValue should greater than 0
    VFC_STATIC_ASSERT(SkipValue > 0);

    VFC_REQUIRE((f_img1.getWidth() == f_img2.getWidth())
            &&  (f_img1.getHeight() == f_img2.getHeight()));
    using first_raw_iterator_type = typename TImageRawIteratorTraits<Image1Type>::raw_iterator;
    using second_raw_iterator_type = typename TImageRawIteratorTraits<Image2Type>::raw_iterator;

    first_raw_iterator_type rowiter1    = f_img1.begin_raw();
    first_raw_iterator_type rowend1     = f_img1.end_raw();

    const    int32_t rowskip1 = SkipValue * f_img1.getStride();

    second_raw_iterator_type rowiter2   = f_img2.begin_raw();

    const    int32_t rowskip2 = SkipValue * f_img2.getStride();

    for (;  rowiter1 < rowend1;
            rowiter1 += rowskip1, rowiter2 += rowskip2) // PRQA S 3705 # Technical debt L2 id=01583911eafb59f04521-5df5891aec859b2e
    {
        first_raw_iterator_type coliter1 = rowiter1;
        first_raw_iterator_type colend1  = rowiter1 + f_img1.getWidth(); // PRQA S 3705 # Technical debt L2 id=00c1d930f9c6566b4b7f-1d95f8e87b856002

        second_raw_iterator_type coliter2= rowiter2;

        for(;   coliter1 < colend1;
                coliter1 += SkipValue, coliter2 += SkipValue) // PRQA S 3705 # Technical debt L2 id=01587a4b222bc8034a2f-6101242e6445c574
        {
            f_func(coliter1,coliter2);
        }
    }

}

template <  vfc::int32_t SkipValue,
            class Image1Type, class Image2Type, class Image3Type,
            class FunctorType>
void    vfc::for_each_nth_pixel (   Image1Type& f_img1, Image2Type& f_img2, Image3Type& f_img3, // PRQA S 2755 # Technical debt L6 id=00c1db4248e6cc6f4c4a-c25722c0a1a2935d // PRQA S 4283 # Technical debt L2 id=00c15e72ed30e69043b7-20f46837320312f3
                                    FunctorType& f_func)
{
    //SkipValue should be greater than 0
    VFC_STATIC_ASSERT(SkipValue > 0);

    VFC_REQUIRE((f_img1.getWidth()  == f_img2.getWidth())
        &&  (f_img1.getWidth()  == f_img3.getWidth())
        &&  (f_img1.getHeight() == f_img2.getHeight())
        &&  (f_img1.getHeight() == f_img3.getHeight()));
    using first_raw_iterator_type = typename TImageRawIteratorTraits<Image1Type>::raw_iterator;
    using second_raw_iterator_type = typename TImageRawIteratorTraits<Image2Type>::raw_iterator;
    using third_raw_iterator_type = typename TImageRawIteratorTraits<Image3Type>::raw_iterator;

    first_raw_iterator_type rowiter1    = f_img1.begin_raw();
    first_raw_iterator_type rowend1     = f_img1.end_raw();

    const int32_t rowskip1 = SkipValue * f_img1.getStride();

    second_raw_iterator_type rowiter2    = f_img2.begin_raw();

    const int32_t rowskip2 = SkipValue * f_img2.getStride();

    third_raw_iterator_type rowiter3    = f_img3.begin_raw();

    const int32_t rowskip3 = SkipValue * f_img3.getStride();

    for (;  rowiter1 < rowend1;
            rowiter1 += rowskip1, rowiter2 += rowskip2, // PRQA S 3705 # Technical debt L2 id=015824341a56d279407e-69f294ad338ab905
            rowiter3 += rowskip3) // PRQA S 3705 # Technical debt L2 id=015802115a82d72247c0-4b8208a4520cf445
    {
        first_raw_iterator_type coliter1= rowiter1;
        first_raw_iterator_type colend1    = rowiter1 + f_img1.getWidth(); // PRQA S 3705 # Technical debt L2 id=00c1a392474e53404f90-1d95f8e87b856002

        second_raw_iterator_type coliter2= rowiter2;
        third_raw_iterator_type coliter3= rowiter3;

        for(;   coliter1 < colend1;
                coliter1 += SkipValue, coliter2 += SkipValue, // PRQA S 3705 # Technical debt L2 id=015887933153a2f345f9-edea14e92d6b2cef
                coliter3 += SkipValue) // PRQA S 3705 # Technical debt L2 id=015847cc7ef9a63e4d86-2f93689b109d0b6d
        {
            f_func( coliter1, coliter2, coliter3);
        }
    }
}

template    <   vfc::int32_t SkipValue,
                class Image1Type, class Image2Type, class Image3Type,
                class Image4Type,
                class FunctorType>
void    vfc::for_each_nth_pixel (   Image1Type& f_img1, Image2Type& f_img2, Image3Type& f_img3, // PRQA S 2755 # Technical debt L6 id=00c185317acd12e841d6-c25722c0a1a2935d // PRQA S 4283 # Technical debt L2 id=00c1720dec5369a0468c-20f46837320312f3
                                    Image4Type& f_img4, // PRQA S 4283 # Technical debt L2 id=00c15034f15f7a354e40-14fa5f3d04c2d8f4
                                    FunctorType& f_func)
{
    //SkipValue should greater than 0
    VFC_STATIC_ASSERT(SkipValue > 0);

    VFC_REQUIRE ((f_img1.getWidth()  == f_img2.getWidth())
        && (f_img1.getWidth()  == f_img3.getWidth())
        && (f_img1.getWidth()  == f_img4.getWidth())
        && (f_img1.getHeight() == f_img2.getHeight())
        && (f_img1.getHeight() == f_img3.getHeight())
        && (f_img1.getHeight() == f_img4.getHeight()));
    using first_raw_iterator_type = typename TImageRawIteratorTraits<Image1Type>::raw_iterator;
    using second_raw_iterator_type = typename TImageRawIteratorTraits<Image2Type>::raw_iterator;
    using third_raw_iterator_type = typename TImageRawIteratorTraits<Image3Type>::raw_iterator;
    using fourth_raw_iterator_type = typename TImageRawIteratorTraits<Image4Type>::raw_iterator;

    first_raw_iterator_type rowiter1    = f_img1.begin_raw();
    first_raw_iterator_type rowend1        = f_img1.end_raw();

    const int32_t rowskip1 = SkipValue * f_img1.getStride();

    second_raw_iterator_type rowiter2    = f_img2.begin_raw();

    const int32_t rowskip2 = SkipValue * f_img2.getStride();

    third_raw_iterator_type rowiter3    = f_img3.begin_raw();

    const int32_t rowskip3 = SkipValue * f_img3.getStride();

    fourth_raw_iterator_type rowiter4    = f_img4.begin_raw();

    const int32_t rowskip4 = SkipValue * f_img4.getStride();

    for (;  rowiter1 < rowend1;
            rowiter1 += rowskip1, rowiter2 += rowskip2, // PRQA S 3705 # Technical debt L2 id=0158b3ef8ad854c7452b-69f294ad338ab905
            rowiter3 += rowskip3, rowiter4 += rowskip4) // PRQA S 3705 # Technical debt L2 id=01587a91c276a3e64d1b-b46be7395ee04790
    {
        first_raw_iterator_type coliter1    = rowiter1;
        first_raw_iterator_type colend1     = rowiter1 + f_img1.getWidth(); // PRQA S 3705 # Technical debt L2 id=00c11c534629a406435f-1d95f8e87b856002

        second_raw_iterator_type coliter2= rowiter2;
        third_raw_iterator_type coliter3= rowiter3;
        fourth_raw_iterator_type coliter4= rowiter4;

        for(;   coliter1 < colend1;
                coliter1 += SkipValue, coliter2 += SkipValue, // PRQA S 3705 # Technical debt L2 id=015801ea60dcbd574947-edea14e92d6b2cef
                coliter3 += SkipValue, coliter4 += SkipValue) // PRQA S 3705 # Technical debt L2 id=0158856b23f8a5f44bb9-ccd5c7ede83d4557
        {
            f_func( coliter1, coliter2, coliter3, coliter4);
        }
    }

}

template    <   class ImageType,
                class FunctorType>
void    vfc::for_each_pixel_xy  (   ImageType&      f_img, // PRQA S 2755 # Technical debt L6 id=00c1d32d49b01a494ea4-d03eea7317194b37 // PRQA S 4283 # Technical debt L2 id=00c1eede259c785b4f8a-9acabbc772eda50a
                                    FunctorType&    f_func,
                                    int32_t f_xOffset_i32, int32_t f_yOffset_i32)
{
    using raw_iterator_type = typename TImageRawIteratorTraits<ImageType>::raw_iterator;

    raw_iterator_type rowiter   = f_img.begin_raw();
    const raw_iterator_type rowend    = f_img.end_raw();

    // calc unaligned span length
    const int32_t unaligned = (f_img.getWidth()&0x0F); // PRQA S 3003 # Technical debt L2 id=00c10a66d6f527614724-129e19eea1e802ba

    int32_t x = f_xOffset_i32;
    int32_t y = f_yOffset_i32;

    for (;  rowiter != rowend; // PRQA S 4296 # Technical debt L3 id=00c1a5ca251c8cb54d46-9d0da2b940bf13de
            rowiter += f_img.getStride(), ++y) // PRQA S 3705 # Technical debt L2 id=0158e3963b7f061e4f95-9f594e1235b27044
    {
        raw_iterator_type coliter               = rowiter;
        const raw_iterator_type colendunaligned = rowiter + unaligned; // PRQA S 3705 # Technical debt L2 id=00c1c6855c0c3ab44825-ba7314bb18324e16
        const raw_iterator_type colend          = rowiter + f_img.getWidth(); // PRQA S 3705 # Technical debt L2 id=00c1087bfbc107114504-0901d8a620c6d07d

        x = f_xOffset_i32;

        for(;   coliter != colendunaligned;
                ++coliter, ++x)
        {
            f_func( x, y, coliter);
        }

        for(;   coliter != colend;
                coliter += 16, x += 16) // PRQA S 3705 # Technical debt L2 id=0158f48dc6e79e734c66-4bf1493fc8d04182
        {
            f_func( x,    y, coliter);    f_func( x+1,  y, coliter+1); // PRQA S 3705 # Technical debt L2 id=00c14e1a7075ac554963-fb8c488909876e97
            f_func( x+2,  y, coliter+2);  f_func( x+3,  y, coliter+3); // PRQA S 3705 # Technical debt L2 id=00c1ce638962758c43af-2a8696971e1cdfbf
            f_func( x+4,  y, coliter+4);  f_func( x+5,  y, coliter+5); // PRQA S 3705 # Technical debt L2 id=00c1b822b3e7346d4ec4-af4451349a511c91
            f_func( x+6,  y, coliter+6);  f_func( x+7,  y, coliter+7); // PRQA S 3705 # Technical debt L2 id=00c14fdf79613ed746f4-43791292ad43a481
            f_func( x+8,  y, coliter+8);  f_func( x+9,  y, coliter+9); // PRQA S 3705 # Technical debt L2 id=00c199bd86a2952c48fb-fda38ae80ca1be8a
            f_func( x+10, y, coliter+10); f_func( x+11, y, coliter+11); // PRQA S 3705 # Technical debt L2 id=00c132999886708a47bf-b7f66c11c686e94a
            f_func( x+12, y, coliter+12); f_func( x+13, y, coliter+13); // PRQA S 3705 # Technical debt L2 id=00c1a50b9d84a95a4adb-f46fb2c36eeb0f66
            f_func( x+14, y, coliter+14); f_func( x+15, y, coliter+15); // PRQA S 3705 # Technical debt L2 id=00c195a3987453e945eb-11ea7fe9a6349540
        }
    }

}

template    <   class Image1Type, class Image2Type,
                class FunctorType>
void    vfc::for_each_pixel_xy  (   Image1Type&     f_img1, Image2Type& f_img2, // PRQA S 2755 # Technical debt L6 id=00c1c15563ac79ca4eec-b26b17ea640a2df2 // PRQA S 4283 # Technical debt L2 id=00c12d48f29ec20440fe-060279f811bd5c3e
                                    FunctorType&    f_func,
                                    int32_t f_xOffset1_i32, int32_t f_yOffset1_i32,
                                    int32_t f_xOffset2_i32, int32_t f_yOffset2_i32)
{
    VFC_REQUIRE ((f_img1.getWidth()  == f_img2.getWidth())
            &&  (f_img1.getHeight() == f_img2.getHeight()));
    using first_raw_iterator_type = typename TImageRawIteratorTraits<Image1Type>::raw_iterator;
    using second_raw_iterator_type = typename TImageRawIteratorTraits<Image2Type>::raw_iterator;

    first_raw_iterator_type rowiter1    = f_img1.begin_raw();
    first_raw_iterator_type rowend1     = f_img1.end_raw();

    second_raw_iterator_type rowiter2    = f_img2.begin_raw();

    // calc unaligned span length
    int32_t    unaligned = (f_img1.getWidth()&0x0F); // PRQA S 3003 # Technical debt L2 id=00c1872473c8e7b64944-fdef1b1c9bdf80e7

    int32_t x1 = f_xOffset1_i32;
    int32_t y1 = f_yOffset1_i32;
    int32_t x2 = f_xOffset2_i32;
    int32_t y2 = f_yOffset2_i32;

    for (;  rowiter1 != rowend1; // PRQA S 4296 # Technical debt L3 id=00c14498aca921f04c24-904ebf3d7314eb51
            rowiter1 += f_img1.getStride(), rowiter2 += f_img2.getStride(), ++y1, ++y2) // PRQA S 3705 # Technical debt L2 id=0158295cd888a86a4245-d45a950efa1fd55b
    {
        first_raw_iterator_type coliter1        = rowiter1;
        first_raw_iterator_type colendunaligned1= rowiter1 + unaligned; // PRQA S 3705 # Technical debt L2 id=00c19672de2edff74788-2802652821128791
        first_raw_iterator_type colend1         = rowiter1 + f_img1.getWidth(); // PRQA S 3705 # Technical debt L2 id=00c177405964bf544330-1d95f8e87b856002

        second_raw_iterator_type coliter2        = rowiter2;

        x1 = f_xOffset1_i32;
        x2 = f_xOffset2_i32;

        // single step for unaligned pixels
        for(;   coliter1 != colendunaligned1;
                ++coliter1, ++coliter2,  ++x1, ++x2)
        {
            f_func(x1, y1, x2, y2, coliter1, coliter2); // PRQA S 3803 # Technical debt L2 id=00c1729e481d2e8e424b-4299844ed7f694ab
        }

        // pixels are now 16 aligned
        for(;   coliter1 != colend1;
                coliter1 += 16, coliter2 += 16, x1 += 16, x2 += 16) // PRQA S 3705 # Technical debt L2 id=0158d3616d697e834dcf-f665a9b87b252325
        {
            f_func( x1,    y1, x2,    y2, coliter1,    coliter2);    f_func( x1+1,  y1, x2+1,  y2, coliter1+1,  coliter2+1); // PRQA S 3803 # Technical debt L2 id=00c16dab969396704243-f833b3099841b93e // PRQA S 3705 # Technical debt L2 id=00c14e220f8f44434005-f460513005f8c771
            f_func( x1+2,  y1, x2+2,  y2, coliter1+2,  coliter2+2);  f_func( x1+3,  y1, x2+3,  y2, coliter1+3,  coliter2+3); // PRQA S 3803 # Technical debt L2 id=00c1161ea860daa341e6-9743e00d1bf49d26 // PRQA S 3705 # Technical debt L2 id=00c1080d79c16e1f466d-3daf6b7d8284eca5
            f_func( x1+4,  y1, x2+4,  y2, coliter1+4,  coliter2+4);  f_func( x1+5,  y1, x2+5,  y2, coliter1+5,  coliter2+5); // PRQA S 3803 # Technical debt L2 id=00c1ca1427b049134b31-7ce8e173fc7a9ce4 // PRQA S 3705 # Technical debt L2 id=00c113db0b20566f440c-2d3b163a53f0d3b1
            f_func( x1+6,  y1, x2+6,  y2, coliter1+6,  coliter2+6);  f_func( x1+7,  y1, x2+7,  y2, coliter1+7,  coliter2+7); // PRQA S 3803 # Technical debt L2 id=00c10227ed921f3c4eb8-52904a0b2df3e182 // PRQA S 3705 # Technical debt L2 id=00c1522d94a19886430d-9f6e008bf1e6dfe7
            f_func( x1+8,  y1, x2+8,  y2, coliter1+8,  coliter2+8);  f_func( x1+9,  y1, x2+9,  y2, coliter1+9,  coliter2+9); // PRQA S 3803 # Technical debt L2 id=00c141342599cec1423d-ae4c773e83f0d5f1 // PRQA S 3705 # Technical debt L2 id=00c1e82b01a42efe4364-b7b8b703c693bfaf
            f_func( x1+10, y1, x2+10, y2, coliter1+10, coliter2+10); f_func( x1+11, y1, x2+11, y2, coliter1+11, coliter2+11); // PRQA S 3803 # Technical debt L2 id=00c16965f77caf994330-34dd4f4d62dffed3 // PRQA S 3705 # Technical debt L2 id=00c18e88201d159e4f12-7e54d065e28a58bf
            f_func( x1+12, y1, x2+12, y2, coliter1+12, coliter2+12); f_func( x1+13, y1, x2+13, y2, coliter1+13, coliter2+13); // PRQA S 3803 # Technical debt L2 id=00c1a1c948ca20084410-56b5855bc3187687 // PRQA S 3705 # Technical debt L2 id=00c133ded4a9c1d540eb-c998269faa419d4a
            f_func( x1+14, y1, x2+14, y2, coliter1+14, coliter2+14); f_func( x1+15, y1, x2+15, y2, coliter1+15, coliter2+15); // PRQA S 3803 # Technical debt L2 id=00c1bffcb2db1e954793-3289e0872c1b4963 // PRQA S 3705 # Technical debt L2 id=00c159bb36fce4ca4614-f5ba5091d869fa8f
        }
    }

}

template    <   class Image1Type, class Image2Type, class Image3Type,
                class FunctorType>
void    vfc::for_each_pixel_xy  (   Image1Type&     f_img1, Image2Type& f_img2, Image3Type& f_img3, // PRQA S 2755 # Technical debt L6 id=00c1618e0cc8f8754200-9973e8f95200e633 // PRQA S 4283 # Technical debt L2 id=00c13a8fc495feca4788-c7d6eb75d7deda8a
                                    FunctorType&    f_func,
                                    int32_t f_xOffset1_i32, int32_t f_yOffset1_i32,
                                    int32_t f_xOffset2_i32, int32_t f_yOffset2_i32,
                                    int32_t f_xOffset3_i32, int32_t f_yOffset3_i32)
{
    VFC_REQUIRE (    (f_img1.getWidth()  == f_img2.getWidth())
        &&  (f_img1.getWidth()  == f_img3.getWidth())
        &&  (f_img1.getHeight() == f_img2.getHeight())
        &&  (f_img1.getHeight() == f_img3.getHeight())    );
    using first_raw_iterator_type = typename TImageRawIteratorTraits<Image1Type>::raw_iterator;
    using second_raw_iterator_type = typename TImageRawIteratorTraits<Image2Type>::raw_iterator;
    using third_raw_iterator_type = typename TImageRawIteratorTraits<Image3Type>::raw_iterator;

    first_raw_iterator_type rowiter1    = f_img1.begin_raw();
    first_raw_iterator_type rowend1     = f_img1.end_raw();

    second_raw_iterator_type rowiter2    = f_img2.begin_raw();

    third_raw_iterator_type rowiter3    = f_img3.begin_raw();

    // calc unaligned span length
    int32_t    unaligned = (f_img1.getWidth()&0x0F); // PRQA S 3003 # Technical debt L2 id=00c14872f5a3c2434cb0-fdef1b1c9bdf80e7

    int32_t x1 = f_xOffset1_i32;
    int32_t y1 = f_yOffset1_i32;
    int32_t x2 = f_xOffset2_i32;
    int32_t y2 = f_yOffset2_i32;
    int32_t x3 = f_xOffset3_i32;
    int32_t y3 = f_yOffset3_i32;

    for (;  rowiter1 != rowend1; // PRQA S 4296 # Technical debt L3 id=00c1e490cb974d8a4459-904ebf3d7314eb51
            rowiter1 += f_img1.getStride(), rowiter2 += f_img2.getStride(), rowiter3 += f_img3.getStride(), // PRQA S 3705 # Technical debt L2 id=0158cb7ca1aab2b14342-7526cb9ade62a6a6
            ++y1, ++y2, ++y3)
    {
        first_raw_iterator_type coliter1        = rowiter1;
        first_raw_iterator_type colendunaligned1= rowiter1 + unaligned; // PRQA S 3705 # Technical debt L2 id=00c1ae8fda2c83624acd-2802652821128791
        first_raw_iterator_type colend1         = rowiter1 + f_img1.getWidth(); // PRQA S 3705 # Technical debt L2 id=00c16935e63fdd89423f-1d95f8e87b856002

        second_raw_iterator_type coliter2        = rowiter2;
        third_raw_iterator_type coliter3        = rowiter3;

        x1 = f_xOffset1_i32;
        x2 = f_xOffset2_i32;
        x3 = f_xOffset3_i32;

        // single step for unaligned pixels
        for(;   coliter1 != colendunaligned1;
                ++coliter1, ++coliter2, ++coliter3,
                ++x1, ++x2, ++x3)
        {
            f_func(x1, y1, x2, y2, x3, y3, coliter1, coliter2, coliter3);
        }

        // pixels are now 16 aligned
        for(;   coliter1 != colend1;
                coliter1 += 16, coliter2 += 16, coliter3 += 16, // PRQA S 3705 # Technical debt L2 id=0158af2d288f341a4564-d3b50c42a255a4c5
                x1 += 16, x2 += 16, x3 += 16)
        {
            f_func( x1,    y1, x2,    y2, x3,    y3,  coliter1,    coliter2,    coliter3);
            f_func( x1+1,  y1, x2+1,  y2, x3+1,  y3,  coliter1+1,  coliter2+1,  coliter3+1); // PRQA S 3705 # Technical debt L2 id=00c1f0d6d5333ab1472c-fbdcca0d8ba57365
            f_func( x1+2,  y1, x2+2,  y2, x3+2,  y3,  coliter1+2,  coliter2+2,  coliter3+2); // PRQA S 3705 # Technical debt L2 id=00c169bc2973cf914a7b-dc777800d5d99a8d
            f_func( x1+3,  y1, x2+3,  y2, x3+3,  y3,  coliter1+3,  coliter2+3,  coliter3+3); // PRQA S 3705 # Technical debt L2 id=00c18aa5693ed5e043cf-5c6d947ce1d49c79
            f_func( x1+4,  y1, x2+4,  y2, x3+4,  y3,  coliter1+4,  coliter2+4,  coliter3+4); // PRQA S 3705 # Technical debt L2 id=00c1b5d0fb41512647e6-bdb916e52107eea3
            f_func( x1+5,  y1, x2+5,  y2, x3+5,  y3,  coliter1+5,  coliter2+5,  coliter3+5); // PRQA S 3705 # Technical debt L2 id=00c1d9870814128a4c0e-aa369c0ee6f157f5
            f_func( x1+6,  y1, x2+6,  y2, x3+6,  y3,  coliter1+6,  coliter2+6,  coliter3+6); // PRQA S 3705 # Technical debt L2 id=00c1eb9e30ae3cc84edf-a8013d227f03b78f
            f_func( x1+7,  y1, x2+7,  y2, x3+7,  y3,  coliter1+7,  coliter2+7,  coliter3+7); // PRQA S 3705 # Technical debt L2 id=00c1f3631b955fad47b7-7c4ea676058b2617
            f_func( x1+8,  y1, x2+8,  y2, x3+8,  y3,  coliter1+8,  coliter2+8,  coliter3+8); // PRQA S 3705 # Technical debt L2 id=00c194e2095727484ab9-a28a33fae94576a6
            f_func( x1+9,  y1, x2+9,  y2, x3+9,  y3,  coliter1+9,  coliter2+9,  coliter3+9); // PRQA S 3705 # Technical debt L2 id=00c18395522dd5d345c3-ec0175c85617ea50
            f_func( x1+10, y1, x2+10, y2, x3+10, y3,  coliter1+10, coliter2+10, coliter3+10); // PRQA S 3705 # Technical debt L2 id=00c1cc1958622c0f40ab-5ddf8385bb2ed20a
            f_func( x1+11, y1, x2+11, y2, x3+11, y3,  coliter1+11, coliter2+11, coliter3+11); // PRQA S 3705 # Technical debt L2 id=00c139855504578c4444-19f55e3107ef8888
            f_func( x1+12, y1, x2+12, y2, x3+12, y3,  coliter1+12, coliter2+12, coliter3+12); // PRQA S 3705 # Technical debt L2 id=00c1c60b641af9784c47-fab57f5ae62b8675
            f_func( x1+13, y1, x2+13, y2, x3+13, y3,  coliter1+13, coliter2+13, coliter3+13); // PRQA S 3705 # Technical debt L2 id=00c1de4dad7e12da44a5-621f86d1da9cea2a
            f_func( x1+14, y1, x2+14, y2, x3+14, y3,  coliter1+14, coliter2+14, coliter3+14); // PRQA S 3705 # Technical debt L2 id=00c145972643a2054282-ab6c33d60df55316
            f_func( x1+15, y1, x2+15, y2, x3+15, y3,  coliter1+15, coliter2+15, coliter3+15); // PRQA S 3705 # Technical debt L2 id=00c136b9277df83f4aad-858515484148e0bd
        }
    }

}

#endif // VFC_IMAGE_ALGORITHM_INL_INCLUDED
