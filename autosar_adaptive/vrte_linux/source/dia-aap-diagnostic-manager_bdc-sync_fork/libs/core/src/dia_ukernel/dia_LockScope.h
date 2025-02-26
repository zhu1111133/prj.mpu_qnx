/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2018-2019 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_LOCK_SCOPE_H_INCLUDED
#define DIA_UCORE_LOCK_SCOPE_H_INCLUDED

namespace dia {

namespace ukernel {

class Lock;

class LockScope
{
public:
   //! class constructor, automatically locks the given mutex
   explicit LockScope( Lock& rLock );

   //! class destructor, automatically unlocks the mutex
   virtual ~LockScope();

   //! deprecated default constructor (no implementation)
   LockScope() = delete;

   //! deprecated copy constructor (no implementation)
   LockScope( const LockScope& ) = delete;

   //! deprecated assignment operator (no implementation)
   LockScope& operator=( const LockScope& )& = delete;

protected:
   //! reference to the mutex we are locking/unlocking automatically
   Lock& mLock; // lint !e1725: a reference to a lock object is intended here. copy construction and assignment for this class are blocked.
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_LOCK_SCOPE_H_INCLUDED
