//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
//  @copyright(C) 2019 - 2020 Robert Bosch GmbH. All rights reserved.
//
//  The reproduction, distribution and utilization of this file as
//  well as the communication of its contents to others without express
//  authorization is prohibited. Offenders will be held liable for the
//  payment of damages. All rights reserved in the event of the grant
//  of a patent, utility model or design.
//=============================================================================
//  INL file for variation point for vfc_functionattributes.hpp
//=============================================================================
#ifndef VFC_VARIATION_POINTS_SW_QUALITY_LEVEL_PROTOTYPE_HPP_INCLUDED
#define VFC_VARIATION_POINTS_SW_QUALITY_LEVEL_PROTOTYPE_HPP_INCLUDED

#ifndef RB_VFC_VARIATION_ACTIVATION_SW_QUAL
    #define RB_VFC_VARIATION_ACTIVATION_SW_QUAL Prototype
#else
    static_assert(false, "Previous definition of RB_VFC_VARIATION_ACTIVATION_SW_QUAL detected.");
#endif

#endif
