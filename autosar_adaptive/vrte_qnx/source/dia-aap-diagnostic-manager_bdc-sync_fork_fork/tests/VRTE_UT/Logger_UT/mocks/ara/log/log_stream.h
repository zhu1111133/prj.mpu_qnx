#ifndef ARA_LOG_LOG_STREAM_H_
#define ARA_LOG_LOG_STREAM_H_
class LogStream
{
public:
   template<typename T>
   LogStream& operator<<( const T& )
   {
      return *this;
   }
};

#endif /* ARA_LOG_LOG_STREAM_H_ */
