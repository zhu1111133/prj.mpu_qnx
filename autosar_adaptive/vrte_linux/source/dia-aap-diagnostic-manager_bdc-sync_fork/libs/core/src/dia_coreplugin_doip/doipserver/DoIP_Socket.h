/*!
 * \file
 *
 * \brief      Socket-implementation for DoIP
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip
 *
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DOIP_SOCKET_H
#define DOIP_SOCKET_H
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>

namespace dia {

namespace doip {

class DoIP_Socket
{
public:
   DoIP_Socket()
      : mFd( -1 )
   {
   }

   DoIP_Socket( int fd )
      : mFd( fd )
   {
   }

   virtual ~DoIP_Socket()
   {
   }

   virtual int create( int domain, int type, int protocol )
   {
      mFd = ::socket( domain, type, protocol );

      return mFd;
   }

   virtual int bind( const struct sockaddr* addr, socklen_t addren )
   {
      return ::bind( mFd, addr, addren );
   }

   virtual int listen( int backlog )
   {
      return ::listen( mFd, backlog );
   }

   virtual int accept( struct sockaddr* addr, socklen_t* addren )
   {
      return ::accept( mFd, addr, addren );
   }

   virtual ssize_t send( const void* buf, size_t len )
   {
      return ::send( mFd, buf, len, 0 );
   }

   virtual ssize_t read( void* buf, size_t len )
   {
      return ::read( mFd, buf, len );
   }

   virtual ssize_t sendto( const void* buf, size_t len, int flags, const struct sockaddr* dest_addr, socklen_t addrlen )
   {
      return ::sendto( mFd, buf, len, flags, dest_addr, addrlen );
   }

   virtual ssize_t recvfrom( void* buf, size_t len, int flags, struct sockaddr* src_addr, socklen_t* addrlen )
   {
      return ::recvfrom( mFd, buf, len, flags, src_addr, addrlen );
   }

   /// @brief set file descriptor
   /// @param fd
   virtual void setFd( int fd )
   {
      mFd = fd;
   }

   /// @brief get file descriptor
   /// @return
   virtual int getFd()
   {
      return mFd;
   }

   virtual int setsockopt( int level, int optname, const void* optval, socklen_t optlen )
   {
      return ::setsockopt( mFd, level, optname, optval, optlen );
   }

   virtual int getsockopt( int level, int optname, void* optval, socklen_t* optlen )
   {
      return ::getsockopt( mFd, level, optname, optval, optlen );
   }

   virtual int shutdown( int how )
   {
      return ::shutdown( mFd, how );
   }

   virtual int close()
   {
      int res = ::close( mFd );

      mFd = -1;

      return res;
   }

private:
   int mFd; // file descriptor
};

} // namespace doip

} // namespace dia

#endif
