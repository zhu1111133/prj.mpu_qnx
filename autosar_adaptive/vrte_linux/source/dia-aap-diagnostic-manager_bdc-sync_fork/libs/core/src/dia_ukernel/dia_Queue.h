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
 * \copyright  (c) 2020 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_UCORE_QUEUE_H_INCLUDED
#define DIA_UCORE_QUEUE_H_INCLUDED

#include <dia_core.h>
#include <condition_variable>
#include <mutex>

namespace dia {

namespace ukernel {

template<typename _T>
class Queue
{
public:
   //! class constructor
   Queue( const std::string& queueName, uint16_t queueSize )
      : m_CurrentState( State::OPEN ),
        m_CurrentSize( 0 ),
        m_MaxSize( queueSize ),
        m_QueueName( queueName )
   {
   }

   // Queue will be opened automatically in constructor, therefore open() is only a dummy method for compatibility reason
   tDiaResult open() noexcept
   {
      return DIA_SUCCESS;
   }

   // Pushing data is not allowed any more, when the queue is closed
   tDiaResult close() noexcept
   {
      std::unique_lock<std::mutex> lock( m_Mutex );

      m_CurrentState = State::CLOSED;
      // Notify all consumers.
      m_CondVarGetElement.notify_all();

      return DIA_SUCCESS;
   }

   // Push f_Value to queue. Blocks if queue is full.
   tDiaResult addElement( _T const& f_Value ) noexcept
   {
      tDiaResult returnValue { DIA_SUCCESS };
      // Create temporary queue.
      decltype( m_List ) tmpList;

      tmpList.push_back( f_Value );
      // Pushing with lock, only using list<>::splice().
      {
         std::unique_lock<std::mutex> lock( m_Mutex );

         // Wait until there is space in the queue.
         while( m_CurrentSize == m_MaxSize )
         {
            m_CondVarAddElement.wait( lock );
         }

         // Check that the queue is not closed and thus pushing is allowed.
         if( m_CurrentState == State::CLOSED )
         {
            DIA_TR_FAT( "Trying to push to a closed queue." );
            returnValue = DIA_FAILED;
         }
         else
         {
            // Push to queue.
            m_CurrentSize += 1U;
            m_List.splice( m_List.end(), tmpList, tmpList.begin() );

            // Wake up one popping thread.
            if( m_CurrentSize == 1U )
            {
               m_CondVarGetElement.notify_one();
            }
         }
      }

      return returnValue;
   }

   // Pop value from queue and write to f_value
   //
   // If this succeeds, DIA_SUCCESS is returned. DIA_FAILED is returned if the queue is empty and was closed.
   tDiaResult getElement( _T& f_Value ) noexcept
   {
      decltype( m_List ) tmpList;
      // Pop into tmpList which is finally written out.
      {
         std::unique_lock<std::mutex> lock( m_Mutex );

         // If there is no item then we wait until there is one.
         while( m_List.empty() && m_CurrentState != State::CLOSED )
         {
            m_CondVarGetElement.wait( lock );
         }

         // If the queue was closed and the list is empty then we cannot return anything.
         if( m_List.empty() && m_CurrentState == State::CLOSED )
         {
            return DIA_FAILED;
         }
         // If we reach here then there is an item, get it.
         m_CurrentSize -= 1U;
         tmpList.splice( tmpList.begin(), m_List, m_List.begin() );
         // Wake up one pushing thread.
         m_CondVarAddElement.notify_one();
      }

      // Write out f_Value.
      f_Value = tmpList.front();

      return DIA_SUCCESS;
   }

   size_t getSize() noexcept
   {
      std::unique_lock<std::mutex> lock( m_Mutex );

      return m_CurrentSize;
   }

private:
   // Whether the queue is running or closed.
   enum class State
   {
      OPEN,
      CLOSED
   };

   // The current state.
   State m_CurrentState;
   // The current size.
   size_t m_CurrentSize;
   // The maximal size.
   size_t m_MaxSize;
   // The condition variables to use for pushing/popping.
   std::condition_variable m_CondVarAddElement;
   std::condition_variable m_CondVarGetElement;
   // The mutex for locking the queue.
   std::mutex m_Mutex;
   // The list that the queue is implemented with.
   std::list<_T> m_List;

   std::string m_QueueName;
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_QUEUE_H_INCLUDED
