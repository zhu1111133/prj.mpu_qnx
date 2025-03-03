//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================
#ifndef OBSERVER_HPP_INCLUDED
#define OBSERVER_HPP_INCLUDED

#include <cassert>
#include <cstdint>

#include "ara/core/vector.h"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace common
{

/// @brief Observer template class
/// @details Template implementation of the "Observer" design pattern, The pattern consists of two classes
///          (Observer & Observable).
///          In the Observer pattern the "Observable" object notifies the attached "Observer" object/s of an update.
/// @todo The current implementation of Observer/Observable class doesn't fully support move construction.
///       If the Observer object is move constructed, the links from the Observable class will be invalid.
///       This limitation should be resolved.
template <typename Type_Observable>
class Observer
{
public:
    /// @brief Constructor
    Observer() = default;

    /// @brief Destructor
    virtual ~Observer() = default;

    /// @brief No Copy Constructor
    Observer(const Observer&) = delete;
    /// @brief No Copy Assignment
    Observer& operator=(const Observer&) = delete;
    /// @brief No Move Assignment
    Observer& operator=(Observer&&) = delete;

    /// @brief Update Data
    /// @details Update method to be called by the observed object to receive updates.
    /// @param [in]  f_observable_r     Observable as reference.
    virtual void updateData(const Type_Observable& f_observable_r) noexcept (true)  = 0;

protected:
    /// @brief Move Constructor
    Observer(Observer&&) = default;
};

/// @brief Observable template class
/// @details Template implementation of the "OBSERVER DESIGN PATTERN". The pattern consists of two classes
///          (Observer & Observable).
///          In this pattern the "Observable" object notifies the attached "Observer" object/s of updates in a callback.
/// @todo The current implementation of Observer/Observable class doesn't fully support move construction.
///       If the Observer object is move constructed, the links from the Observable class will be invalid.
///       This limitation should be resolved.
template <typename Type_Observable>
class Observable
{
public:
    /// @brief Default Constructor
    Observable(void) = default;

    /// @brief Default Destructor
    virtual ~Observable() = default;

    /// @brief No Copy Constructor
    Observable(const Observable&) = delete;
    /// @brief No Copy Assignment
    Observable& operator=(const Observable&) = delete;
    /// @brief No Move Assignment
    Observable& operator=(Observable&&) = delete;

    /// @brief Attach Observer
    /// @details Attaches an observer to the Observable object to receive updates.
    /// @param [in] f_observer_r      Observer object reference to be added to the observers array
    /// @warning    Attach may throw std::exceptions
    void attachObserver(Observer<Type_Observable>& f_observer_r) noexcept(false)
    {
        observers.push_back(&f_observer_r);
    }

protected:
    /// @brief Move Constructor
    Observable(Observable&&) = default;

    /// @brief Push Results To Observers
    /// @details Send updates to all attached observers.
    void pushResultToObservers() noexcept(true)
    {
        for (auto& observer : observers)
        {
            // We can be sure that *this is of type Type_Observable, anything else would be a programming error.
            // The runtime checks performed by dynamic_cast are not necessary.
            assert(dynamic_cast<Type_Observable&>(*this));
            observer->updateData(static_cast<Type_Observable&>(*this));
        }
    }

private:
    /// Observers attached to the observable object
    ara::core::Vector<Observer<Type_Observable>*> observers{};
};

}  // namespace common
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
