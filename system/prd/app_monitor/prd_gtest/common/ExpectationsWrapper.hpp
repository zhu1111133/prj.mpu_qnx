#ifndef EXPECTATIONSWRAPPER_HPP_
#define EXPECTATIONSWRAPPER_HPP_

#include "utils/Expectations.hpp" 

///
/// @brief Class provides wrapper for SignalOneCall function of utils::Expectations class.
///

namespace prd
{
namespace testing 
{

    class ExpectationsWrapper 
    {
        public:
            void signal_onecall()
            {
                e.signal_onecall();
            }
        
            void start_waiting()
            {
                e.start_waiting(10000000, nullptr);
            }
            
            void start_waiting(uint32_t t)
            {
                e.start_waiting(t, nullptr);
            }
            utils::Expectations e;
    };
}
}
#endif

