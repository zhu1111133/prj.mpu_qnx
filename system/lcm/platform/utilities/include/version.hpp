#ifndef BOSCH_VRTE_STM_VERSION_HPP_INCLUDED
#define BOSCH_VRTE_STM_VERSION_HPP_INCLUDED


namespace stm
{

/// @brief Get revision hash of stm-generic.
/// Until we have an stm base lib this function is implemented in stmlog.
/// @return Git revision hash.
const char* GitHash();

}  // namespace stm


#endif  // BOSCH_VRTE_STM_VERSION_HPP_INCLUDED
