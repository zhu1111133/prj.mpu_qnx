#include <iostream>
#include <memory>

template <class BT>
class FactoryPlant {
public:
    virtual std::unique_ptr<BT> createInstance() = 0;
    virtual ~FactoryPlant() {}
};

// Factory using smart pointers
template <class BT, class ST>
class Factory : public FactoryPlant<BT> {
public:
    std::unique_ptr<BT> createInstance() override {
        return std::make_unique<ST>();
    }
};