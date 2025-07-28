#include <iostream>

#include "impl_type_Bar2.hpp"
#include "FactoryAggregator.hpp"

//Has to be generated, as it is dependent on service-specific files and datatypes
//One file for each datatype per executable (requires change to current tool, not only a ftl-change)
//maybe impl-type generator could be adapted

template<>
FactoryAggregator<Bar2>& FactoryAggregator<Bar2>::getFactoryAggregator()
{
    static FactoryAggregator<Bar2> instance{};
    return instance;
};
