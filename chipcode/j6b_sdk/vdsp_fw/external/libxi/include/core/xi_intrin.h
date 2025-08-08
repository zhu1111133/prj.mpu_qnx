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


#ifndef XI_INTRIN_H__
#define XI_INTRIN_H__

#include <xtensa/tie/xt_ivpn.h>
#include <xtensa/tie/xt_misc.h>


// address translation wrappers
#include "xi_pointer_translation.h"

// protos extension

// 32-way wide vector (48-bit) element high 16-bits output to narrow (16-bit) output vector register
#ifndef IVP_PACKHNX48
#define IVP_PACKHNX48(vec)    IVP_PACKVRNRNX48((vec),32)
#endif

// reinterpret 64 8-bit elements as 16 32-bit elements
#ifndef IVP_MOVN_2X32_FROM2NX8
#   define IVP_MOVN_2X32_FROM2NX8(vec) IVP_MOVN_2X32_FROMNX16(IVP_MOVNX16_FROM2NX8(vec))
#endif

// reinterpret 16 32-bit elements as 64 8-bit elements
#ifndef IVP_MOV2NX8_FROMN_2X32
#   define IVP_MOV2NX8_FROMN_2X32(vec) IVP_MOV2NX8_FROMNX16(IVP_MOVNX16_FROMN_2X32(vec))
#endif

#ifndef IVP_SELN_2X32I
#   define IVP_SELN_2X32I(a, b, i) IVP_MOVN_2X32_FROMNX16(IVP_SELNX16I(IVP_MOVNX16_FROMN_2X32(a), IVP_MOVNX16_FROMN_2X32(b), (i)))
#endif

// 0 to 63 sequence xb_vec2Nx8U vector
#ifndef IVP_SEQ2NX8U
#   define IVP_SEQ2NX8U() IVP_MOV2NX8U_FROMNX16(IVP_ADDNX16U(256, IVP_MULNX16UPACKL(514, IVP_SEQNX16())))
#endif

// 64-way 8-bit zero
#ifndef IVP_ZERO2NX8U
#   define IVP_ZERO2NX8U() IVP_MOV2NX8U_FROMNX16(IVP_ZERONX16())
#endif

// 16-way 32-bit zero
#ifndef IVP_ZERON_2X32U
#   define IVP_ZERON_2X32U() IVP_MOVN_2X32U_FROMNX16(IVP_ZERONX16())
#endif

// 64-way 24-bit zero
#ifndef IVP_ZERO2NX24
#   define IVP_ZERO2NX24() IVP_MOV2NX24_FROMNX48(IVP_ZERONX48())
#endif

// 32-way 48-bit zero
#ifndef IVP_ZERONX48
#   if XCHAL_HAVE_VISION
#       define IVP_ZERONX48() (IVP_CVT48UNX32L(IVP_ZERON_2X32U()))
#   else
#       define IVP_ZERONX48() (IVP_MOVWVL(IVP_ZERONX16()))
#   endif
#endif

typedef xb_int16 _xi_intrin_private_xb_int16;
typedef xb_int8U _xi_intrin_private_xb_int8U;

typedef xb_vecNx16 vsaN;

#   define IVP_MOVWVL(a) IVP_CVT48UNX32L(a)
#   define IVP_MOVV2WHH(a) IVP_MOVNX16_FROMN_2X32(IVP_CVT32S2NX24HH(IVP_MOV2NX24_FROMNX48(a)))
#   define IVP_MOVV2WHL(a) IVP_MOVNX16_FROMN_2X32(IVP_CVT32S2NX24HL(IVP_MOV2NX24_FROMNX48(a)))
#   define IVP_MOVV2WLH(a) IVP_MOVNX16_FROMN_2X32(IVP_CVT32S2NX24LH(IVP_MOV2NX24_FROMNX48(a)))
#   define IVP_MOVV2WLL(a) IVP_MOVNX16_FROMN_2X32(IVP_CVT32S2NX24LL(IVP_MOV2NX24_FROMNX48(a)))
#   define IVP_MOVSVWH(a) IVP_MOVNX16_FROMN_2X32(IVP_CVT32SNX48H(a))
#   define IVP_MOVSVWL(a) IVP_MOVNX16_FROMN_2X32(IVP_CVT32SNX48L(a))
#   define IVP_MOVVWHH(a) IVP_MOVNX16_FROM2NX8(IVP_CVT64SNX48HH(a))
#   define IVP_MOVVWHL(a) IVP_MOVNX16_FROM2NX8(IVP_CVT64SNX48HL(a))
#   define IVP_MOVVWLH(a) IVP_MOVNX16_FROM2NX8(IVP_CVT64SNX48LH(a))
#   define IVP_MOVVWLL(a) IVP_MOVNX16_FROM2NX8(IVP_CVT64SNX48LL(a))
#   define IVP_MOVV2WL(a) IVP_CVT16U2NX24L(IVP_MOV2NX24_FROMNX48(a))
#   define IVP_MOVV2WH(a) IVP_CVT16U2NX24H(IVP_MOV2NX24_FROMNX48(a))
#   define IVP_MOVVWL(a) IVP_MOVNX16_FROMN_2X32(IVP_CVT32UNX48L(a))
#   define IVP_MOVVWH(a) IVP_MOVNX16_FROMN_2X32(IVP_CVT32UNX48H(a))
#   define IVP_MOVSV2WL(a) IVP_CVT16S2NX24L(IVP_MOV2NX24_FROMNX48(a))
#   define IVP_MOVSV2WH(a) IVP_CVT16S2NX24H(IVP_MOV2NX24_FROMNX48(a))
#   define IVP_MOV2W2VL(a,b) IVP_MOVNX48_FROM2NX24(IVP_CVT24UNX32L(IVP_MOVN_2X32_FROMNX16(a),IVP_MOVN_2X32_FROMNX16(b)))
#   define IVP_MOVSWV(a,b) IVP_CVT48SNX32(IVP_MOVN_2X32_FROMNX16(a),IVP_MOVN_2X32_FROMNX16(b))
#   define IVP_MOVS2WV(a,b) IVP_MOVNX48_FROM2NX24(IVP_CVT24S2NX16((a),(b)))
#   define IVP_MOVWV(a,b) IVP_CVT48UNX32(IVP_MOVN_2X32_FROMNX16(a),IVP_MOVN_2X32_FROMNX16(b))

#   define IVP_MOVVVS(a) (a)
#   define IVP_MOVVSA32(a) IVP_MOVVA16(a)
#   define IVP_MOVVSV(vr,sa) (vr) // sa is always zero in XI, if not zero -> use IVP_MOVVSELNX16
#   define IVP_MOVVSELNX16(vr,sa) IVP_SRLINX16((vr), (sa))
#   define IVP_MOVVSVADDNX16(a,b,c,d) { (a) = (c); (c) = IVP_ADDNX16((c),(b)); } // d is always zero in XI
#   define IVP_MOVPVSV(a,b,c,d) { xb_vec2Nx8 t = IVP_SRLI2NX8((c),(d)); (a) = IVP_UNPKS2NX8_1(t); (b) = IVP_UNPKS2NX8_0(t); }


#   define IVP_LSNX8U_X_TMP(b,c) IVP_MOVNX16_FROM8U(IVP_LS2NX8U_X((b),(c)))

#   define IVP_PACKLNX48_L(a) IVP_CVT32UNX48L(a)
#   define IVP_PACKLNX48_H(a) IVP_CVT32UNX48H(a)

#   define IVP_SA2NX8UPOS_FP IVP_SAPOS2NX8U_FP
#   define IVP_SAN_2X32POS_FP IVP_SAPOSN_2X32_FP
#   define IVP_SANX16POS_FP IVP_SAPOSNX16_FP
#   define IVP_SANX16UPOS_FP IVP_SAPOSNX16U_FP
#   define IVP_SANX8UPOS_FP IVP_SAPOSNX8U_FP
#   define IVP_SAV2NX8POS_FP IVP_SAPOS2NX8_FP
#   define IVP_SAV2NX8UPOS_FP IVP_SAPOS2NX8U_FP
#   define IVP_SAVN_2X32POS_FP IVP_SAPOSN_2X32_FP
#   define IVP_SAVNX16POS_FP IVP_SAPOSNX16_FP
#   define IVP_SAVNX16UPOS_FP IVP_SAPOSNX16U_FP
#   define IVP_SAVNX8UPOS_FP IVP_SAPOSNX8U_FP
#   define IVP_LAVNX8U_PP IVP_LANX8U_PP
#   define IVP_LAVNX16_PP IVP_LANX16_PP

#   define IVP_RADDURNX16(b) ((int)IVP_RADDUNX16(b))
#   define IVP_RADDRNX16(b)  ((int)IVP_RADDNX16(b))
#   define IVP_ADDSNX16F(a,b,c,d) IVP_ADDSNX16T((a),(b),(c), IVP_NOTBN(d))
#   define IVP_ADDNX16F(a,b,c,d) IVP_ADDNX16T((a),(b),(c),IVP_NOTBN(d))
#   define IVP_SUBNX16F(a,b,c,d) IVP_SUBNX16T((a),(b),(c),IVP_NOTBN(d))
#   define IVP_NEGNX16F(a,b,c) IVP_NEGNX16T((a),(b),IVP_NOTBN(c))
#   define IVP_NEGSNX16F(a,b,c) IVP_NEGSNX16T((a),(b),IVP_NOTBN(c))
#   define IVP_RMINNX16F(b,c) IVP_RMINNX16T((b),IVP_NOTBN(c))
#   define IVP_MINUNX16F(a,b,c,d) IVP_MINUNX16T((a),(b),(c),IVP_NOTBN(d))
#   define IVP_SVNX8UF_XP(a,b,c,d) IVP_SVNX8UT_XP((a),(b),(c),IVP_NOTBN(d))
#   define IVP_SVNX8UF_I(a,b,c,d) IVP_SVNX8UT_I((a),(b),(c),IVP_NOTBN(d))
#   define IVP_SVNX16F_XP(a,b,c,d) IVP_SVNX16T_XP((a),(b),(c),IVP_NOTBN(d))
#   define IVP_SVNX16F_I(a,b,c,d) IVP_SVNX16T_I((a),(b),(c),IVP_NOTBN(d))

#   define IVP__LSNX16_XP(a,b,c) do { _xi_intrin_private_xb_int16 tmp_1; IVP_LSNX16_XP(tmp_1, (b), (c)); (a) = IVP_MOVNX16_FROM16(tmp_1); } while(0)

#   define IVP__LSNX16_IP(a,b,c) do { _xi_intrin_private_xb_int16 tmp_2; IVP_LSNX16_IP(tmp_2, (b), (c)); (a) = IVP_MOVNX16_FROM16(tmp_2); } while(0)

#   define IVP__DSELNX16_2X16(a,b,c,d,e,f) { \
        xb_vecNx16 _v0, _v1 ; \
        _v0 = (d) ; \
        _v1 = (c) ; \
        (a) = IVP_SELNX16(_v1,_v0,(e)); \
        (b) = IVP_SELNX16(_v1,_v0,(f)); \
    }

#   define IVP__SEL2NX8_2X16(b,c,d,e) IVP_SEL2NX8((b),(c), IVP_SEL2NX8I(IVP_MOV2NX8_FROMNX16(d),IVP_MOV2NX8_FROMNX16(e),IVP_SELI_8B_INTERLEAVE_1_EVEN))

////////// compatibility for RF-2014.0 IVP-EP cores

#ifndef IVP_SVN_2X32_IP
#define IVP_SVN_2X32_IP(a,b,c)                               \
    do {                                                     \
        xb_vecNx16 *bb = (xb_vecNx16 *)(b);                  \
        IVP_SVNX16_IP(IVP_MOVNX16_FROMN_2X32(a), bb, (c));   \
        (b) = (xb_vecN_2x32v *)bb;                           \
    }while(0)
#endif

#ifndef IVP_SVN_2X32_XP
#define IVP_SVN_2X32_XP(a,b,c)                               \
    do {                                                     \
        xb_vecNx16 *bb = (xb_vecNx16 *)(b);                  \
        IVP_SVNX16_XP(IVP_MOVNX16_FROMN_2X32(a), bb, (c));   \
        (b) = (xb_vecN_2x32v *)bb;                             \
    }while(0)
#endif

#ifndef IVP_LVN_2X32_IP
#define IVP_LVN_2X32_IP(a,b,c)                               \
    do {                                                     \
        xb_vecNx16 *bb = (xb_vecNx16 *)(b);                  \
        xb_vecNx16 aa; IVP_LVNX16_IP(aa, bb, (c));           \
        (a) = IVP_MOVN_2X32_FROMNX16(aa);                    \
        (b) = (xb_vecN_2x32v *)bb;                           \
    }while(0)
#endif

#ifndef IVP_LVN_2X32_XP
#define IVP_LVN_2X32_XP(a,b,c)                               \
    do {                                                     \
        xb_vecNx16 *bb = (xb_vecNx16 *)(b);                  \
        xb_vecNx16 aa; IVP_LVNX16_XP(aa, bb, (c));           \
        (a) = IVP_MOVN_2X32_FROMNX16(aa);                    \
        (b) = (xb_vecN_2x32v *)bb;                           \
    }while(0)
#endif

// select/shuffle indexes

#define XI_DSEL_16B_ROTATE_LEFT(n)  IVP_AVGU2NX8(IVP_SEQ2NX8U(), IVP_MOV2NX8U_FROMNX16((((2*XCHAL_IVPN_SIMD_WIDTH)<<8) - 2*(((n)<<8)+(n)))))
#define XI_DSEL_16B_ROTATE_RIGHT(n) IVP_AVGU2NX8(IVP_SEQ2NX8U(), IVP_MOV2NX8U_FROMNX16(((2*XCHAL_IVPN_SIMD_WIDTH - 1)<<8) + 2*(((n)<<8)+(n))))

#define XI_DSEL_16B_ROTATE_RIGHT_2_1 IVP_AVGU2NX8(IVP_SEQ2NX8U(), IVP_MOV2NX8U_FROMNX16(2 * (1 + ( (1+1) << 8 ) )))
#define XI_DSEL_16B_ROTATE_RIGHT_4_3 IVP_AVGU2NX8(IVP_SEQ2NX8U(), IVP_MOV2NX8U_FROMNX16(2 * (3 + ( (3+1) << 8 ) )))
#define XI_DSEL_32B_ROTATE_RIGHT_2_1 IVP_AVGU2NX8(IVP_SEQ2NX8U(), IVP_MOV2NX8U_FROMNX16(4 * (1 + ( (1+1) << 8 ) )))
#define XI_DSEL_32B_ROTATE_RIGHT_4_3 IVP_AVGU2NX8(IVP_SEQ2NX8U(), IVP_MOV2NX8U_FROMNX16(4 * (3 + ( (3+1) << 8 ) )))

#endif  //XI_INTRIN_H__
