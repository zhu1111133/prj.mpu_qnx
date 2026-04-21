/*
 * Copyright (c) 2013 - 2023 Cadence Design Systems, Inc. ALL RIGHTS RESERVED.
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 * THE SOFTWARE.
 */

#ifndef XI_CORE_API_H__
#define XI_CORE_API_H__

#include <stdint.h>
#include <stdlib.h>
#include <stddef.h>

#include "xi_config_api.h"
#include "xi_tile_manager.h"
#include "xi_tile3d_manager.h"

/* data type definitions to avoid MISRAC violations */
typedef float 		float32_t;
typedef double 		double64_t;

/* library information */
XI_API__ char XI_BUILD_CORE_ID[];
XI_API__ char XI_BUILD_ERROR_LEVEL[];
XI_API__ char XI_BUILD_FEATURES_STR[];

/* Math constants */

#define XI_PI   3.14159265358979323846
#define XI_PI_F 3.14159265358979323846f

/* compiler-specific macro */

#if defined __GNUC__
#  define XI_INLINE_OR_DIE static inline __attribute__ ((always_inline))
#  define XI_NOINLINE __attribute__ ((noinline))
#  define XI_ALIGNED(alignment) __attribute__((aligned(alignment)))
#else
#  define XI_INLINE_OR_DIE static
#  define XI_NOINLINE
#  define XI_ALIGNED(alignment)
#endif

/* IVP library data types */

typedef int32_t XI_ERR_TYPE;
typedef uint8_t xi_bool;

typedef int16_t XI_Q0_15;
typedef int16_t XI_Q5_10;
typedef int16_t XI_Q6_9;
typedef int16_t XI_Q7_8;
typedef int16_t XI_Q8_7;
typedef int16_t XI_Q12_3;
typedef int16_t XI_Q13_2;

typedef int32_t XI_Q0_31;
typedef int32_t XI_Q1_30;
typedef int32_t XI_Q11_20;
typedef int32_t XI_Q12_19;
typedef int32_t XI_Q13_18;
typedef int32_t XI_Q15_16;
typedef int32_t XI_Q16_15;
typedef int32_t XI_Q22_9;
typedef int32_t XI_Q28_3;

typedef XI_Q0_15 XI_Q15;
typedef XI_Q0_31 XI_Q31;
typedef uint16_t XI_Q0_16;
typedef uint16_t XI_Q11_5;
typedef uint16_t XI_Q6_10;




typedef struct {
    int16_t x;
    int16_t y;
} xi_point;

typedef struct {
    int32_t x;
    int32_t y;
} xi_point32;

typedef struct {
    XI_Q16_15 x;
    XI_Q16_15 y;
} xi_point_fpt;

typedef struct {
    float32_t x;
    float32_t y;
} xi_point_f;

typedef struct {
    uint16_t width;
    uint16_t height;
} xi_size;

typedef struct {
    float32_t a11;
    float32_t a12;
    float32_t a21;
    float32_t a22;
    float32_t xt;
    float32_t yt;
} xi_affine;

typedef struct {
    XI_Q13_18 a11;
    XI_Q13_18 a12;
    XI_Q13_18 a21;
    XI_Q13_18 a22;
    XI_Q13_18 xt;
    XI_Q13_18 yt;
} xi_affine_fpt;

typedef struct {
    float32_t a11;
    float32_t a12;
    float32_t a13;
    float32_t a21;
    float32_t a22;
    float32_t a23;
    float32_t a31;
    float32_t a32;
    float32_t a33;
} xi_perspective;

typedef struct {
    XI_Q13_18 a11;
    XI_Q13_18 a12;
    XI_Q13_18 a13;
    XI_Q13_18 a21;
    XI_Q13_18 a22;
    XI_Q13_18 a23;
    XI_Q13_18 a31;
    XI_Q13_18 a32;
    XI_Q13_18 a33;
} xi_perspective_fpt;

typedef struct {
    int16_t x;
    int16_t y;
    uint16_t width;
    uint16_t height;
} xi_rect;

typedef struct {
    int16_t x;
    int16_t y;
    uint16_t width;
    uint16_t height;
    XI_Q5_10 angle;
} xi_rotated_rect;

typedef struct {
    float32_t x;
    float32_t y;
    float32_t width;
    float32_t height;
    float32_t angle;
} xi_rotated_rect_f;

typedef struct
{
    int32_t M00;
    int64_t M10;
    int64_t M01;
    int64_t M11;
    int64_t M20;
    int64_t M02;
} xi_moments;

typedef struct XI_ALIGNED(XI_KEYPOINT_ALIGNMENT)
{
    int32_t x;
    int32_t y;
    float32_t   strength;
    float32_t   scale;
    float32_t   orientation;
    int32_t tracking_status;
    float32_t   error;
} xi_keypoint;

typedef struct
{
    XI_Q13_18 rho;
    XI_Q13_18 theta;
} xi_line_polar_fpt;

typedef struct
{
    uint32_t  size;   // number of pyramid levels
    float32_t     scale;
    xi_tile **levels; // array of pyramid levels
} xi_pyramid, *xi_pPyramid;
#define XI_HAS_PYRAMID 1

typedef struct _CheckSamePoint_param
{
	int32_t thresh;
	int32_t num_same_pt;
	int32_t num_new_pt;
	float32_t scale_w;
	float32_t scale_h;
}CheckSamePoint_param_t;

typedef  XI_ERR_TYPE (*PFTYPE0)(const xi_array *in0, const xi_array *in1, const xi_array *out0);
typedef  XI_ERR_TYPE (*PFTYPE1)(const xi_array *in0, const xi_array *in1, const xi_array *out0, XI_Q0_16 value);
typedef  XI_ERR_TYPE (*PFTYPE2)(const xi_array *in0, const xi_array *out0, const uint8_t* data);
typedef  XI_ERR_TYPE (*PFTYPE3)(const xi_array *in0, const xi_array *out0, const uint16_t* data);

/* Error codes */

#define XI_ERR_OK               0   // no error
#define XI_ERR_IALIGNMENT       1   // input alignment requirements are not satisfied
#define XI_ERR_OALIGNMENT       2   // output alignment requirements are not satisfied
#define XI_ERR_MALIGNMENT       3   // same modulo alignment requirement is not satisfied
#define XI_ERR_BADARG           4   // arguments are somehow invalid
#define XI_ERR_MEMLOCAL         5   // tile is not placed in local memory
#define XI_ERR_INPLACE          6   // inplace operation is not supported
#define XI_ERR_EDGE             7   // edge extension size is too small
#define XI_ERR_DATASIZE         8   // input/output tile size is too small or too big or otherwise inconsistent
#define XI_ERR_TMPSIZE          9   // temporary tile size is too small or otherwise inconsistent
#define XI_ERR_KSIZE            10  // filer kernel size is not supported
#define XI_ERR_NORM             11  // invalid normalization divisor or shift value
#define XI_ERR_COORD            12  // invalid coordinates
#define XI_ERR_BADTRANSFORM     13  // the transform is singular or otherwise invalid
#define XI_ERR_NULLARG          14  // one of required arguments is null
#define XI_ERR_THRESH_INVALID   15  // threshold value is somehow invalid
#define XI_ERR_SCALE            16  // provided scale factor is not supported
#define XI_ERR_OVERFLOW         17  // tile size can lead to sum overflow
#define XI_ERR_NOTIMPLEMENTED   18  // the requested functionality is absent in current version
#define XI_ERR_CHANNEL_INVALID  19  // invalid channel number
#define XI_ERR_DATATYPE         20  // argument has invalid data type
#define XI_ERR_NO_VARIANT       21  // No suitable variant found for the function

#define XI_ERR_LAST             21

/* non-fatal errors */

#define XI_ERR_POOR_DECOMPOSITION  1024 // computed transform decomposition can produce visual artifacts
#define XI_ERR_OUTOFTILE           1025 // arguments or results are out of tile
#define XI_ERR_OBJECTLOST          1026 // tracked object is lost
#define XI_ERR_RANSAC_NOTFOUND     1027 // there is no found appropriate model for RANSAC
#define XI_ERR_REPLAY              1028 // function has to be called again for completion


/* helper macro */

#  define XI_SIMD_WIDTH XCHAL_IVPN_SIMD_WIDTH

#define XI_ALIGN_VAL(val, pow2) (((val) + ((pow2) - 1)) & ~((pow2) - 1))
#define XI_ALIGN_VALN(val) XI_ALIGN_VAL((val), XI_SIMD_WIDTH)


/* temporary space requirement for xiSort */
#if XCHAL_HAVE_VISION_HISTOGRAM
#   define XI_SORT_TMP_SIZE 0                                        // use vector registers only
#else
#   define XI_SORT_TMP_SIZE (XI_SIMD_WIDTH * 256 + XI_SIMD_WIDTH)    // SIMD_WIDTH histograms by 256 bins + 32 for pointer alignment inside optimized function
#endif


/* error code to text conversion */
XI_API__ const char* xiErrStr(XI_ERR_TYPE code);


/* setting tile to constant value */
XI_API__ XI_ERR_TYPE xiFillTile_I8 (xi_array const *dst, int32_t value, xi_bool fill_edge_extension XI_DEFAULT(true));
XI_API__ XI_ERR_TYPE xiFillTile_I16(xi_array const *dst, int32_t value, xi_bool fill_edge_extension XI_DEFAULT(true));
#define xiFillArray_I8(dst, value)  xiFillTile_I8 ((dst), (value), 0)
#define xiFillArray_I16(dst, value) xiFillTile_I16((dst), (value), 0)

/* copying one tile to another  */
XI_API__ XI_ERR_TYPE xiCopyTile    (xi_array const *src, xi_array const *dst, xi_bool copy_edge_extension XI_DEFAULT(true));
#define xiCopyArray(src, dst) xiCopyTile((src), (dst), 0)


/* exchange tile data  */
XI_API__ XI_ERR_TYPE xiSwapTiles(xi_array const * t1 /*inout*/, xi_array const * t2 /*inout*/, xi_bool with_edge_extension XI_DEFAULT(false));
#define xiSwapArrays(t1, t2) xiSwapTiles((t1), (t2), 0)


/* finding min and max value and their locations */
XI_API__ XI_ERR_TYPE xiMinMaxLoc_U8  (xi_array const *src, uint32_t *min_value, uint32_t *max_value, xi_point* min_loc, xi_point* max_loc);
XI_API__ XI_ERR_TYPE xiMinMaxLoc_U8A2(xi_array const *src, uint32_t *min_value, uint32_t *max_value, xi_point* min_loc, xi_point* max_loc);
XI_API__ XI_ERR_TYPE xiMinMaxLoc_S16 (xi_array const *src, int32_t *min_value, int32_t *max_value, xi_point* min_loc, xi_point* max_loc);
XI_API__ XI_ERR_TYPE xiMinMaxLoc_S16A(xi_array const *src, int32_t *min_value, int32_t *max_value, xi_point* min_loc, xi_point* max_loc);


/* finding min value and its location */
XI_API__ XI_ERR_TYPE xiMinLoc_U8  (xi_array const *src, uint32_t *min_value, xi_point *min_loc);
XI_API__ XI_ERR_TYPE xiMinLoc_U8A2(xi_array const *src, uint32_t *min_value, xi_point *min_loc);
XI_API__ XI_ERR_TYPE xiMinLoc_S16 (xi_array const *src, int32_t  *min_value, xi_point *min_loc);
XI_API__ XI_ERR_TYPE xiMinLoc_S16A(xi_array const *src, int32_t  *min_value, xi_point *min_loc);


/* finding max value and its location */
XI_API__ XI_ERR_TYPE xiMaxLoc_U8  (xi_array const *src, uint32_t* max_value, xi_point* max_loc);
XI_API__ XI_ERR_TYPE xiMaxLoc_U8A2(xi_array const *src, uint32_t* max_value, xi_point* max_loc);
XI_API__ XI_ERR_TYPE xiMaxLoc_S16 (xi_array const *src, int32_t*      max_value, xi_point* max_loc);
XI_API__ XI_ERR_TYPE xiMaxLoc_S16A(xi_array const *src, int32_t*      max_value, xi_point* max_loc);


/* calculating Min and Max values */
XI_API__ XI_ERR_TYPE xiRMinMax_U8  (xi_array const *src, uint32_t *minval, uint32_t *maxval);
XI_API__ XI_ERR_TYPE xiRMinMax_U8A2(xi_array const *src, uint32_t *minval, uint32_t *maxval);
XI_API__ XI_ERR_TYPE xiRMinMax_S16 (xi_array const *src, int32_t  *minval, int32_t  *maxval);
XI_API__ XI_ERR_TYPE xiRMinMax_S16A(xi_array const *src, int32_t  *minval, int32_t  *maxval);

XI_API__ XI_ERR_TYPE xiRMinMax2_S16 (xi_array const *src, int32_t *minval0, int32_t *minval1, int32_t *maxval0, int32_t *maxval1);
XI_API__ XI_ERR_TYPE xiRMinMax2_S16A(xi_array const *src, int32_t *minval0, int32_t *minval1, int32_t *maxval0, int32_t *maxval1);


/* gather locations of the specific value */
XI_API__ XI_ERR_TYPE xiGatherLocationsEQ_I8     (xi_tile const *src, xi_array *locations, int32_t *count, int32_t value);
XI_API__ XI_ERR_TYPE xiGatherLocationsEQ_I16    (xi_tile const *src, xi_array *locations, int32_t *count, int32_t value);
XI_API__ XI_ERR_TYPE xiGatherNextLocationsEQ_I8 (xi_tile const *src, xi_point start_loc, xi_array *locations, int32_t *count, int32_t value);
XI_API__ XI_ERR_TYPE xiGatherNextLocationsEQ_I16(xi_tile const *src, xi_point start_loc, xi_array *locations, int32_t *count, int32_t value);

/* gather locations of the specific value */
XI_API__ XI_ERR_TYPE xiGatherLocationsGE_I8     (xi_tile const *src, xi_array *locations, int32_t* count, int32_t value);
XI_API__ XI_ERR_TYPE xiGatherLocationsGE_I16    (xi_tile const *src, xi_array *locations, int32_t* count, int32_t value);
XI_API__ XI_ERR_TYPE xiGatherNextLocationsGE_I8 (xi_tile const *src, xi_point start_loc, xi_array *locations, int32_t* count, int32_t value);
XI_API__ XI_ERR_TYPE xiGatherNextLocationsGE_I16(xi_tile const *src, xi_point start_loc, xi_array *locations, int32_t* count, int32_t value);


/* mean and standard deviation */
XI_API__ XI_ERR_TYPE xiMeanStdDev_U8 (xi_array const *src, XI_Q8_7*   mean, float32_t* stddev);
XI_API__ XI_ERR_TYPE xiMeanStdDev_S16(xi_array const *src, XI_Q15_16* mean, float32_t* stddev);
XI_API__ XI_ERR_TYPE xiSumSquares_U8 (xi_array const *src, uint32_t* sum, uint32_t* sqsum);
XI_API__ XI_ERR_TYPE xiSumSquares_S16(xi_array const *src, int64_t*  sum, uint64_t* sqsum);


/* log */
XI_API__ XI_ERR_TYPE xiLog_S16_Q3_12_init(xi_array const *lut);
XI_API__ XI_ERR_TYPE xiLog_S16_Q3_12_2 (xi_array const *src, xi_array const *dst, xi_array const *lut);
XI_API__ XI_ERR_TYPE xiLog_S16A_Q3_12_2(xi_array const *src, xi_array const *dst, xi_array const *lut);

XI_API__ XI_ERR_TYPE xiLog_S16_Q3_12 (xi_array const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiLog_S16A_Q3_12(xi_array const *src, xi_array const *dst);


/* look-up */
XI_API__ XI_ERR_TYPE xiLUT64_U8   (xi_array const *src, xi_array const *dst, const uint8_t* lut64);
XI_API__ XI_ERR_TYPE xiLUT64_U8A2 (xi_array const *src, xi_array const *dst, const uint8_t* lut64);
XI_API__ XI_ERR_TYPE xiLUT128_U8  (xi_array const *src, xi_array const *dst, const uint8_t* lut128);
XI_API__ XI_ERR_TYPE xiLUT128_U8A2(xi_array const *src, xi_array const *dst, const uint8_t* lut128);
XI_API__ XI_ERR_TYPE xiLUT256_U8  (xi_array const *src, xi_array const *dst, const uint8_t* lut256);
XI_API__ XI_ERR_TYPE xiLUT256_U8A2(xi_array const *src, xi_array const *dst, const uint8_t* lut256);

XI_API__ XI_ERR_TYPE xiLUT256_U16_Q8_8(xi_array const *src, xi_array const *dst, const uint16_t* lut256);
XI_API__ XI_ERR_TYPE xiLUT256_U16A_Q8_8(xi_array const *src, xi_array const *dst, const uint16_t* lut256);

XI_API__ XI_ERR_TYPE xiLUT_S16    (xi_array const *src, xi_array const *dst, const int16_t* lut, int32_t lutsz, int32_t lutoffs);
XI_API__ XI_ERR_TYPE xiLUT_S16Oa  (xi_array const *src, xi_array const *dst, const int16_t* lut, int32_t lutsz, int32_t lutoffs);

XI_API__ XI_ERR_TYPE xiLUT3D256_U8(xi_tile3D const *pSrc, xi_tile3D const *pDst, uint8_t* lut256);
XI_API__ XI_ERR_TYPE xiLUT3D256_U16_Q8_8(xi_tile3D const *pSrc, xi_tile3D const *pDst, uint16_t* lut256);
XI_API__ XI_ERR_TYPE xiLUT3D256_U8A2(xi_tile3D const *pSrc, xi_tile3D const *pDst, uint8_t* lut256);
XI_API__ XI_ERR_TYPE xiLUT3D256_U16A_Q8_8(xi_tile3D const *pSrc, xi_tile3D const *pDst, uint16_t* lut256);

XI_API__ XI_ERR_TYPE xiLUT4D256_U8(xi_tile4D const *pSrc, xi_tile4D const *pDst, uint8_t* lut256);
XI_API__ XI_ERR_TYPE xiLUT4D256_U16_Q8_8(xi_tile4D const *pSrc, xi_tile4D const *pDst, uint16_t* lut256);
XI_API__ XI_ERR_TYPE xiLUT4D256_U8A2(xi_tile4D const *pSrc, xi_tile4D const *pDst, uint8_t* lut256);
XI_API__ XI_ERR_TYPE xiLUT4D256_U16A_Q8_8(xi_tile4D const *pSrc, xi_tile4D const *pDst, uint16_t* lut256);


/* clip to specific range */
XI_API__ XI_ERR_TYPE xiClip_U8  (xi_array const *src, xi_array const *dst, int32_t low, int32_t high);
XI_API__ XI_ERR_TYPE xiClip_U8A2(xi_array const *src, xi_array const *dst, int32_t low, int32_t high);
XI_API__ XI_ERR_TYPE xiClip_S16 (xi_array const *src, xi_array const *dst, int32_t low, int32_t high);
XI_API__ XI_ERR_TYPE xiClip_S16A(xi_array const *src, xi_array const *dst, int32_t low, int32_t high);

/* generate mask for specific range */
XI_API__ XI_ERR_TYPE xiInRange2_U8     (xi_array const *src, xi_array const *dst, int32_t low, int32_t high, int32_t trueval, int32_t falseval);
XI_API__ XI_ERR_TYPE xiInRange2_U8A2   (xi_array const *src, xi_array const *dst, int32_t low, int32_t high, int32_t trueval, int32_t falseval);
XI_API__ XI_ERR_TYPE xiInRange2_S16U8  (xi_array const *src, xi_array const *dst, int32_t low, int32_t high, int32_t trueval, int32_t falseval);
XI_API__ XI_ERR_TYPE xiInRange2_S16U8A2(xi_array const *src, xi_array const *dst, int32_t low, int32_t high, int32_t trueval, int32_t falseval);
XI_API__ XI_ERR_TYPE xiInRange2_S16U16 (xi_array const *src, xi_array const *dst, int32_t low, int32_t high, int32_t trueval, int32_t falseval);
XI_API__ XI_ERR_TYPE xiInRange2_S16U16A(xi_array const *src, xi_array const *dst, int32_t low, int32_t high, int32_t trueval, int32_t falseval);

#define xiInRange_U8(src, dst, low, high)      xiInRange2_U8((src), (dst), (low), (high), 255, 0)
#define xiInRange_U8A2(src, dst, low, high)    xiInRange2_U8A2((src), (dst), (low), (high), 255, 0)
#define xiInRange_S16U8(src, dst, low, high)   xiInRange2_S16U8((src), (dst), (low), (high), 255, 0)
#define xiInRange_S16U8A2(src, dst, low, high) xiInRange2_S16U8A2((src), (dst), (low), (high), 255, 0)
#define xiInRange_S16U16A(src, dst, low, high) xiInRange2_S16U16A((src), (dst), (low), (high), 65535, 0)
#define xiInRange_S16U16(src, dst, low, high)  xiInRange2_S16U16((src), (dst), (low), (high), 65535, 0)


/* check range */
XI_API__ XI_ERR_TYPE xiCheckRange_U8  (xi_array const *src, xi_bool* result, xi_point* pos, int32_t low, int32_t high);
XI_API__ XI_ERR_TYPE xiCheckRange_U8A2(xi_array const *src, xi_bool* result, xi_point* pos, int32_t low, int32_t high);
XI_API__ XI_ERR_TYPE xiCheckRange_S16 (xi_array const *src, xi_bool* result, xi_point* pos, int32_t low, int32_t high);
XI_API__ XI_ERR_TYPE xiCheckRange_S16A(xi_array const *src, xi_bool* result, xi_point* pos, int32_t low, int32_t high);


/* data depth conversion */
XI_API__ XI_ERR_TYPE xiConvertBitDepth_U8S16   (xi_array const *src, xi_array const *dst, uint32_t r);
XI_API__ XI_ERR_TYPE xiConvertBitDepth_U8S16A  (xi_array const *src, xi_array const *dst, uint32_t r);
XI_API__ XI_ERR_TYPE xiConvertBitDepth_S16U8   (xi_array const *src, xi_array const *dst, uint32_t r);
XI_API__ XI_ERR_TYPE xiConvertBitDepth_S16U8A  (xi_array const *src, xi_array const *dst, uint32_t r);
XI_API__ XI_ERR_TYPE xiConvertBitDepth_S_S16U8 (xi_array const *src, xi_array const *dst, uint32_t r);
XI_API__ XI_ERR_TYPE xiConvertBitDepth_S_S16U8A(xi_array const *src, xi_array const *dst, uint32_t r);


/* sum elements */
XI_API__ XI_ERR_TYPE xiSum_U8  (xi_array const *src, uint32_t *sum);
XI_API__ XI_ERR_TYPE xiSum_U8A2(xi_array const *src, uint32_t *sum);
XI_API__ XI_ERR_TYPE xiSum_S16 (xi_array const *src, int32_t  *sum);
XI_API__ XI_ERR_TYPE xiSum_S16A(xi_array const *src, int32_t  *sum);

/* count elements */
XI_API__ XI_ERR_TYPE xiCountNonZero_I8  (xi_array const *src, int32_t *count);
XI_API__ XI_ERR_TYPE xiCountNonZero_I8A2(xi_array const *src, int32_t *count);
XI_API__ XI_ERR_TYPE xiCountNonZero_I16 (xi_array const *src, int32_t *count);
XI_API__ XI_ERR_TYPE xiCountNonZero_I16A(xi_array const *src, int32_t *count);

XI_API__ XI_ERR_TYPE xiCountEqual_I8  (xi_array const *src, int32_t value, int32_t *count);
XI_API__ XI_ERR_TYPE xiCountEqual_I8A2(xi_array const *src, int32_t value, int32_t *count);
XI_API__ XI_ERR_TYPE xiCountEqual_I16 (xi_array const *src, int32_t value, int32_t *count);
XI_API__ XI_ERR_TYPE xiCountEqual_I16A(xi_array const *src, int32_t value, int32_t *count);

XI_API__ XI_ERR_TYPE xiCountGreater_U8  (xi_array const *src, uint32_t threshold, int32_t *count);
XI_API__ XI_ERR_TYPE xiCountGreater_U8A2(xi_array const *src, uint32_t threshold, int32_t *count);
XI_API__ XI_ERR_TYPE xiCountGreater_U16 (xi_array const *src, uint32_t threshold, int32_t *count);
XI_API__ XI_ERR_TYPE xiCountGreater_U16A(xi_array const *src, uint32_t threshold, int32_t *count);
XI_API__ XI_ERR_TYPE xiCountGreater_S16 (xi_array const *src, int32_t  threshold, int32_t *count);
XI_API__ XI_ERR_TYPE xiCountGreater_S16A(xi_array const *src, int32_t  threshold, int32_t *count);

/* L1 Norm */
XI_API__ XI_ERR_TYPE xiNormL1_U8  (xi_array const *src1, xi_array const *src2, uint32_t* norm);
XI_API__ XI_ERR_TYPE xiNormL1_U8A2(xi_array const *src1, xi_array const *src2, uint32_t* norm);
XI_API__ XI_ERR_TYPE xiNormL1_S16 (xi_array const *src1, xi_array const *src2, uint32_t* norm);
XI_API__ XI_ERR_TYPE xiNormL1_S16A(xi_array const *src1, xi_array const *src2, uint32_t* norm);


/* L2 norm */
XI_API__ XI_ERR_TYPE xiNormL2_U8  (xi_array const *src1, xi_array const *src2, uint32_t* norm);
XI_API__ XI_ERR_TYPE xiNormL2_U8A2(xi_array const *src1, xi_array const *src2, uint32_t* norm);
XI_API__ XI_ERR_TYPE xiNormL2_S16 (xi_array const *src1, xi_array const *src2, uint32_t* norm);
XI_API__ XI_ERR_TYPE xiNormL2_S16A(xi_array const *src1, xi_array const *src2, uint32_t* norm);

XI_API__ XI_ERR_TYPE xiNormL2S_U8  (xi_array const *src1, xi_array const *src2, uint32_t* norm);
XI_API__ XI_ERR_TYPE xiNormL2S_U8A2(xi_array const *src1, xi_array const *src2, uint32_t* norm);


/* infinite norm */
XI_API__ XI_ERR_TYPE xiNormInf_U8  (xi_array const *src1, xi_array const *src2, uint32_t* norm);
XI_API__ XI_ERR_TYPE xiNormInf_U8A2(xi_array const *src1, xi_array const *src2, uint32_t* norm);
XI_API__ XI_ERR_TYPE xiNormInf_S16 (xi_array const *src1, xi_array const *src2, uint32_t* norm);
XI_API__ XI_ERR_TYPE xiNormInf_S16A(xi_array const *src1, xi_array const *src2, uint32_t* norm);


/* Hamming norm */
XI_API__ XI_ERR_TYPE xiNormHamming_U8  (xi_array const *src1, xi_array const *src2, uint32_t* norm);
XI_API__ XI_ERR_TYPE xiNormHamming_U8A2(xi_array const *src1, xi_array const *src2, uint32_t* norm);

/* magnitude */
XI_API__ XI_ERR_TYPE xiMagnitude_U8U16 (xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiMagnitude_U8U16A(xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiMagnitude_S_S16 (xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiMagnitude_S_S16A(xi_array const *src0, xi_array const *src1, xi_array const *dst);


/* square root */
XI_API__ XI_ERR_TYPE xiSquareRoot_U32U16 (xi_array const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiSquareRoot_U32U16A(xi_array const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiSquareRoot_U16A(xi_array const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiSquareRoot_U16 (xi_array const *src, xi_array const *dst);

/* merge channels */
XI_API__ XI_ERR_TYPE xiMerge2_I8  (xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiMerge2_I8A2(xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiMerge2_I16 (xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiMerge2_I16A(xi_array const *src0, xi_array const *src1, xi_array const *dst);

XI_API__ XI_ERR_TYPE xiMerge3_I8  (xi_array const *src0, xi_array const *src1, xi_array const *src2, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiMerge3_I8A2(xi_array const *src0, xi_array const *src1, xi_array const *src2, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiMerge3_I16 (xi_array const *src0, xi_array const *src1, xi_array const *src2, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiMerge3_I16A(xi_array const *src0, xi_array const *src1, xi_array const *src2, xi_array const *dst);

XI_API__ XI_ERR_TYPE xiMerge4_I8  (xi_array const *src0, xi_array const *src1, xi_array const *src2, xi_array const *src3, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiMerge4_I8A2(xi_array const *src0, xi_array const *src1, xi_array const *src2, xi_array const *src3, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiMerge4_I16 (xi_array const *src0, xi_array const *src1, xi_array const *src2, xi_array const *src3, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiMerge4_I16A(xi_array const *src0, xi_array const *src1, xi_array const *src2, xi_array const *src3, xi_array const *dst);

XI_API__ XI_ERR_TYPE xiMerge_U8_YUYV  (xi_array const *src_y, xi_array const *src_u, xi_array const *src_v, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiMerge_U8A2_YUYV(xi_array const *src_y, xi_array const *src_u, xi_array const *src_v, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiMerge_U8_UYVY  (xi_array const *src_y, xi_array const *src_u, xi_array const *src_v, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiMerge_U8A2_UYVY(xi_array const *src_y, xi_array const *src_u, xi_array const *src_v, xi_array const *dst);


/* split channels */
XI_API__ XI_ERR_TYPE xiSplit2_I8  (xi_array const *src, xi_array const *dst0, xi_array const *dst1);
XI_API__ XI_ERR_TYPE xiSplit2_I8A2(xi_array const *src, xi_array const *dst0, xi_array const *dst1);
XI_API__ XI_ERR_TYPE xiSplit2_I16 (xi_array const *src, xi_array const *dst0, xi_array const *dst1);
XI_API__ XI_ERR_TYPE xiSplit2_I16A(xi_array const *src, xi_array const *dst0, xi_array const *dst1);

XI_API__ XI_ERR_TYPE xiSplit3_I8  (xi_array const *src, xi_array const *dst0, xi_array const *dst1, xi_array const *dst2);
XI_API__ XI_ERR_TYPE xiSplit3_I8A2(xi_array const *src, xi_array const *dst0, xi_array const *dst1, xi_array const *dst2);
XI_API__ XI_ERR_TYPE xiSplit3_I16 (xi_array const *src, xi_array const *dst0, xi_array const *dst1, xi_array const *dst2);
XI_API__ XI_ERR_TYPE xiSplit3_I16A(xi_array const *src, xi_array const *dst0, xi_array const *dst1, xi_array const *dst2);

XI_API__ XI_ERR_TYPE xiSplit4_I8  (xi_array const *src, xi_array const *dst0, xi_array const *dst1, xi_array const *dst2, xi_array const *dst3);
XI_API__ XI_ERR_TYPE xiSplit4_I8A2(xi_array const *src, xi_array const *dst0, xi_array const *dst1, xi_array const *dst2, xi_array const *dst3);
XI_API__ XI_ERR_TYPE xiSplit4_I16 (xi_array const *src, xi_array const *dst0, xi_array const *dst1, xi_array const *dst2, xi_array const *dst3);
XI_API__ XI_ERR_TYPE xiSplit4_I16A(xi_array const *src, xi_array const *dst0, xi_array const *dst1, xi_array const *dst2, xi_array const *dst3);


/* extract one channel */
XI_API__ XI_ERR_TYPE xiExtractChannel2_I8  (xi_array const *src, xi_array const *dst, int32_t channel);
XI_API__ XI_ERR_TYPE xiExtractChannel2_I8A2(xi_array const *src, xi_array const *dst, int32_t channel);
XI_API__ XI_ERR_TYPE xiExtractChannel3_I8  (xi_array const *src, xi_array const *dst, int32_t channel);
XI_API__ XI_ERR_TYPE xiExtractChannel3_I8A2(xi_array const *src, xi_array const *dst, int32_t channel);
XI_API__ XI_ERR_TYPE xiExtractChannel4_I8  (xi_array const *src, xi_array const *dst, int32_t channel);
XI_API__ XI_ERR_TYPE xiExtractChannel4_I8A2(xi_array const *src, xi_array const *dst, int32_t channel);


/* extend edges */
XI_API__ XI_ERR_TYPE xiExtendEdgesConst_I8 (xi_tile const *tile /*inout*/, int32_t frame_width, int32_t frame_height, int32_t value);
XI_API__ XI_ERR_TYPE xiExtendEdgesConst_I16(xi_tile const * tile /*inout*/, int32_t frame_width, int32_t frame_height, int32_t value);

XI_API__ XI_ERR_TYPE xiExtendEdgesReplicate_I8 (xi_tile const * tile /*inout*/, int32_t frame_width, int32_t frame_height);
XI_API__ XI_ERR_TYPE xiExtendEdgesReplicate_I16(xi_tile const * tile /*inout*/, int32_t frame_width, int32_t frame_height);

XI_API__ XI_ERR_TYPE xiExtendEdgesReflect101_I8 (xi_tile const * tile /*inout*/, int32_t frame_width, int32_t frame_height);
XI_API__ XI_ERR_TYPE xiExtendEdgesReflect101_I16(xi_tile const * tile /*inout*/, int32_t frame_width, int32_t frame_height);

/* Safe Version functions do not use scatter-gather. These will work properly even 
   when tile is spread across DRAMs, at the cost of slightly more cycles. */
XI_API__ XI_ERR_TYPE xiExtendEdgesConst_safeVersion_I8 (xi_tile const *tile, int32_t frame_width, int32_t frame_height, int32_t value);
XI_API__ XI_ERR_TYPE xiExtendEdgesConst_safeVersion_I16(xi_tile const * tile, int32_t frame_width, int32_t frame_height, int32_t value);

/* phase */
XI_API__ XI_ERR_TYPE xiPhase_init(xi_pArray atan_lut, int32_t input_type, int32_t output_type);

XI_API__ XI_ERR_TYPE xiPhase_U8S16_Q3_12_2 (xi_array const *x, xi_array const *y, xi_array const *angle, xi_array const *atan_lut);
XI_API__ XI_ERR_TYPE xiPhase_U8S16A_Q3_12_2(xi_array const *x, xi_array const *y, xi_array const *angle, xi_array const *atan_lut);
XI_API__ XI_ERR_TYPE xiPhase_S16_Q3_12_2   (xi_array const *x, xi_array const *y, xi_array const *angle, xi_array const *atan_lut);
XI_API__ XI_ERR_TYPE xiPhase_S16A_Q3_12_2  (xi_array const *x, xi_array const *y, xi_array const *angle, xi_array const *atan_lut);

XI_API__ XI_ERR_TYPE xiPhase_S16U8_2 (xi_array const *x, xi_array const *y, xi_array const *angle, xi_array const *atan_lut);
XI_API__ XI_ERR_TYPE xiPhase_S16U8A_2(xi_array const *x, xi_array const *y, xi_array const *angle, xi_array const *atan_lut);


XI_API__ XI_ERR_TYPE xiPhase_U8S16_Q3_12 (xi_array const *x, xi_array const *y, xi_array const *angle);
XI_API__ XI_ERR_TYPE xiPhase_U8S16A_Q3_12(xi_array const *x, xi_array const *y, xi_array const *angle);
XI_API__ XI_ERR_TYPE xiPhase_S16_Q3_12   (xi_array const *x, xi_array const *y, xi_array const *angle);
XI_API__ XI_ERR_TYPE xiPhase_S16A_Q3_12  (xi_array const *x, xi_array const *y, xi_array const *angle);

XI_API__ XI_ERR_TYPE xiPhase_S16U8 (xi_array const *x, xi_array const *y, xi_array const *angle);
XI_API__ XI_ERR_TYPE xiPhase_S16U8A(xi_array const *x, xi_array const *y, xi_array const *angle);

/*  B = max(A, a) */
XI_API__ XI_ERR_TYPE xiMaxScalar_U8  (xi_array const *src, xi_array const *dst, uint32_t a);
XI_API__ XI_ERR_TYPE xiMaxScalar_U8A2(xi_array const *src, xi_array const *dst, uint32_t a);
XI_API__ XI_ERR_TYPE xiMaxScalar_S16 (xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiMaxScalar_S16A(xi_array const *src, xi_array const *dst, int32_t a);


/*  B = min(A, a) */
XI_API__ XI_ERR_TYPE xiMinScalar_U8  (xi_array const *src, xi_array const *dst, uint32_t a);
XI_API__ XI_ERR_TYPE xiMinScalar_U8A2(xi_array const *src, xi_array const *dst, uint32_t a);
XI_API__ XI_ERR_TYPE xiMinScalar_S16 (xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiMinScalar_S16A(xi_array const *src, xi_array const *dst, int32_t a);


/* B = a * A + b */
XI_API__ XI_ERR_TYPE xiConvertScale_U8  (xi_array const *src, xi_array const *dst, int32_t a, int32_t b);
XI_API__ XI_ERR_TYPE xiConvertScale_U8A (xi_array const *src, xi_array const *dst, int32_t a, int32_t b);
XI_API__ XI_ERR_TYPE xiConvertScale_S16 (xi_array const *src, xi_array const *dst, int32_t a, int32_t b);
XI_API__ XI_ERR_TYPE xiConvertScale_S16A(xi_array const *src, xi_array const *dst, int32_t a, int32_t b);

XI_API__ XI_ERR_TYPE xiConvertScale_U8_Q15  (xi_array const *src, xi_array const *dst, XI_Q15 a, int32_t b);
XI_API__ XI_ERR_TYPE xiConvertScale_U8A_Q15 (xi_array const *src, xi_array const *dst, XI_Q15 a, int32_t b);
XI_API__ XI_ERR_TYPE xiConvertScale_S16_Q15 (xi_array const *src, xi_array const *dst, XI_Q15 a, int32_t b);
XI_API__ XI_ERR_TYPE xiConvertScale_S16A_Q15(xi_array const *src, xi_array const *dst, XI_Q15 a, int32_t b);

XI_API__ XI_ERR_TYPE xiConvertScale_U8_Q5_10  (xi_array const *src, xi_array const *dst, XI_Q5_10 a, int32_t b);
XI_API__ XI_ERR_TYPE xiConvertScale_U8A_Q5_10 (xi_array const *src, xi_array const *dst, XI_Q5_10 a, int32_t b);
XI_API__ XI_ERR_TYPE xiConvertScale_S16_Q5_10 (xi_array const *src, xi_array const *dst, XI_Q5_10 a, int32_t b);
XI_API__ XI_ERR_TYPE xiConvertScale_S16A_Q5_10(xi_array const *src, xi_array const *dst, XI_Q5_10 a, int32_t b);

XI_API__ XI_ERR_TYPE xiConvertScale_S_U8  (xi_array const *src, xi_array const *dst, int32_t a, int32_t b);
XI_API__ XI_ERR_TYPE xiConvertScale_S_U8A2(xi_array const *src, xi_array const *dst, int32_t a, int32_t b);
XI_API__ XI_ERR_TYPE xiConvertScale_S_S16 (xi_array const *src, xi_array const *dst, int32_t a, int32_t b);
XI_API__ XI_ERR_TYPE xiConvertScale_S_S16A(xi_array const *src, xi_array const *dst, int32_t a, int32_t b);

XI_API__ XI_ERR_TYPE xiConvertScale_S_U8_Q15  (xi_array const *src, xi_array const *dst, XI_Q15 a, int32_t b);
XI_API__ XI_ERR_TYPE xiConvertScale_S_U8A_Q15 (xi_array const *src, xi_array const *dst, XI_Q15 a, int32_t b);
XI_API__ XI_ERR_TYPE xiConvertScale_S_S16_Q15 (xi_array const *src, xi_array const *dst, XI_Q15 a, int32_t b);
XI_API__ XI_ERR_TYPE xiConvertScale_S_S16A_Q15(xi_array const *src, xi_array const *dst, XI_Q15 a, int32_t b);

XI_API__ XI_ERR_TYPE xiConvertScale_S_U8_Q5_10  (xi_array const *src, xi_array const *dst, XI_Q5_10 a, int32_t b);
XI_API__ XI_ERR_TYPE xiConvertScale_S_U8A2_Q5_10(xi_array const *src, xi_array const *dst, XI_Q5_10 a, int32_t b);
XI_API__ XI_ERR_TYPE xiConvertScale_S_S16_Q5_10 (xi_array const *src, xi_array const *dst, XI_Q5_10 a, int32_t b);
XI_API__ XI_ERR_TYPE xiConvertScale_S_S16A_Q5_10(xi_array const *src, xi_array const *dst, XI_Q5_10 a, int32_t b);


/* B = |a * A + b| */
XI_API__ XI_ERR_TYPE xiConvertScaleAbs_U8  (xi_array const *src, xi_array const *dst, int32_t a, int32_t b);
XI_API__ XI_ERR_TYPE xiConvertScaleAbs_U8A (xi_array const *src, xi_array const *dst, int32_t a, int32_t b);
XI_API__ XI_ERR_TYPE xiConvertScaleAbs_S16 (xi_array const *src, xi_array const *dst, int32_t a, int32_t b);
XI_API__ XI_ERR_TYPE xiConvertScaleAbs_S16A(xi_array const *src, xi_array const *dst, int32_t a, int32_t b);

XI_API__ XI_ERR_TYPE xiConvertScaleAbs_U8_Q15  (xi_array const *src, xi_array const *dst, XI_Q15 a, int32_t b);
XI_API__ XI_ERR_TYPE xiConvertScaleAbs_U8A_Q15 (xi_array const *src, xi_array const *dst, XI_Q15 a, int32_t b);
XI_API__ XI_ERR_TYPE xiConvertScaleAbs_S16_Q15 (xi_array const *src, xi_array const *dst, XI_Q15 a, int32_t b);
XI_API__ XI_ERR_TYPE xiConvertScaleAbs_S16A_Q15(xi_array const *src, xi_array const *dst, XI_Q15 a, int32_t b);

XI_API__ XI_ERR_TYPE xiConvertScaleAbs_U8_Q5_10  (xi_array const *src, xi_array const *dst, XI_Q5_10 a, int32_t b);
XI_API__ XI_ERR_TYPE xiConvertScaleAbs_U8A_Q5_10 (xi_array const *src, xi_array const *dst, XI_Q5_10 a, int32_t b);
XI_API__ XI_ERR_TYPE xiConvertScaleAbs_S16_Q5_10 (xi_array const *src, xi_array const *dst, XI_Q5_10 a, int32_t b);
XI_API__ XI_ERR_TYPE xiConvertScaleAbs_S16A_Q5_10(xi_array const *src, xi_array const *dst, XI_Q5_10 a, int32_t b);


/* bitwise scalar and, or, xor */
XI_API__ XI_ERR_TYPE xiBitwiseAndScalar_I8  (xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiBitwiseAndScalar_I8A2(xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiBitwiseAndScalar_I16 (xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiBitwiseAndScalar_I16A(xi_array const *src, xi_array const *dst, int32_t a);

XI_API__ XI_ERR_TYPE xiBitwiseOrScalar_I8  (xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiBitwiseOrScalar_I8A2(xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiBitwiseOrScalar_I16 (xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiBitwiseOrScalar_I16A(xi_array const *src, xi_array const *dst, int32_t a);

XI_API__ XI_ERR_TYPE xiBitwiseXorScalar_I8  (xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiBitwiseXorScalar_I8A2(xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiBitwiseXorScalar_I16 (xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiBitwiseXorScalar_I16A(xi_array const *src, xi_array const *dst, int32_t a);

/* B = a * A */
XI_API__ XI_ERR_TYPE xiMultiplyScalar_I8  (xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiMultiplyScalar_I8A2(xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiMultiplyScalar_I16 (xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiMultiplyScalar_I16A(xi_array const *src, xi_array const *dst, int32_t a);

XI_API__ XI_ERR_TYPE xiMultiplyScalar_U8_Q15  (xi_array const *src, xi_array const *dst, XI_Q15 a);
XI_API__ XI_ERR_TYPE xiMultiplyScalar_U8A_Q15 (xi_array const *src, xi_array const *dst, XI_Q15 a);
XI_API__ XI_ERR_TYPE xiMultiplyScalar_S16_Q15 (xi_array const *src, xi_array const *dst, XI_Q15 a);
XI_API__ XI_ERR_TYPE xiMultiplyScalar_S16A_Q15(xi_array const *src, xi_array const *dst, XI_Q15 a);

XI_API__ XI_ERR_TYPE xiMultiplyScalar_U8_Q5_10  (xi_array const *src, xi_array const *dst, XI_Q5_10 a);
XI_API__ XI_ERR_TYPE xiMultiplyScalar_U8A_Q5_10 (xi_array const *src, xi_array const *dst, XI_Q5_10 a);
XI_API__ XI_ERR_TYPE xiMultiplyScalar_S16_Q5_10 (xi_array const *src, xi_array const *dst, XI_Q5_10 a);
XI_API__ XI_ERR_TYPE xiMultiplyScalar_S16A_Q5_10(xi_array const *src, xi_array const *dst, XI_Q5_10 a);

XI_API__ XI_ERR_TYPE xiMultiplyScalar_S_U8  (xi_array const *src, xi_array const *dst, int32_t a, int32_t fractional_bits XI_DEFAULT(0));
XI_API__ XI_ERR_TYPE xiMultiplyScalar_S_U8A2(xi_array const *src, xi_array const *dst, int32_t a, int32_t fractional_bits XI_DEFAULT(0));
XI_API__ XI_ERR_TYPE xiMultiplyScalar_S_S16 (xi_array const *src, xi_array const *dst, int32_t a, int32_t fractional_bits XI_DEFAULT(0));
XI_API__ XI_ERR_TYPE xiMultiplyScalar_S_S16A(xi_array const *src, xi_array const *dst, int32_t a, int32_t fractional_bits XI_DEFAULT(0));


/* B = A + a */
XI_API__ XI_ERR_TYPE xiAddScalar_I8    (xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiAddScalar_I8A2  (xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiAddScalar_I16   (xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiAddScalar_I16A  (xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiAddScalar_U8S16 (xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiAddScalar_U8S16A(xi_array const *src, xi_array const *dst, int32_t a);

XI_API__ XI_ERR_TYPE xiAddScalar_S_U8  (xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiAddScalar_S_U8A (xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiAddScalar_S_S16 (xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiAddScalar_S_S16A(xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiAddScalar_S_U8S16(xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiAddScalar_S_U8S16A(xi_array const *src, xi_array const *dst, int32_t a);


/* B = a - A */
XI_API__ XI_ERR_TYPE xiSubtractScalar_I8    (xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiSubtractScalar_I8A2  (xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiSubtractScalar_I16   (xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiSubtractScalar_I16A  (xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiSubtractScalar_U8S16 (xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiSubtractScalar_U8S16A(xi_array const *src, xi_array const *dst, int32_t a);

XI_API__ XI_ERR_TYPE xiSubtractScalar_S_U8    (xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiSubtractScalar_S_U8A   (xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiSubtractScalar_S_S16   (xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiSubtractScalar_S_S16A  (xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiSubtractScalar_S_U8S16 (xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiSubtractScalar_S_U8S16A(xi_array const *src, xi_array const *dst, int32_t a);

/* B = A - a */
XI_API__ XI_ERR_TYPE xiSubtractScalar2_S_U8    (xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiSubtractScalar2_S_S16   (xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiSubtractScalar2_S_U8S16 (xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiSubtractScalar2_S_U8A2  (xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiSubtractScalar2_S_S16A  (xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiSubtractScalar2_S_U8S16A(xi_array const *src, xi_array const *dst, int32_t a);
/* B = |a - A| */
XI_API__ XI_ERR_TYPE xiAbsdiffScalar_U8  (xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiAbsdiffScalar_U8A2(xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiAbsdiffScalar_S16 (xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiAbsdiffScalar_S16A(xi_array const *src, xi_array const *dst, int32_t a);

XI_API__ XI_ERR_TYPE xiAbsdiffScalar_S_U8  (xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiAbsdiffScalar_S_U8A (xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiAbsdiffScalar_S_S16 (xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiAbsdiffScalar_S_S16A(xi_array const *src, xi_array const *dst, int32_t a);


/* B = a / A */
XI_API__ XI_ERR_TYPE xiDivideScalar_U8  (xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiDivideScalar_U8A (xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiDivideScalar_S16 (xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiDivideScalar_S16A(xi_array const *src, xi_array const *dst, int32_t a);

XI_API__ XI_ERR_TYPE xiDivideScalar_U8_Q    (xi_array const *src, xi_array const *dst, uint32_t a);
XI_API__ XI_ERR_TYPE xiDivideScalar_U8A_Q   (xi_array const *src, xi_array const *dst, uint32_t a);
XI_API__ XI_ERR_TYPE xiDivideScalar_U8U16_Q (xi_array const *src, xi_array const *dst, uint32_t a);
XI_API__ XI_ERR_TYPE xiDivideScalar_U8U16A_Q(xi_array const *src, xi_array const *dst, uint32_t a);
XI_API__ XI_ERR_TYPE xiDivideScalar_U16_Q   (xi_array const *src, xi_array const *dst, uint32_t a);
XI_API__ XI_ERR_TYPE xiDivideScalar_U16A_Q  (xi_array const *src, xi_array const *dst, uint32_t a);


/* B = A == a */
XI_API__ XI_ERR_TYPE xiCompareScalarEQ_I8U8  (xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiCompareScalarEQ_I8U8A2(xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiCompareScalarEQ_I16U8 (xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiCompareScalarEQ_I16U8A(xi_array const *src, xi_array const *dst, int32_t a);


/* B = A != a */
XI_API__ XI_ERR_TYPE xiCompareScalarNE_I8U8  (xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiCompareScalarNE_I8U8A2(xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiCompareScalarNE_I16U8 (xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiCompareScalarNE_I16U8A(xi_array const *src, xi_array const *dst, int32_t a);


/* B = A > a */
XI_API__ XI_ERR_TYPE xiCompareScalarGT_U8    (xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiCompareScalarGT_U8A2  (xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiCompareScalarGT_S16U8 (xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiCompareScalarGT_S16U8A(xi_array const *src, xi_array const *dst, int32_t a);


/* B = A < a */
XI_API__ XI_ERR_TYPE xiCompareScalarLT_U8    (xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiCompareScalarLT_U8A2  (xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiCompareScalarLT_S16U8 (xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiCompareScalarLT_S16U8A(xi_array const *src, xi_array const *dst, int32_t a);


/* B = A >= a */
XI_API__ XI_ERR_TYPE xiCompareScalarGE_U8    (xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiCompareScalarGE_U8A2  (xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiCompareScalarGE_S16U8 (xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiCompareScalarGE_S16U8A(xi_array const *src, xi_array const *dst, int32_t a);


/* B = A <= a */
XI_API__ XI_ERR_TYPE xiCompareScalarLE_U8    (xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiCompareScalarLE_U8A2  (xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiCompareScalarLE_S16U8 (xi_array const *src, xi_array const *dst, int32_t a);
XI_API__ XI_ERR_TYPE xiCompareScalarLE_S16U8A(xi_array const *src, xi_array const *dst, int32_t a);


/* C = max(A, B) */
XI_API__ XI_ERR_TYPE xiMax_U8  (xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiMax_U8A2(xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiMax_S16 (xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiMax_S16A(xi_array const *src0, xi_array const *src1, xi_array const *dst);


/* C = min(A, B) */
XI_API__ XI_ERR_TYPE xiMin_U8  (xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiMin_U8A2(xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiMin_S16 (xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiMin_S16A(xi_array const *src0, xi_array const *src1, xi_array const *dst);


/* C = a * A + b * B + c */
XI_API__ XI_ERR_TYPE xiAddWeighted_U8  (xi_array const *src0, xi_array const *src1, xi_array const *dst, int16_t a, int16_t b, int16_t c);
XI_API__ XI_ERR_TYPE xiAddWeighted_U8A (xi_array const *src0, xi_array const *src1, xi_array const *dst, int16_t a, int16_t b, int16_t c);
XI_API__ XI_ERR_TYPE xiAddWeighted_U8A2(xi_array const *src0, xi_array const *src1, xi_array const *dst, int16_t a, int16_t b, int16_t c);
XI_API__ XI_ERR_TYPE xiAddWeighted_S16 (xi_array const *src0, xi_array const *src1, xi_array const *dst, int16_t a, int16_t b, int16_t c);
XI_API__ XI_ERR_TYPE xiAddWeighted_S16A(xi_array const *src0, xi_array const *src1, xi_array const *dst, int16_t a, int16_t b, int16_t c);

XI_API__ XI_ERR_TYPE xiAddWeighted_U8_Q15  (xi_array const *src0, xi_array const *src1, xi_array const *dst, XI_Q15 a, XI_Q15 b, int16_t c);
XI_API__ XI_ERR_TYPE xiAddWeighted_U8A_Q15 (xi_array const *src0, xi_array const *src1, xi_array const *dst, XI_Q15 a, XI_Q15 b, int16_t c);
XI_API__ XI_ERR_TYPE xiAddWeighted_S16_Q15 (xi_array const *src0, xi_array const *src1, xi_array const *dst, XI_Q15 a, XI_Q15 b, int16_t c);
XI_API__ XI_ERR_TYPE xiAddWeighted_S16A_Q15(xi_array const *src0, xi_array const *src1, xi_array const *dst, XI_Q15 a, XI_Q15 b, int16_t c);

XI_API__ XI_ERR_TYPE xiAddWeighted_U8_Q5_10  (xi_array const *src0, xi_array const *src1, xi_array const *dst, XI_Q5_10 a, XI_Q5_10 b, int16_t c);
XI_API__ XI_ERR_TYPE xiAddWeighted_U8A_Q5_10 (xi_array const *src0, xi_array const *src1, xi_array const *dst, XI_Q5_10 a, XI_Q5_10 b, int16_t c);
XI_API__ XI_ERR_TYPE xiAddWeighted_S16_Q5_10 (xi_array const *src0, xi_array const *src1, xi_array const *dst, XI_Q5_10 a, XI_Q5_10 b, int16_t c);
XI_API__ XI_ERR_TYPE xiAddWeighted_S16A_Q5_10(xi_array const *src0, xi_array const *src1, xi_array const *dst, XI_Q5_10 a, XI_Q5_10 b, int16_t c);

XI_API__ XI_ERR_TYPE xiAddWeighted_S_U8  (xi_array const *src0, xi_array const *src1, xi_array const *dst, int16_t a, int16_t b, int16_t c, int32_t fractional_bits XI_DEFAULT(0));
XI_API__ XI_ERR_TYPE xiAddWeighted_S_U8A (xi_array const *src0, xi_array const *src1, xi_array const *dst, int16_t a, int16_t b, int16_t c, int32_t fractional_bits XI_DEFAULT(0));
XI_API__ XI_ERR_TYPE xiAddWeighted_S_S16 (xi_array const *src0, xi_array const *src1, xi_array const *dst, int16_t a, int16_t b, int16_t c, int32_t fractional_bits XI_DEFAULT(0));
XI_API__ XI_ERR_TYPE xiAddWeighted_S_S16A(xi_array const *src0, xi_array const *src1, xi_array const *dst, int16_t a, int16_t b, int16_t c, int32_t fractional_bits XI_DEFAULT(0));


/* C = A + B */
XI_API__ XI_ERR_TYPE xiAdd_I8  (xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiAdd_I8A2(xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiAdd_I16 (xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiAdd_I16A(xi_array const *src0, xi_array const *src1, xi_array const *dst);

XI_API__ XI_ERR_TYPE xiAdd_U8S16    (xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiAdd_U8S16A   (xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiAdd_U8S16S16 (xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiAdd_U8S16S16A(xi_array const *src0, xi_array const *src1, xi_array const *dst);

XI_API__ XI_ERR_TYPE xiAdd_U8S16S32 (xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiAdd_U8S16S32A(xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiAdd_S16S32   (xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiAdd_S16S32A  (xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiAdd_S_U8  (xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiAdd_S_U8A2(xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiAdd_S_S16 (xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiAdd_S_S16A(xi_array const *src0, xi_array const *src1, xi_array const *dst);

XI_API__ XI_ERR_TYPE xiAdd_S_U8S16S16 (xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiAdd_S_U8S16S16A(xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiAdd_S_S16U8(xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiAdd_S_S16U8A(xi_array const *src0, xi_array const *src1, xi_array const *dst);

XI_API__ XI_ERR_TYPE xiAdd_S_S8(xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiAdd_S_S8A2(xi_array const *src0, xi_array const *src1, xi_array const *dst);

XI_API__ XI_ERR_TYPE xiAdd3D_I8(xi_tile3D const * src0, xi_tile3D const * src1, xi_tile3D const * dst);
XI_API__ XI_ERR_TYPE xiAdd3D_I8A2(xi_tile3D const * src0, xi_tile3D const * src1, xi_tile3D const * dst);
XI_API__ XI_ERR_TYPE xiAdd3D_S_S8(xi_tile3D const * pSrc0, xi_tile3D const * pSrc1, xi_tile3D const * pDst);
XI_API__ XI_ERR_TYPE xiAdd3D_S_S8A2(xi_tile3D const * pSrc0, xi_tile3D const * pSrc1, xi_tile3D const * pDst);
XI_API__ XI_ERR_TYPE xiAdd3D_S_U8  (xi_tile3D const * src0, xi_tile3D const * src1, xi_tile3D const * dst);
XI_API__ XI_ERR_TYPE xiAdd3D_S_U8A2  (xi_tile3D const * src0, xi_tile3D const * src1, xi_tile3D const * dst);
XI_API__ XI_ERR_TYPE xiAdd3D_I16 (xi_tile3D const * src0, xi_tile3D const * src1, xi_tile3D const * dst);
XI_API__ XI_ERR_TYPE xiAdd3D_I16A (xi_tile3D const * src0, xi_tile3D const * src1, xi_tile3D const * dst);
XI_API__ XI_ERR_TYPE xiAdd3D_S_S16 (xi_tile3D const * src0, xi_tile3D const * src1, xi_tile3D const * dst);
XI_API__ XI_ERR_TYPE xiAdd3D_S_S16A (xi_tile3D const * src0, xi_tile3D const * src1, xi_tile3D const * dst);

XI_API__ XI_ERR_TYPE xiAdd4D_I8(xi_tile4D const * src0, xi_tile4D const * src1, xi_tile4D const * dst);
XI_API__ XI_ERR_TYPE xiAdd4D_I8A2(xi_tile4D const * src0, xi_tile4D const * src1, xi_tile4D const * dst);
XI_API__ XI_ERR_TYPE xiAdd4D_S_S8(xi_tile4D const * pSrc0, xi_tile4D const * pSrc1, xi_tile4D const * pDst);
XI_API__ XI_ERR_TYPE xiAdd4D_S_S8A2(xi_tile4D const * pSrc0, xi_tile4D const * pSrc1, xi_tile4D const * pDst);
XI_API__ XI_ERR_TYPE xiAdd4D_S_U8  (xi_tile4D const * src0, xi_tile4D const * src1, xi_tile4D const * dst);
XI_API__ XI_ERR_TYPE xiAdd4D_S_U8A2  (xi_tile4D const * src0, xi_tile4D const * src1, xi_tile4D const * dst);
XI_API__ XI_ERR_TYPE xiAdd4D_I16 (xi_tile4D const * src0, xi_tile4D const * src1, xi_tile4D const * dst);
XI_API__ XI_ERR_TYPE xiAdd4D_I16A (xi_tile4D const * src0, xi_tile4D const * src1, xi_tile4D const * dst);
XI_API__ XI_ERR_TYPE xiAdd4D_S_S16 (xi_tile4D const * src0, xi_tile4D const * src1, xi_tile4D const * dst);
XI_API__ XI_ERR_TYPE xiAdd4D_S_S16A (xi_tile4D const * src0, xi_tile4D const * src1, xi_tile4D const * dst);


/* C = A - B */
XI_API__ XI_ERR_TYPE xiSubtract_I8  (xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiSubtract_I8A2(xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiSubtract_I16 (xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiSubtract_I16A(xi_array const *src0, xi_array const *src1, xi_array const *dst);

XI_API__ XI_ERR_TYPE xiSubtract_U8S16 (xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiSubtract_U8S16A(xi_array const *src0, xi_array const *src1, xi_array const *dst);

XI_API__ XI_ERR_TYPE xiSubtract_U8S16S16 (xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiSubtract_U8S16S16A(xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiSubtract_S16U8S16 (xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiSubtract_S16U8S16A(xi_array const *src0, xi_array const *src1, xi_array const *dst);

XI_API__ XI_ERR_TYPE xiSubtract_U8S16S32 (xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiSubtract_U8S16S32A(xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiSubtract_S16U8S32 (xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiSubtract_S16U8S32A(xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiSubtract_S16S32   (xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiSubtract_S16S32A  (xi_array const *src0, xi_array const *src1, xi_array const *dst);

XI_API__ XI_ERR_TYPE xiSubtract_S_U8  (xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiSubtract_S_U8A2(xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiSubtract_S_S16 (xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiSubtract_S_S16A(xi_array const *src0, xi_array const *src1, xi_array const *dst);

XI_API__ XI_ERR_TYPE xiSubtract_S_S16U8S16 (xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiSubtract_S_S16U8S16A(xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiSubtract_S_U8S16S16 (xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiSubtract_S_U8S16S16A(xi_array const *src0, xi_array const *src1, xi_array const *dst);

XI_API__ XI_ERR_TYPE xiSubtract_S_S8(xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiSubtract_S_S8A2(xi_array const *src0, xi_array const *src1, xi_array const *dst);

XI_API__ XI_ERR_TYPE xiSubtract3D_I8(xi_tile3D const * src0, xi_tile3D const * src1, xi_tile3D const * dst);
XI_API__ XI_ERR_TYPE xiSubtract3D_I8A2(xi_tile3D const * src0, xi_tile3D const * src1, xi_tile3D const * dst);
XI_API__ XI_ERR_TYPE xiSubtract3D_S_S8(xi_tile3D const * pSrc0, xi_tile3D const * pSrc1, xi_tile3D const * pDst);
XI_API__ XI_ERR_TYPE xiSubtract3D_S_S8A2(xi_tile3D const * pSrc0, xi_tile3D const * pSrc1, xi_tile3D const * pDst);
XI_API__ XI_ERR_TYPE xiSubtract3D_S_U8  (xi_tile3D const * src0, xi_tile3D const * src1, xi_tile3D const * dst);
XI_API__ XI_ERR_TYPE xiSubtract3D_S_U8A2  (xi_tile3D const * src0, xi_tile3D const * src1, xi_tile3D const * dst);
XI_API__ XI_ERR_TYPE xiSubtract3D_I16 (xi_tile3D const * src0, xi_tile3D const * src1, xi_tile3D const * dst);
XI_API__ XI_ERR_TYPE xiSubtract3D_I16A (xi_tile3D const * src0, xi_tile3D const * src1, xi_tile3D const * dst);
XI_API__ XI_ERR_TYPE xiSubtract3D_S_S16 (xi_tile3D const * src0, xi_tile3D const * src1, xi_tile3D const * dst);
XI_API__ XI_ERR_TYPE xiSubtract3D_S_S16A (xi_tile3D const * src0, xi_tile3D const * src1, xi_tile3D const * dst);

XI_API__ XI_ERR_TYPE xiSubtract4D_I8(xi_tile4D const * src0, xi_tile4D const * src1, xi_tile4D const * dst);
XI_API__ XI_ERR_TYPE xiSubtract4D_I8A2(xi_tile4D const * src0, xi_tile4D const * src1, xi_tile4D const * dst);
XI_API__ XI_ERR_TYPE xiSubtract4D_S_S8(xi_tile4D const * pSrc0, xi_tile4D const * pSrc1, xi_tile4D const * pDst);
XI_API__ XI_ERR_TYPE xiSubtract4D_S_S8A2(xi_tile4D const * pSrc0, xi_tile4D const * pSrc1, xi_tile4D const * pDst);
XI_API__ XI_ERR_TYPE xiSubtract4D_S_U8  (xi_tile4D const * src0, xi_tile4D const * src1, xi_tile4D const * dst);
XI_API__ XI_ERR_TYPE xiSubtract4D_S_U8A2  (xi_tile4D const * src0, xi_tile4D const * src1, xi_tile4D const * dst);
XI_API__ XI_ERR_TYPE xiSubtract4D_I16 (xi_tile4D const * src0, xi_tile4D const * src1, xi_tile4D const * dst);
XI_API__ XI_ERR_TYPE xiSubtract4D_I16A (xi_tile4D const * src0, xi_tile4D const * src1, xi_tile4D const * dst);
XI_API__ XI_ERR_TYPE xiSubtract4D_S_S16 (xi_tile4D const * src0, xi_tile4D const * src1, xi_tile4D const * dst);
XI_API__ XI_ERR_TYPE xiSubtract4D_S_S16A (xi_tile4D const * src0, xi_tile4D const * src1, xi_tile4D const * dst);


/* C = |A - B| */
XI_API__ XI_ERR_TYPE xiAbsdiff_U8  (xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiAbsdiff_U8A2(xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiAbsdiff_S16(xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiAbsdiff_S16A(xi_array const *src0, xi_array const *src1, xi_array const *dst);

XI_API__ XI_ERR_TYPE xiAbsdiff_S_S16(xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiAbsdiff_S_S16A(xi_array const *src0, xi_array const *src1, xi_array const *dst);


/* C = A * B */
XI_API__ XI_ERR_TYPE xiMultiply_I8    (xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiMultiply_I8A2  (xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiMultiply_U8U16 (xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiMultiply_U8U16A(xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiMultiply_I16   (xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiMultiply_I16A  (xi_array const *src0, xi_array const *src1, xi_array const *dst);

XI_API__ XI_ERR_TYPE xiMultiply_S_U8  (xi_array const *src0, xi_array const *src1, xi_array const *dst, int32_t fractional_bits XI_DEFAULT(0));
XI_API__ XI_ERR_TYPE xiMultiply_S_U8A2(xi_array const *src0, xi_array const *src1, xi_array const *dst, int32_t fractional_bits XI_DEFAULT(0));
XI_API__ XI_ERR_TYPE xiMultiply_S_S16 (xi_array const *src0, xi_array const *src1, xi_array const *dst, int32_t fractional_bits XI_DEFAULT(0));
XI_API__ XI_ERR_TYPE xiMultiply_S_S16A(xi_array const *src0, xi_array const *src1, xi_array const *dst, int32_t fractional_bits XI_DEFAULT(0));


/* C = trunc((A * B) >> s) */
XI_API__ XI_ERR_TYPE xiMultiplyTrunc_R_U8       (xi_array const *src0, xi_array const *src1, xi_array const *dst, int32_t shift);
XI_API__ XI_ERR_TYPE xiMultiplyTrunc_R_U8A2     (xi_array const *src0, xi_array const *src1, xi_array const *dst, int32_t shift);
XI_API__ XI_ERR_TYPE xiMultiplyTrunc_R_U8S16    (xi_array const *src0, xi_array const *src1, xi_array const *dst, int32_t shift);
XI_API__ XI_ERR_TYPE xiMultiplyTrunc_R_U8S16A   (xi_array const *src0, xi_array const *src1, xi_array const *dst, int32_t shift);
XI_API__ XI_ERR_TYPE xiMultiplyTrunc_R_U8S16S16 (xi_array const *src0, xi_array const *src1, xi_array const *dst, int32_t shift);
XI_API__ XI_ERR_TYPE xiMultiplyTrunc_R_U8S16S16A(xi_array const *src0, xi_array const *src1, xi_array const *dst, int32_t shift);
XI_API__ XI_ERR_TYPE xiMultiplyTrunc_R_S16      (xi_array const *src0, xi_array const *src1, xi_array const *dst, int32_t shift);
XI_API__ XI_ERR_TYPE xiMultiplyTrunc_R_S16A     (xi_array const *src0, xi_array const *src1, xi_array const *dst, int32_t shift);

XI_API__ XI_ERR_TYPE xiMultiplyTrunc_SR_U8       (xi_array const *src0, xi_array const *src1, xi_array const *dst, int32_t shift);
XI_API__ XI_ERR_TYPE xiMultiplyTrunc_SR_U8A2     (xi_array const *src0, xi_array const *src1, xi_array const *dst, int32_t shift);
XI_API__ XI_ERR_TYPE xiMultiplyTrunc_SR_U8S16    (xi_array const *src0, xi_array const *src1, xi_array const *dst, int32_t shift);
XI_API__ XI_ERR_TYPE xiMultiplyTrunc_SR_U8S16A   (xi_array const *src0, xi_array const *src1, xi_array const *dst, int32_t shift);
XI_API__ XI_ERR_TYPE xiMultiplyTrunc_SR_U8S16S16 (xi_array const *src0, xi_array const *src1, xi_array const *dst, int32_t shift);
XI_API__ XI_ERR_TYPE xiMultiplyTrunc_SR_U8S16S16A(xi_array const *src0, xi_array const *src1, xi_array const *dst, int32_t shift);
XI_API__ XI_ERR_TYPE xiMultiplyTrunc_SR_S16      (xi_array const *src0, xi_array const *src1, xi_array const *dst, int32_t shift);
XI_API__ XI_ERR_TYPE xiMultiplyTrunc_SR_S16A     (xi_array const *src0, xi_array const *src1, xi_array const *dst, int32_t shift);


/* dst = trunc((src * scalar) >> shift) */
XI_API__ XI_ERR_TYPE xiMultiplyScalarTrunc_R_U8        (xi_array const *src, xi_array const *dst, int32_t scalar, int32_t shift);
XI_API__ XI_ERR_TYPE xiMultiplyScalarTrunc_R_U8A2      (xi_array const *src, xi_array const *dst, int32_t scalar, int32_t shift);
XI_API__ XI_ERR_TYPE xiMultiplyScalarTrunc_R_S16       (xi_array const *src, xi_array const *dst, int32_t scalar, int32_t shift);
XI_API__ XI_ERR_TYPE xiMultiplyScalarTrunc_R_S16A      (xi_array const *src, xi_array const *dst, int32_t scalar, int32_t shift);
XI_API__ XI_ERR_TYPE xiMultiplyScalarTrunc_R_U8S16     (xi_array const *src, xi_array const *dst, int32_t scalar, int32_t shift);
XI_API__ XI_ERR_TYPE xiMultiplyScalarTrunc_R_U8S16A    (xi_array const *src, xi_array const *dst, int32_t scalar, int32_t shift);
XI_API__ XI_ERR_TYPE xiMultiplyScalarTrunc_R_U8S16S16  (xi_array const *src, xi_array const *dst, int32_t scalar, int32_t shift);
XI_API__ XI_ERR_TYPE xiMultiplyScalarTrunc_R_U8S16S16A (xi_array const *src, xi_array const *dst, int32_t scalar, int32_t shift);

XI_API__ XI_ERR_TYPE xiMultiplyScalarTrunc_SR_U8       (xi_array const *src, xi_array const *dst, int32_t scalar, int32_t shift);
XI_API__ XI_ERR_TYPE xiMultiplyScalarTrunc_SR_U8A2     (xi_array const *src, xi_array const *dst, int32_t scalar, int32_t shift);
XI_API__ XI_ERR_TYPE xiMultiplyScalarTrunc_SR_S16      (xi_array const *src, xi_array const *dst, int32_t scalar, int32_t shift);
XI_API__ XI_ERR_TYPE xiMultiplyScalarTrunc_SR_S16A     (xi_array const *src, xi_array const *dst, int32_t scalar, int32_t shift);
XI_API__ XI_ERR_TYPE xiMultiplyScalarTrunc_SR_U8S16    (xi_array const *src, xi_array const *dst, int32_t scalar, int32_t shift);
XI_API__ XI_ERR_TYPE xiMultiplyScalarTrunc_SR_U8S16A   (xi_array const *src, xi_array const *dst, int32_t scalar, int32_t shift);
XI_API__ XI_ERR_TYPE xiMultiplyScalarTrunc_SR_U8S16S16 (xi_array const *src, xi_array const *dst, int32_t scalar, int32_t shift);
XI_API__ XI_ERR_TYPE xiMultiplyScalarTrunc_SR_U8S16S16A(xi_array const *src, xi_array const *dst, int32_t scalar, int32_t shift);


/* C = round((A * B) / d) */
XI_API__ XI_ERR_TYPE xiMultiplyRound_D_U8       (xi_array const *src0, xi_array const *src1, xi_array const *dst, uint32_t divisor);
XI_API__ XI_ERR_TYPE xiMultiplyRound_D_U8A2     (xi_array const *src0, xi_array const *src1, xi_array const *dst, uint32_t divisor);
XI_API__ XI_ERR_TYPE xiMultiplyRound_D_U8S16    (xi_array const *src0, xi_array const *src1, xi_array const *dst, uint32_t divisor);
XI_API__ XI_ERR_TYPE xiMultiplyRound_D_U8S16A   (xi_array const *src0, xi_array const *src1, xi_array const *dst, uint32_t divisor);
XI_API__ XI_ERR_TYPE xiMultiplyRound_D_U8S16S16 (xi_array const *src0, xi_array const *src1, xi_array const *dst, uint32_t divisor);
XI_API__ XI_ERR_TYPE xiMultiplyRound_D_U8S16S16A(xi_array const *src0, xi_array const *src1, xi_array const *dst, uint32_t divisor);
XI_API__ XI_ERR_TYPE xiMultiplyRound_D_S16      (xi_array const *src0, xi_array const *src1, xi_array const *dst, uint32_t divisor);
XI_API__ XI_ERR_TYPE xiMultiplyRound_D_S16A     (xi_array const *src0, xi_array const *src1, xi_array const *dst, uint32_t divisor);

XI_API__ XI_ERR_TYPE xiMultiplyRound_SD_U8       (xi_array const *src0, xi_array const *src1, xi_array const *dst, uint32_t divisor);
XI_API__ XI_ERR_TYPE xiMultiplyRound_SD_U8A2     (xi_array const *src0, xi_array const *src1, xi_array const *dst, uint32_t divisor);
XI_API__ XI_ERR_TYPE xiMultiplyRound_SD_U8S16    (xi_array const *src0, xi_array const *src1, xi_array const *dst, uint32_t divisor);
XI_API__ XI_ERR_TYPE xiMultiplyRound_SD_U8S16A   (xi_array const *src0, xi_array const *src1, xi_array const *dst, uint32_t divisor);
XI_API__ XI_ERR_TYPE xiMultiplyRound_SD_U8S16S16 (xi_array const *src0, xi_array const *src1, xi_array const *dst, uint32_t divisor);
XI_API__ XI_ERR_TYPE xiMultiplyRound_SD_U8S16S16A(xi_array const *src0, xi_array const *src1, xi_array const *dst, uint32_t divisor);
XI_API__ XI_ERR_TYPE xiMultiplyRound_SD_S16      (xi_array const *src0, xi_array const *src1, xi_array const *dst, uint32_t divisor);
XI_API__ XI_ERR_TYPE xiMultiplyRound_SD_S16A     (xi_array const *src0, xi_array const *src1, xi_array const *dst, uint32_t divisor);

/* dst = round((src * scalar) / divisor) */
XI_API__ XI_ERR_TYPE xiMultiplyScalarRound_D_U8        (xi_array const *src, xi_array const *dst, int32_t scalar, uint32_t divisor);
XI_API__ XI_ERR_TYPE xiMultiplyScalarRound_D_U8A2      (xi_array const *src, xi_array const *dst, int32_t scalar, uint32_t divisor);
XI_API__ XI_ERR_TYPE xiMultiplyScalarRound_D_U8S16     (xi_array const *src, xi_array const *dst, int32_t scalar, uint32_t divisor);
XI_API__ XI_ERR_TYPE xiMultiplyScalarRound_D_U8S16A    (xi_array const *src, xi_array const *dst, int32_t scalar, uint32_t divisor);
XI_API__ XI_ERR_TYPE xiMultiplyScalarRound_D_U8S16S16  (xi_array const *src, xi_array const *dst, int32_t scalar, uint32_t divisor);
XI_API__ XI_ERR_TYPE xiMultiplyScalarRound_D_U8S16S16A (xi_array const *src, xi_array const *dst, int32_t scalar, uint32_t divisor);
XI_API__ XI_ERR_TYPE xiMultiplyScalarRound_D_S16       (xi_array const *src, xi_array const *dst, int32_t scalar, uint32_t divisor);
XI_API__ XI_ERR_TYPE xiMultiplyScalarRound_D_S16A      (xi_array const *src, xi_array const *dst, int32_t scalar, uint32_t divisor);

XI_API__ XI_ERR_TYPE xiMultiplyScalarRound_SD_U8       (xi_array const *src, xi_array const *dst, int32_t scalar, uint32_t divisor);
XI_API__ XI_ERR_TYPE xiMultiplyScalarRound_SD_U8A2     (xi_array const *src, xi_array const *dst, int32_t scalar, uint32_t divisor);
XI_API__ XI_ERR_TYPE xiMultiplyScalarRound_SD_U8S16    (xi_array const *src, xi_array const *dst, int32_t scalar, uint32_t divisor);
XI_API__ XI_ERR_TYPE xiMultiplyScalarRound_SD_U8S16A   (xi_array const *src, xi_array const *dst, int32_t scalar, uint32_t divisor);
XI_API__ XI_ERR_TYPE xiMultiplyScalarRound_SD_U8S16S16 (xi_array const *src, xi_array const *dst, int32_t scalar, uint32_t divisor);
XI_API__ XI_ERR_TYPE xiMultiplyScalarRound_SD_U8S16S16A(xi_array const *src, xi_array const *dst, int32_t scalar, uint32_t divisor);
XI_API__ XI_ERR_TYPE xiMultiplyScalarRound_SD_S16      (xi_array const *src, xi_array const *dst, int32_t scalar, uint32_t divisor);
XI_API__ XI_ERR_TYPE xiMultiplyScalarRound_SD_S16A     (xi_array const *src, xi_array const *dst, int32_t scalar, uint32_t divisor);

/* C = round((A * B) * s) */
XI_API__ XI_ERR_TYPE xiMultiplyRound_Q_U8       (xi_array const *src0, xi_array const *src1, xi_array const *dst, XI_Q0_16 scale);
XI_API__ XI_ERR_TYPE xiMultiplyRound_Q_U8A      (xi_array const *src0, xi_array const *src1, xi_array const *dst, XI_Q0_16 scale);
XI_API__ XI_ERR_TYPE xiMultiplyRound_Q_U8S16    (xi_array const *src0, xi_array const *src1, xi_array const *dst, XI_Q0_16 scale);
XI_API__ XI_ERR_TYPE xiMultiplyRound_Q_U8S16A   (xi_array const *src0, xi_array const *src1, xi_array const *dst, XI_Q0_16 scale);
XI_API__ XI_ERR_TYPE xiMultiplyRound_Q_U8S16S16 (xi_array const *src0, xi_array const *src1, xi_array const *dst, XI_Q0_16 scale);
XI_API__ XI_ERR_TYPE xiMultiplyRound_Q_U8S16S16A(xi_array const *src0, xi_array const *src1, xi_array const *dst, XI_Q0_16 scale);
XI_API__ XI_ERR_TYPE xiMultiplyRound_Q_S16      (xi_array const *src0, xi_array const *src1, xi_array const *dst, XI_Q0_16 scale);
XI_API__ XI_ERR_TYPE xiMultiplyRound_Q_S16A     (xi_array const *src0, xi_array const *src1, xi_array const *dst, XI_Q0_16 scale);

XI_API__ XI_ERR_TYPE xiMultiplyRound_Q_S_U8       (xi_array const *src0, xi_array const *src1, xi_array const *dst, XI_Q0_16 scale);
XI_API__ XI_ERR_TYPE xiMultiplyRound_Q_S_U8A      (xi_array const *src0, xi_array const *src1, xi_array const *dst, XI_Q0_16 scale);
XI_API__ XI_ERR_TYPE xiMultiplyRound_Q_S_U8S16    (xi_array const *src0, xi_array const *src1, xi_array const *dst, XI_Q0_16 scale);
XI_API__ XI_ERR_TYPE xiMultiplyRound_Q_S_U8S16A   (xi_array const *src0, xi_array const *src1, xi_array const *dst, XI_Q0_16 scale);
XI_API__ XI_ERR_TYPE xiMultiplyRound_Q_S_U8S16S16 (xi_array const *src0, xi_array const *src1, xi_array const *dst, XI_Q0_16 scale);
XI_API__ XI_ERR_TYPE xiMultiplyRound_Q_S_U8S16S16A(xi_array const *src0, xi_array const *src1, xi_array const *dst, XI_Q0_16 scale);
XI_API__ XI_ERR_TYPE xiMultiplyRound_Q_S_S16      (xi_array const *src0, xi_array const *src1, xi_array const *dst, XI_Q0_16 scale);
XI_API__ XI_ERR_TYPE xiMultiplyRound_Q_S_S16A     (xi_array const *src0, xi_array const *src1, xi_array const *dst, XI_Q0_16 scale);

XI_API__ XI_ERR_TYPE xiMultiplyRound_Q_S8(xi_array const *src0, xi_array const *src1, xi_array const *dst, XI_Q0_16 scale);
XI_API__ XI_ERR_TYPE xiMultiplyRound_Q_S8A(xi_array const *src0, xi_array const *src1, xi_array const *dst, XI_Q0_16 scale);
XI_API__ XI_ERR_TYPE xiMultiplyRound_Q_S_S8(xi_array const *src0, xi_array const *src1, xi_array const *dst, XI_Q0_16 scale);
XI_API__ XI_ERR_TYPE xiMultiplyRound_Q_S_S8A(xi_array const *src0, xi_array const *src1, xi_array const *dst, XI_Q0_16 scale);
XI_API__ XI_ERR_TYPE xiMultiplyRound_Q_S16_Q8_8(xi_array const *src0, xi_array const *src1, xi_array const *dst, XI_Q0_16 scale);
XI_API__ XI_ERR_TYPE xiMultiplyRound_Q_S16A_Q8_8(xi_array const *src0, xi_array const *src1, xi_array const *dst, XI_Q0_16 scale);
XI_API__ XI_ERR_TYPE xiMultiplyRound_Q_S_S16_Q8_8(xi_array const *src0, xi_array const *src1, xi_array const *dst, XI_Q0_16 scale);
XI_API__ XI_ERR_TYPE xiMultiplyRound_Q_S_S16A_Q8_8(xi_array const *src0, xi_array const *src1, xi_array const *dst, XI_Q0_16 scale);

XI_API__ XI_ERR_TYPE xiMultiplyRound3D_Q_U8(xi_tile3D const *pSrc0, xi_tile3D const *pSrc1, xi_tile3D const *pDst, XI_Q0_16 scale);
XI_API__ XI_ERR_TYPE xiMultiplyRound3D_Q_S8(xi_tile3D const *pSrc0, xi_tile3D const *pSrc1, xi_tile3D const *pDst, XI_Q0_16 scale);
XI_API__ XI_ERR_TYPE xiMultiplyRound3D_Q_S16_Q8_8(xi_tile3D const *pSrc0, xi_tile3D const *pSrc1, xi_tile3D const *pDst, XI_Q0_16 scale);
XI_API__ XI_ERR_TYPE xiMultiplyRound3D_Q_S_U8(xi_tile3D const *pSrc0, xi_tile3D const *pSrc1, xi_tile3D const *pDst, XI_Q0_16 scale);
XI_API__ XI_ERR_TYPE xiMultiplyRound3D_Q_S_S8(xi_tile3D const *pSrc0, xi_tile3D const *pSrc1, xi_tile3D const *pDst, XI_Q0_16 scale);
XI_API__ XI_ERR_TYPE xiMultiplyRound3D_Q_S_S16_Q8_8(xi_tile3D const *pSrc0, xi_tile3D const *pSrc1, xi_tile3D const *pDst, XI_Q0_16 scale);
XI_API__ XI_ERR_TYPE xiMultiplyRound3D_Q_U8A(xi_tile3D const *pSrc0, xi_tile3D const *pSrc1, xi_tile3D const *pDst, XI_Q0_16 scale);
XI_API__ XI_ERR_TYPE xiMultiplyRound3D_Q_S8A(xi_tile3D const *pSrc0, xi_tile3D const *pSrc1, xi_tile3D const *pDst, XI_Q0_16 scale);
XI_API__ XI_ERR_TYPE xiMultiplyRound3D_Q_S16A_Q8_8(xi_tile3D const *pSrc0, xi_tile3D const *pSrc1, xi_tile3D const *pDst, XI_Q0_16 scale);
XI_API__ XI_ERR_TYPE xiMultiplyRound3D_Q_S_U8A(xi_tile3D const *pSrc0, xi_tile3D const *pSrc1, xi_tile3D const *pDst, XI_Q0_16 scale);
XI_API__ XI_ERR_TYPE xiMultiplyRound3D_Q_S_S8A(xi_tile3D const *pSrc0, xi_tile3D const *pSrc1, xi_tile3D const *pDst, XI_Q0_16 scale);
XI_API__ XI_ERR_TYPE xiMultiplyRound3D_Q_S_S16A_Q8_8(xi_tile3D const *pSrc0, xi_tile3D const *pSrc1, xi_tile3D const *pDst, XI_Q0_16 scale);

XI_API__ XI_ERR_TYPE xiMultiplyRound4D_Q_U8(xi_tile4D const *pSrc0, xi_tile4D const *pSrc1, xi_tile4D const *pDst, XI_Q0_16 scale);
XI_API__ XI_ERR_TYPE xiMultiplyRound4D_Q_S8(xi_tile4D const *pSrc0, xi_tile4D const *pSrc1, xi_tile4D const *pDst, XI_Q0_16 scale);
XI_API__ XI_ERR_TYPE xiMultiplyRound4D_Q_S16_Q8_8(xi_tile4D const *pSrc0, xi_tile4D const *pSrc1, xi_tile4D const *pDst, XI_Q0_16 scale);
XI_API__ XI_ERR_TYPE xiMultiplyRound4D_Q_S_U8(xi_tile4D const *pSrc0, xi_tile4D const *pSrc1, xi_tile4D const *pDst, XI_Q0_16 scale);
XI_API__ XI_ERR_TYPE xiMultiplyRound4D_Q_S_S8(xi_tile4D const *pSrc0, xi_tile4D const *pSrc1, xi_tile4D const *pDst, XI_Q0_16 scale);
XI_API__ XI_ERR_TYPE xiMultiplyRound4D_Q_S_S16_Q8_8(xi_tile4D const *pSrc0, xi_tile4D const *pSrc1, xi_tile4D const *pDst, XI_Q0_16 scale);
XI_API__ XI_ERR_TYPE xiMultiplyRound4D_Q_U8A(xi_tile4D const *pSrc0, xi_tile4D const *pSrc1, xi_tile4D const *pDst, XI_Q0_16 scale);
XI_API__ XI_ERR_TYPE xiMultiplyRound4D_Q_S8A(xi_tile4D const *pSrc0, xi_tile4D const *pSrc1, xi_tile4D const *pDst, XI_Q0_16 scale);
XI_API__ XI_ERR_TYPE xiMultiplyRound4D_Q_S16A_Q8_8(xi_tile4D const *pSrc0, xi_tile4D const *pSrc1, xi_tile4D const *pDst, XI_Q0_16 scale);
XI_API__ XI_ERR_TYPE xiMultiplyRound4D_Q_S_U8A(xi_tile4D const *pSrc0, xi_tile4D const *pSrc1, xi_tile4D const *pDst, XI_Q0_16 scale);
XI_API__ XI_ERR_TYPE xiMultiplyRound4D_Q_S_S8A(xi_tile4D const *pSrc0, xi_tile4D const *pSrc1, xi_tile4D const *pDst, XI_Q0_16 scale);
XI_API__ XI_ERR_TYPE xiMultiplyRound4D_Q_S_S16A_Q8_8(xi_tile4D const *pSrc0, xi_tile4D const *pSrc1, xi_tile4D const *pDst, XI_Q0_16 scale);


/* dst = round((src * scalar) * scale) */
XI_API__ XI_ERR_TYPE xiMultiplyScalarRound_Q_U8         (xi_array const *src, xi_array const *dst, int32_t scalar, XI_Q0_16 scale);
XI_API__ XI_ERR_TYPE xiMultiplyScalarRound_Q_U8A        (xi_array const *src, xi_array const *dst, int32_t scalar, XI_Q0_16 scale);
XI_API__ XI_ERR_TYPE xiMultiplyScalarRound_Q_U8S16      (xi_array const *src, xi_array const *dst, int32_t scalar, XI_Q0_16 scale);
XI_API__ XI_ERR_TYPE xiMultiplyScalarRound_Q_U8S16A     (xi_array const *src, xi_array const *dst, int32_t scalar, XI_Q0_16 scale);
XI_API__ XI_ERR_TYPE xiMultiplyScalarRound_Q_U8S16S16   (xi_array const *src, xi_array const *dst, int32_t scalar, XI_Q0_16 scale);
XI_API__ XI_ERR_TYPE xiMultiplyScalarRound_Q_U8S16S16A  (xi_array const *src, xi_array const *dst, int32_t scalar, XI_Q0_16 scale);
XI_API__ XI_ERR_TYPE xiMultiplyScalarRound_Q_S16        (xi_array const *src, xi_array const *dst, int32_t scalar, XI_Q0_16 scale);
XI_API__ XI_ERR_TYPE xiMultiplyScalarRound_Q_S16A       (xi_array const *src, xi_array const *dst, int32_t scalar, XI_Q0_16 scale);

XI_API__ XI_ERR_TYPE xiMultiplyScalarRound_Q_S_U8       (xi_array const *src, xi_array const *dst, int32_t scalar, XI_Q0_16 scale);
XI_API__ XI_ERR_TYPE xiMultiplyScalarRound_Q_S_U8A      (xi_array const *src, xi_array const *dst, int32_t scalar, XI_Q0_16 scale);
XI_API__ XI_ERR_TYPE xiMultiplyScalarRound_Q_S_U8S16    (xi_array const *src, xi_array const *dst, int32_t scalar, XI_Q0_16 scale);
XI_API__ XI_ERR_TYPE xiMultiplyScalarRound_Q_S_U8S16A   (xi_array const *src, xi_array const *dst, int32_t scalar, XI_Q0_16 scale);
XI_API__ XI_ERR_TYPE xiMultiplyScalarRound_Q_S_U8S16S16 (xi_array const *src, xi_array const *dst, int32_t scalar, XI_Q0_16 scale);
XI_API__ XI_ERR_TYPE xiMultiplyScalarRound_Q_S_U8S16S16A(xi_array const *src, xi_array const *dst, int32_t scalar, XI_Q0_16 scale);
XI_API__ XI_ERR_TYPE xiMultiplyScalarRound_Q_S_S16      (xi_array const *src, xi_array const *dst, int32_t scalar, XI_Q0_16 scale);
XI_API__ XI_ERR_TYPE xiMultiplyScalarRound_Q_S_S16A     (xi_array const *src, xi_array const *dst, int32_t scalar, XI_Q0_16 scale);

/* C = A / B */
XI_API__ XI_ERR_TYPE xiDivide_U8  (xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiDivide_U8A (xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiDivide_S16 (xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiDivide_S16A(xi_array const *src0, xi_array const *src1, xi_array const *dst);

XI_API__ XI_ERR_TYPE xiDivide_U8_Q    (xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiDivide_U8A_Q   (xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiDivide_U8U16_Q (xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiDivide_U8U16A_Q(xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiDivide_U16_Q   (xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiDivide_U16A_Q  (xi_array const *src0, xi_array const *src1, xi_array const *dst);

/* C = A == B */
XI_API__ XI_ERR_TYPE xiCompareEQ_I8U8  (xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiCompareEQ_I8U8A2(xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiCompareEQ_I16U8 (xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiCompareEQ_I16U8A(xi_array const *src0, xi_array const *src1, xi_array const *dst);


/* C = A != B */
XI_API__ XI_ERR_TYPE xiCompareNE_I8U8  (xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiCompareNE_I8U8A2(xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiCompareNE_I16U8 (xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiCompareNE_I16U8A(xi_array const *src0, xi_array const *src1, xi_array const *dst);


/* C = A >= B */
XI_API__ XI_ERR_TYPE xiCompareGE_U8    (xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiCompareGE_U8A2  (xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiCompareGE_S16U8 (xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiCompareGE_S16U8A(xi_array const *src0, xi_array const *src1, xi_array const *dst);


/* C = A <= B */
#define xiCompareLE_U8(src0, src1, dst)     xiCompareGE_U8((src1), (src0), (dst))
#define xiCompareLE_U8A2(src0, src1, dst)   xiCompareGE_U8A2((src1), (src0), (dst))
#define xiCompareLE_S16U8(src0, src1, dst)  xiCompareGE_S16U8((src1), (src0), (dst))
#define xiCompareLE_S16U8A(src0, src1, dst) xiCompareGE_S16U8A((src1), (src0), (dst))


/* C = A > B */
XI_API__ XI_ERR_TYPE xiCompareGT_U8    (xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiCompareGT_U8A2  (xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiCompareGT_S16U8 (xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiCompareGT_S16U8A(xi_array const *src0, xi_array const *src1, xi_array const *dst);


/* C = A < B */
#define xiCompareLT_U8(src0, src1, dst)     xiCompareGT_U8((src1), (src0), (dst))
#define xiCompareLT_S16U8(src0, src1, dst)  xiCompareGT_S16U8((src1), (src0), (dst))
#define xiCompareLT_U8A2(src0, src1, dst)   xiCompareGT_U8A2((src1), (src0), (dst))
#define xiCompareLT_S16U8A(src0, src1, dst) xiCompareGT_S16U8A((src1), (src0), (dst))


/* C = A & B */
XI_API__ XI_ERR_TYPE xiBitwiseAnd   (xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiBitwiseAnd_A2(xi_array const *src0, xi_array const *src1, xi_array const *dst);


/* C = A | B */
XI_API__ XI_ERR_TYPE xiBitwiseOr   (xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiBitwiseOr_A2(xi_array const *src0, xi_array const *src1, xi_array const *dst);


/* C = A ^ B */
XI_API__ XI_ERR_TYPE xiBitwiseXor   (xi_array const *src0, xi_array const *src1, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiBitwiseXor_A2(xi_array const *src0, xi_array const *src1, xi_array const *dst);


/* B = ~A */
XI_API__ XI_ERR_TYPE xiBitwiseNot   (xi_array const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiBitwiseNot_A2(xi_array const *src, xi_array const *dst);


/* B = -A */
#define xiNeg_S16(src, dst)    xiSubtractScalar_I16 ((src), (dst), 0)
#define xiNeg_S16A(src, dst)   xiSubtractScalar_I16A((src), (dst), 0)

#define xiNeg_S_S16(src, dst)  xiSubtractScalar_S_S16 ((src), (dst), 0)
#define xiNeg_S_S16A(src, dst) xiSubtractScalar_S_S16A((src), (dst), 0)

XI_API__ XI_ERR_TYPE xiNeg_U8S16 (xi_array const *src, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiNeg_U8S16A(xi_array const *src, xi_array const *dst);

/* B = |A| */
#define xiAbs_S16(src, dst)    xiAbsdiffScalar_S16 ((src), (dst), 0)
#define xiAbs_S16A(src, dst)   xiAbsdiffScalar_S16A((src), (dst), 0)

#define xiAbs_S_S16(src, dst)  xiAbsdiffScalar_S_S16 ((src), (dst), 0)
#define xiAbs_S_S16A(src, dst) xiAbsdiffScalar_S_S16A((src), (dst), 0)


/* Polar coordinates into Cartesian; x = magnitude * cos(angle), y = magnitude * sin(angle) */
XI_API__ XI_ERR_TYPE xiPolarToCart_S16 (xi_array const *magnitude, xi_array const *angle, xi_array const *x, xi_array const *y);
XI_API__ XI_ERR_TYPE xiPolarToCart_S16A(xi_array const *magnitude, xi_array const *angle, xi_array const *x, xi_array const *y);

XI_API__ XI_ERR_TYPE xiPolarToCart_S_S16U8 (xi_array const *magnitude, xi_array const *angle, xi_array const *x, xi_array const *y);
XI_API__ XI_ERR_TYPE xiPolarToCart_S_S16U8A(xi_array const *magnitude, xi_array const *angle, xi_array const *x, xi_array const *y);


/* Cartesian coordinates into polar; angle = atan(y/x), magnitude = sqrt(x^2 + y^2) */
XI_API__ XI_ERR_TYPE xiCartToPolar_U8S16_2 (xi_array const *x, xi_array const *y, xi_array const *magnitude, xi_array const *angle, xi_array const *atan_lut);
XI_API__ XI_ERR_TYPE xiCartToPolar_U8S16A_2(xi_array const *x, xi_array const *y, xi_array const *magnitude, xi_array const *angle, xi_array const *atan_lut);

XI_API__ XI_ERR_TYPE xiCartToPolar_U8S16 (xi_array const *x, xi_array const *y, xi_array const *magnitude, xi_array const *angle);
XI_API__ XI_ERR_TYPE xiCartToPolar_U8S16A(xi_array const *x, xi_array const *y, xi_array const *magnitude, xi_array const *angle);


/* K-means clusterization */
XI_API__ XI_ERR_TYPE xiKmeans_S16_L2 (xi_array const *data, xi_array const *labels, xi_array const *centers /*inout*/, uint64_t* compactness, int32_t maxCount, XI_Q1_30 epsilon);
XI_API__ XI_ERR_TYPE xiKmeans_S16A_L2(xi_array const *data, xi_array const *labels, xi_array const *centers /*inout*/, uint64_t* compactness, int32_t maxCount, XI_Q1_30 epsilon);


/* Shift Left functions */
XI_API__ XI_ERR_TYPE xiShiftLeft_I32 (xi_array const *src, xi_array const *dst, int32_t lsht);
XI_API__ XI_ERR_TYPE xiShiftLeft_I32A(xi_array const *src, xi_array const *dst, int32_t lsht);
/* Sort */
XI_API__ XI_ERR_TYPE xiSort_U8 (xi_array const *keys, xi_array const *values, xi_array const *keys_out, xi_array const *values_out, xi_bool ascending XI_DEFAULT(true));
XI_API__ XI_ERR_TYPE xiSort_U16(xi_array const *keys /*inout*/, xi_array const *values /*inout*/, xi_array const *keys_tmp, xi_array const *values_tmp, xi_bool ascending XI_DEFAULT(true));
XI_API__ XI_ERR_TYPE xiSort_U32(xi_array const * keys /*inout*/, xi_array const * values /*inout*/, xi_array const * keys_tmp, xi_array const * values_tmp, xi_bool ascending XI_DEFAULT(true));
XI_API__ XI_ERR_TYPE xiSort_S16(xi_array const *keys /*inout*/, xi_array const *values /*inout*/, xi_array const *keys_tmp, xi_array const *values_tmp, xi_bool ascending XI_DEFAULT(true));
XI_API__ XI_ERR_TYPE xiSort_S32(xi_array const * keys /*inout*/, xi_array const * values /*inout*/, xi_array const * keys_tmp, xi_array const * values_tmp, xi_bool ascending XI_DEFAULT(true));
XI_API__ XI_ERR_TYPE xiSort_U8_2 (xi_array const * keys, xi_array const * values, xi_array const * keys_out, xi_array const * values_out, xi_array const * tmp, xi_bool ascending XI_DEFAULT(true));
XI_API__ XI_ERR_TYPE xiSort_U16_2(xi_array const * keys /*inout*/, xi_array const * values /*inout*/, xi_array const * keys_tmp, xi_array const * values_tmp, xi_array const * tmp, xi_bool ascending XI_DEFAULT(true));
XI_API__ XI_ERR_TYPE xiSort_U32_2(xi_array const * keys /*inout*/, xi_array const * values /*inout*/, xi_array const * keys_tmp, xi_array const * values_tmp, xi_array const * tmp, xi_bool ascending XI_DEFAULT(true));
XI_API__ XI_ERR_TYPE xiSort_S16_2(xi_array const * keys /*inout*/, xi_array const * values /*inout*/, xi_array const * keys_tmp, xi_array const * values_tmp, xi_array const * tmp, xi_bool ascending XI_DEFAULT(true));
XI_API__ XI_ERR_TYPE xiSort_S32_2(xi_array const * keys /*inout*/, xi_array const * values /*inout*/, xi_array const * keys_tmp, xi_array const * values_tmp, xi_array const * tmp, xi_bool ascending XI_DEFAULT(true));

/*2D Matrix Multiply*/
XI_API__ XI_ERR_TYPE xiMatrixMultiply_U8(xi_array const *src0, xi_array const *src1, xi_array const *src2, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiMatrixMultiply_S8(xi_array const *src0, xi_array const *src1, xi_array const *src2, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiMatrixMultiply_S16Q8(xi_array const *src0, xi_array const *src1, xi_array const *src2, xi_array const *dst);

XI_API__ XI_ERR_TYPE xiMatrixMultiply_U8Sa(xi_array const *src0, xi_array const *src1, xi_array const *src2, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiMatrixMultiply_S8Sa(xi_array const *src0, xi_array const *src1, xi_array const *src2, xi_array const *dst);
XI_API__ XI_ERR_TYPE xiMatrixMultiply_S16Q8Sa(xi_array const *src0, xi_array const *src1, xi_array const *src2, xi_array const *dst);

/* tensor wrappers */
XI_API__ XI_ERR_TYPE xiWrapperTensor3D_TYPE0(xi_tile3D const * inTile0,	xi_tile3D const * inTile1, xi_tile3D const * outTile, PFTYPE0 function2DPtr);
XI_API__ XI_ERR_TYPE xiWrapperTensor4D_TYPE0(xi_tile4D const * inTile0, xi_tile4D const * inTile1, xi_tile4D const * outTile, PFTYPE0 function2DPtr);

XI_API__ XI_ERR_TYPE xiWrapperTensor3D_TYPE1(xi_tile3D const *inTile0, xi_tile3D const *inTile1, xi_tile3D const *outTile, XI_Q0_16 scale, PFTYPE1 function2DPtr);
XI_API__ XI_ERR_TYPE xiWrapperTensor4D_TYPE1(xi_tile4D const *inTile0, xi_tile4D const *inTile1, xi_tile4D const *outTile, XI_Q0_16 scale, PFTYPE1 function2DPtr);

XI_API__ XI_ERR_TYPE xiWrapperTensor3D_TYPE2(xi_tile3D const *inTile, xi_tile3D const *outTile, const uint8_t *DataPtr, PFTYPE2 function2DPtr);
XI_API__ XI_ERR_TYPE xiWrapperTensor4D_TYPE2(xi_tile4D const *inTile, xi_tile4D const *outTile, const uint8_t *data, PFTYPE2 function2DPtr);

XI_API__ XI_ERR_TYPE xiWrapperTensor3D_TYPE3(xi_tile3D const *inTile, xi_tile3D const *outTile, const uint16_t *DataPtr, PFTYPE3 function2DPtr);
XI_API__ XI_ERR_TYPE xiWrapperTensor4D_TYPE3(xi_tile4D const *inTile, xi_tile4D const *outTile, const uint16_t *data, PFTYPE3 function2DPtr);

#endif  //XI_CORE_API_H__
