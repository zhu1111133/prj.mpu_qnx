#include <iostream>

#include "impl_type_Bar.hpp"
#include "FactoryAggregator.hpp"

//Has to be generated, as it is dependent on service-specific files and datatypes
//One file for each datatype per executable (requires change to current tool, not only a ftl-change)
//maybe impl-type generator could be adapted

template<>
FactoryAggregator<Bar>& FactoryAggregator<Bar>::getFactoryAggregator()
{
    static FactoryAggregator<Bar> instance{};
    return instance;
};
