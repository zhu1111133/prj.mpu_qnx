/*!
 * \file
 *
 * \brief      template for threadsafe queues
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_QUEUE_H_INCLUDED
#define DIA_UCORE_QUEUE_H_INCLUDED

// project headers
#include <dia_core.h>

// C++ standard library headers
#include <condition_variable>
#include <functional>
#include <mutex>


namespace dia {

namespace ukernel {

template<typename _T>
class Queue
{
public:
   //! class constructor
   Queue( const std::string& f_queueName, uint16_t f_queueSize )
      : m_currentState( State::OPEN ),
        m_maxSize( f_queueSize ),
        m_queueName( f_queueName )
   {
   }

   //! Queue will be opened automatically in constructor, therefore open() is only a dummy
   //!  method for compatibility reason
   tDiaResult open() noexcept
   {
      return DIA_SUCCESS;
   }

   //! Pushing data is not allowed any more, when the queue is closed
   tDiaResult close() noexcept
   {
      DIA_TR_SCOPE();
      std::unique_lock<std::mutex> lock( m_mutex );

      m_currentState = State::CLOSED;
      // Notify all consumers.
      m_condVarGetElement.notify_all();

      return DIA_SUCCESS;
   }

   //! Push element to queue. Blocks if queue is full.
   //!
   //! \param[in] f_value   -- element to add
   //! \param[in] f_atBegin -- true add element at front, otherwise at the end of the queue
   //!
   //! \retval DIA_SUCCESS -- if element could be added
   //! \retval DIA_FAILED  -- if queue is closed
   tDiaResult addElement( _T& f_value, bool f_atBegin = false ) noexcept
   {
      std::vector<_T> vec { f_value };

      return addVectorOfElements( vec, f_atBegin );
   }

   //! Push elements to queue. Blocks if queue is full.
   //!
   //! \param[in] f_vector  -- vector of elements to add
   //! \param[in] f_atBegin -- true add elements at front, otherwise at the end of the queue
   //!
   //! \retval DIA_SUCCESS -- if elements could be added
   //! \retval DIA_FAILED  -- if queue is closed
   tDiaResult addVectorOfElements( std::vector<_T>& f_vector, bool f_atBegin = false ) noexcept
   {
      DIA_TR_SCOPE();

      if( f_vector.size() > m_maxSize )
      {
         DIA_TR_ERR( "cannot add more elements (%u) than maximum queue size (%u)", f_vector.size(), m_maxSize );

         return DIA_FAILED;
      }

      tDiaResult returnValue { DIA_SUCCESS };
      // Create temporary queue.
      decltype( m_list ) tmpList;

      for(auto elem : f_vector)
      {
         tmpList.push_back( elem );
      }

      // Pushing with lock, only using list<>::splice().
      {
         std::unique_lock<std::mutex> lock( m_mutex );

         // Wait until there is space in the queue.
         size_t const addSize { tmpList.size() };

         while( ( ( m_list.size() + addSize ) > m_maxSize ) && ( State::CLOSED != m_currentState ) )
         {
            m_condVarAddElement.wait( lock );
         }

         // Check that the queue is not closed and thus pushing is allowed.
         if( State::CLOSED == m_currentState )
         {
            DIA_TR_FAT( "Trying to push to a closed queue." );
            returnValue = DIA_FAILED;
         }
         else
         {
            // Push to queue.
            if( f_atBegin )
            {
               m_list.splice( m_list.begin(), tmpList );
            }
            else
            {
               m_list.splice( m_list.end(), tmpList );
            }

            // Wake up one popping thread.
            if( addSize == m_list.size() )
            {
               m_condVarGetElement.notify_one();
            }
         }
      }

      return returnValue;
   }

   //! Pop value from queue and write to f_value
   //!
   //! \param[out] f_value -- element taken out of the queue
   //!
   //! \return State of the getting an element operation
   //! \retval DIA_SUCCESS if getting element was successful
   //! \retval DIA_FAILED is returned if the queue is empty and/or was closed
   tDiaResult getElement( _T& f_value ) noexcept
   {
      DIA_TR_SCOPE();
      decltype( m_list ) tmpList;
      // Pop into tmpList which is finally written out.
      {
         std::unique_lock<std::mutex> lock( m_mutex );

         // If there is no item then we wait until there is one.
         while( m_list.empty() && ( State::CLOSED != m_currentState ) )
         {
            m_condVarGetElement.wait( lock );
         }

         // If the list is empty, we cannot return anything.
         if( m_list.empty() )
         {
            if( State::CLOSED == m_currentState )
            {
               return DIA_FAILED;
            }
            else
            {
               DIA_TR_ERR( "We should not come here, because of the previous condition. Maybe something spurious?" );

               // We could either return getElement( f_value ); which might be a bit critical due to recursion on the stack
               // or we could return DIA_FAILED
               return DIA_FAILED;
            }
         }

         // If we reach here then there is an item, get it.
         tmpList.splice( tmpList.begin(), m_list, m_list.begin() );
         // Wake up one pushing thread.
         m_condVarAddElement.notify_one();
      }

      // Write out f_value.
      f_value = tmpList.front();

      return DIA_SUCCESS;
   }

   //! Get the size of the queue (thread safe)
   size_t getSize() noexcept
   {
      std::unique_lock<std::mutex> lock( m_mutex );

      return m_list.size();
   }

   //! Remove all elements from the queue using a provided compare function.
   //!
   //! \param[in] f_compareFunction -- Function which will be used for comparison (if true element will be removed)
   //!
   //! \return Status code if an element could be removed or not.
   //! \retval DIA_E_NOT_FOUND -- no element was removed
   //! \retval DIA_SUCCESS     -- at least one element was removed
   tDiaResult removeElements( std::function<bool (_T)> f_compareFunction )
   {
      DIA_TR_SCOPE();
      tDiaResult retCode { DIA_E_NOT_FOUND };

      std::unique_lock<std::mutex> lock( m_mutex );

      for( auto iter { m_list.begin() }; iter != m_list.end(); )
      {
         if( f_compareFunction( *iter ) )
         {
            iter = m_list.erase( iter );
            // we removed at least one element
            retCode = DIA_SUCCESS;
         }
         else
         {
            ++iter;
         }
      }

      return retCode;
   }

private:
   //! Whether the queue is running or closed.
   enum class State
   {
      OPEN,
      CLOSED
   };

   // The current state.
   State m_currentState;
   // The maximal size.
   size_t m_maxSize;
   // The condition variable to use for pushing.
   std::condition_variable m_condVarAddElement;
   // The condition variable to use for popping.
   std::condition_variable m_condVarGetElement;
   // The mutex for locking the queue.
   std::mutex m_mutex;
   // The list that the queue is implemented with.
   std::list<_T> m_list;
   // Name of the queue
   std::string m_queueName;
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_QUEUE_H_INCLUDED
