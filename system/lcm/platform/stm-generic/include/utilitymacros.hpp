#ifndef BOSCH_VRTE_STM_UTILITYMACROS_HPP_INCLUDED
#define BOSCH_VRTE_STM_UTILITYMACROS_HPP_INCLUDED

/// @brief: Macro to delete the copy and move constructors and assignment operators.

#define DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(className)                                                    \
    className(const className&) = delete;         /*PRQA S 1030*/                                                                    \
    className(className&&) = delete;               /*PRQA S 1030*/                                                                       \
    className& operator=(const className&) = delete;      /*PRQA S 1030*/                                                                \
    className& operator=(className&&) = delete   /*PRQA S 1030*/  

#endif  // BOSCH_VRTE_STM_UTILITYMACROS_HPP_INCLUDED
