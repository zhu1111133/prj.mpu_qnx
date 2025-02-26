/*!
 * \file
 *
 * \brief      Contains a template for a LiFo RingBuffer
 *
 * \details    -
 *
 * \component  Diagnostics
 *
 * \ingroup
 *
 * \copyright  (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
 */

#ifndef TESTS_RBDIAG_UDSSERVICES_TEST_APP_SRC_LIFO_RINGBUFFER_H_
#define TESTS_RBDIAG_UDSSERVICES_TEST_APP_SRC_LIFO_RINGBUFFER_H_

#include <vector>
//#include <dia_trace.h>

/**
 * LiFo Buffer which can also be used as FiFo when using pop_oldest instead of pop_newest
 */
template<class T>
class LiFoRingbuffer
{
public:
   LiFoRingbuffer() = delete;

   LiFoRingbuffer( size_t const bufferSize, T const initValue )
      : m_bufferSize( std::max( bufferSize, static_cast<size_t>( 1U ) ) ),
        m_InitValue( initValue )
   {
      reset();
   }

   virtual ~LiFoRingbuffer()
   {
   }

   //! reset ringbuffer
   void reset()
   {
      m_buffer.resize( m_bufferSize );
      std::fill( m_buffer.begin(), m_buffer.end(), m_InitValue );
      m_index   = 0U;
      m_actSize = 0U;
   }

   //! add new element into ringbuffer
   void add( T const value )
   {
      m_buffer[m_index] = value;
      increment();
   }

   //! remove oldest element from ringbuffer and return it within value.
   //! If the ringbuffer is empty, the function returns false and does not fill "value"
   //! If the ringbuffer contains at least one element, the oldest element is returned (FiFo mode)
   //! Contrarily to get_oldest the ringbuffer is changed by this function
   bool pop_oldest( T& value )
   {
      bool retVal = get_oldest( value );

      if( m_actSize > 0U )
      {
         --m_actSize;
      }

      return retVal;

      /* alternative implementation which doubles code
         if (m_actSize > 0U)
         {
         int32_t firstIndex = static_cast<int32_t>(m_index) - static_cast<int32_t>(m_actSize);
         if (firstIndex < 0)
         {
            firstIndex += m_bufferSize;
         }
         value = m_buffer[firstIndex];
         --m_actSize;
         }
         else
         {
         DIA_TR_WRN("Attention: requesting a non-existing element");
         return false;
         }
         return true; */
   }

   //! get oldest element from ringbuffer and return it within value.
   //! If the ringbuffer is empty, the function returns false and does not fill "value"
   //! If the ringbuffer contains at least one element, the oldest element is returned (FiFo mode).
   //! The ringbuffer remains unchanged.
   bool get_oldest( T& value ) const
   {
      if( m_actSize > 0U )
      {
         int32_t firstIndex = static_cast<int32_t>( m_index ) - static_cast<int32_t>( m_actSize );

         if( firstIndex < 0 )
         {
            firstIndex += static_cast<int32_t>( m_bufferSize );
         }
         value = m_buffer[firstIndex];
      }
      else
      {
//         DIA_TR_WRN("Attention: requesting a non-existing element");
         return false;
      }

      return true;
   }

   //! remove newest element from ringbuffer and return it within value.
   //! If the ringbuffer is empty, the function returns false and does not fill "value"
   //! If the ringbuffer contains at least one element, the newest element is returned (LiFo mode)
   bool pop_newest( T& value )
   {
      if( m_actSize > 0U )
      {
         --m_actSize;
         m_index = dec( m_index );
         value   = m_buffer[m_index];
      }
      else
      {
//         DIA_TR_WRN("Attention: requesting a non-existing element");
         return false;
      }

      return true;
   }

   //! This function returns the newest n elements which had been added to the ringbuffer.
   //! If n is larger than the size of the ringbuffer, some of the elements will be filled
   //! with the initial value or with a value which had been added sometime in the past.
   //! If n is e.g. double the ringbuffer size, the same elements will be provided twice.
   void getLast_n( std::vector<T>& values, uint32_t const n ) const
   {
      size_t curBufferIndex { m_index };

      curBufferIndex = dec( curBufferIndex );
      values.resize( n );

      for( size_t curIndex { 0 }; curIndex < n; ++curIndex )
      {
         values[curIndex] = m_buffer[curBufferIndex];
         curBufferIndex   = dec( curBufferIndex );
      }
   }

private:
   //! helper function to increment the index which points behind the latest added element
   void increment()
   {
      m_index = ( m_index + 1U ) % m_bufferSize;

      if( m_actSize < m_bufferSize )
      {
         ++m_actSize;
      }
   }

   //! helper function which returns a decrement of the given index "index"
   size_t dec( size_t index ) const
   {
      if( 0U == index )
      {
         return( m_bufferSize - 1U );
      }

      return index - 1U;
   }

   size_t const   m_bufferSize;   //!< maximum size of the ringbuffer
   size_t         m_actSize;      //!< current size of the ringbuffer, i.e. number of sensible elements in the ringbuffer
   std::vector<T> m_buffer;       //!< the ringbuffer itself
   size_t         m_index { 0u }; //!< index which points to the position in m_buffer where the next element will be added
   T const        m_InitValue;    //!< initial value which is used to pre-fill the ringbuffer
};

#endif // TESTS_RBDIAG_UDSSERVICES_TEST_APP_SRC_LIFO_RINGBUFFER_H_
