//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      ExpectationsWrapper.hpp
/// @brief     Declaration/Definition of wrapper class for Expectations
/// @author    baetz
///            Pankaj
//=============================================================================
#ifndef EXPECTATIONSWRAPPER_HPP_
#define EXPECTATIONSWRAPPER_HPP_

#include "utils/Expectations.hpp" 

///
/// @brief Class provides wrapper for SignalOneCall function of utils::Expectations class.
///

namespace exm
{
namespace testing 
{

    class ExpectationsWrapper 
    {
        public:
            void SignalOneCall()
            {
                e.SignalOneCall();
            }
        
            void StartWaiting()
            {
                e.StartWaiting(10000000, nullptr);
            }
            
            void StartWaiting(uint32_t t)
            {
                e.StartWaiting(t, nullptr);
            }

            void IncrementExpectationsBy(int32_t x)
            {
                e.IncrementExpectationsBy(x);
            }

            utils::Expectations e;
    };
}
}
#endif

