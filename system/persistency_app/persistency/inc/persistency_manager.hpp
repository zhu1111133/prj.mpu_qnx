#ifndef PERSISTENCY_MANAGER_HPP
#define PERSISTENCY_MANAGER_HPP
#include "persistency_storagehandler.hpp"
#include "persistency_skelton.hpp"
namespace pdm{

class PersistencyManager : public StorageHandler
{
public:
    PersistencyManager()
    {
        std::cout << "Storage handler constructor called" << std::endl;
    }
    ~PersistencyManager() = default;

    void OfferAllServices() { publisher.OfferAllServices(); }
    void StopAllServices() { publisher.StopAllServices(); }

    // Provide access to the publisher (const and non-const)
    pdm::PersistencyServicePublisher& GetPublisher() { return publisher; }
    const pdm::PersistencyServicePublisher& GetPublisher() const { return publisher; }

private:
    pdm::PersistencyServicePublisher publisher;
    // Add any additional PersistencyManager-specific methods here
};
    
}
#endif