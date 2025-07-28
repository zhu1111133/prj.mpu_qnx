/*!
 * \file
 *
 * \brief      Contains a template for a RingBuffer
 *
 * \details    -
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_RINGBUFFER_H_INCLUDED
#define DIA_UCORE_RINGBUFFER_H_INCLUDED
// project headers
#include <dia_Logger.h>
#include <dia_trace.h>

// 3rd library headers

// C++ standard library headers
#include <vector>


namespace dia {

namespace ukernel {

/**
 * Ringbuffer which can also be used as FiFo when using pop_oldest instead of pop_newest
 */
template<class T>
class Ringbuffer
{
public:
   Ringbuffer() = delete;

   Ringbuffer( size_t const f_BufferSize, T const f_InitValue )
      : m_bufferSize( std::max( f_BufferSize, static_cast<size_t>( 1U ) ) ),
        m_InitValue( f_InitValue )
   {
      reset();
   }

   virtual ~Ringbuffer()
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
   void add( T const f_Value )
   {
      m_buffer[m_index] = f_Value;
      increment();
   }

   //! remove oldest element from ringbuffer and return it within value.
   //! If the ringbuffer is empty, the function returns false and does not fill "f_Value"
   //! If the ringbuffer contains at least one element, the oldest element is returned (FiFo mode)
   //! Contrarily to get_oldest the ringbuffer is changed by this function
   bool popFirst( T& f_Value )
   {
      bool retVal { getFirst( f_Value ) };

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
         f_Value = m_buffer[firstIndex];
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
   bool getFirst( T& f_Value ) const
   {
      if( m_actSize > 0U )
      {
         f_Value = m_buffer[getOldestIndex()];
      }
      else
      {
         DIA_TR_WRN( "Attention: requesting a non-existing element" );

         return false;
      }

      return true;
   }

   //! remove newest element from ringbuffer and return it within value.
   //! If the ringbuffer is empty, the function returns false and does not fill "value"
   //! If the ringbuffer contains at least one element, the newest element is returned (LiFo mode)
   bool popLast( T& f_Value )
   {
      if( m_actSize > 0U )
      {
         --m_actSize;
         m_index = dec( m_index );
         f_Value = m_buffer[m_index];
      }
      else
      {
         DIA_TR_WRN( "Attention: requesting a non-existing element" );

         return false;
      }

      return true;
   }

   //! remove elements between f_StartIndex and f_EndIndex including both from ringbuffer.
   //! return true, if at least one element could be deleted (even if e.g. f_EndIndex is out of range).
   //! return false, if the range is negative or if not even f_StartIndex marks an existing element.
   bool popRange( uint32_t f_StartIndex, uint32_t f_EndIndex )
   {
      if( ( f_StartIndex < m_actSize ) && ( f_EndIndex >= f_StartIndex ) )
      {
         // ensure that f_EndIndex is in range
         if( f_EndIndex >= m_actSize )
         {
            f_EndIndex = static_cast<uint32_t>( m_actSize - 1U );
         }

         uint32_t nbofElemsToRemove { f_EndIndex + 1U - f_StartIndex };

         if( 0U == f_StartIndex )
         {
            // The first element(s) shall be removed. Only m_actSize needs to be adapted
            // Note that we leave this empty statement, because here we do not need to adapt m_index
         }
         else if( f_EndIndex + 1U == m_actSize )
         {
            // m_Index needs to be changed and finally also m_actSize
            // Note that % operation on negative numbers result in negative number.
            // Therefore we add m_bufferSize to ensure a positive number for the
            // modulo operation
            m_index = ( m_index + m_bufferSize - nbofElemsToRemove ) % m_bufferSize;
         }
         else if( f_StartIndex > m_actSize - f_EndIndex )
         {
            // The section which shall be deleted is somewhere in the middle
            // The last elements are moved
            uint32_t oldestIndex = getOldestIndex();
            uint32_t bufferStart { static_cast<uint32_t>( ( oldestIndex + f_StartIndex ) % m_bufferSize ) };
            uint32_t bufferEnd { static_cast<uint32_t>( ( oldestIndex + f_EndIndex ) % m_bufferSize ) };

            for( uint32_t index = 0; index < m_actSize - f_EndIndex; ++index )
            {
               m_buffer[( bufferStart + index ) % m_bufferSize] = m_buffer[( bufferEnd + 1U + index ) % m_bufferSize];
            }

            // m_Index needs to be changed and finally also m_actSize
            // Note that % operation on negative numbers result in negative number.
            // Therefore we add m_bufferSize to ensure a positive number for the
            // modulo operation
            m_index = ( m_index + m_bufferSize - nbofElemsToRemove ) % m_bufferSize;
         }
         else
         {
            // The section which shall be deleted is somewhere in the middle
            // The first elements are moved, because they are less than the last elements
            uint32_t oldestIndex = getOldestIndex();
            uint32_t bufferStart { static_cast<uint32_t>( ( oldestIndex + f_StartIndex ) % m_bufferSize ) };
            uint32_t bufferEnd { static_cast<uint32_t>( ( oldestIndex + f_EndIndex ) % m_bufferSize ) };

            for( uint32_t index = 0; index < f_StartIndex; ++index )
            {
               m_buffer[( bufferEnd + m_bufferSize - index ) % m_bufferSize] = m_buffer[( bufferStart + m_bufferSize - ( 1U + index ) ) % m_bufferSize];
            }
         }

         m_actSize -= nbofElemsToRemove;
      }
      else
      {
         DIA_TR_WRN( "requesting non-existing range" );

         return false;
      }

      return true;
   }

   size_t getNbofElems() const
   {
      return m_actSize;
   }

   T getElem( uint32_t f_Index ) const
   {
      if( f_Index >= m_actSize )
      {
         DIA_TR_ERR( "Index is out of range. Must be < %zu", m_actSize );

         return m_InitValue;
      }

      return m_buffer[( getOldestIndex() + f_Index ) % m_bufferSize];
   }

private:
   //! return the index of the oldest element in the ringbuffer. Return 0 if the ringbuffer is empty.
   //! Note that 0 can be a valid or an invalid index. This can be checked by requesting getNbofElems() > 0
   uint32_t getOldestIndex() const
   {
      if( 0U == m_actSize )
      {
         DIA_TR_WRN( "buffer is empty. 0 will be returned as oldest index" );

         return 0;
      }
      int32_t firstIndex { static_cast<int32_t>( m_index ) - static_cast<int32_t>( m_actSize ) };

      if( firstIndex < 0 )
      {
         firstIndex += static_cast<int32_t>( m_bufferSize );
      }

      return static_cast<uint32_t>( firstIndex );
   }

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
   size_t dec( size_t f_Index ) const
   {
      if( 0U == f_Index )
      {
         return( m_bufferSize - 1U );
      }

      return f_Index - 1U;
   }

   size_t const   m_bufferSize;   //!< maximum size of the ringbuffer
   size_t         m_actSize;      //!< current size of the ringbuffer, i.e. number of sensible elements in the ringbuffer
   std::vector<T> m_buffer;       //!< the ringbuffer itself
   size_t         m_index { 0U }; //!< index which points to the position in m_buffer where the next element will be added
   T const        m_InitValue;    //!< initial value which is used to pre-fill the ringbuffer
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_RINGBUFFER_H_INCLUDED
