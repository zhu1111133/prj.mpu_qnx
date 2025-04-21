#ifndef FACTORY_H
#define FACTORY_H
#include <iostream>
#include <memory>
/* PRQA S 2400 EOF #RB_DEVIATION_PJ-W3_qacpp_2400 */
template <class BT>
class FactoryPlant {
public:
    virtual std::unique_ptr<BT> createInstance() = 0;
    virtual ~FactoryPlant() = default;
};

// Factory using smart pointers
template <class BT, class ST>
class Factory : public FactoryPlant<BT> {
public:
    std::unique_ptr<BT> createInstance() override {
        return std::make_unique<ST>();
    }
};
#endif
