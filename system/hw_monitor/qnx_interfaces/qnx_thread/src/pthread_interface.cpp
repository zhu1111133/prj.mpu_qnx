#include "pthread_interface.h"
#ifdef QNX_VERSION
#include <sys/neutrino.h> //here is not for J6E
#endif
namespace bosch {
namespace hwmonitor {
namespace pthread {

/*wrapper function for pthread_attr_init*/
int32_t PThread::w_pthread_attr_init(pthread_attr_t *attr)
{
  return pthread_attr_init(attr);
}

/*wrapper function for pthread_attr_setdetachstate*/
int32_t PThread::w_pthread_attr_setdetachstate(pthread_attr_t *attr, int32_t detachstate)
{
   return pthread_attr_setdetachstate(attr ,detachstate);
}

/*wrapper function for pthread_create*/
int32_t PThread::w_pthread_create( pthread_t* thread,const pthread_attr_t* attr,void* (*start_routine)(void* ),void* arg )/* PRQA S 2988 ++ #RB_DEVIATION_dataflow_2988  here is to mock orinal api with same usage, so ignore QAC here*/
{
   return  pthread_create(thread,attr,start_routine,arg);/* PRQA S 0228 EOF #RB_DEVIATION_PJ-W3_qacpp_0228 */
}

/*wrapper function for pthread_join*/
/*PRQA S 5003 EOF*/
int32_t PThread::w_pthread_join(pthread_t __th, void **__thread_return)/* PRQA S 2988 ++ #RB_DEVIATION_dataflow_2988  here is to mock orinal api with same usage, so ignore QAC here*/
{
    return pthread_join(__th, __thread_return);
}

/*wrapper function for pthread_setcancelstate*/
int32_t PThread::w_pthread_setcancelstate (int32_t __state, int32_t *__oldstate)
{
    return pthread_setcancelstate(__state, __oldstate);
}

/*wrapper function for pthread_setcanceltype*/
int32_t PThread::w_pthread_setcanceltype (int32_t __type, int32_t *__oldtype)
{
    return pthread_setcanceltype(__type, __oldtype);
}

/*wrapper function for pthread_cancel*/
int32_t PThread::w_pthread_cancel (pthread_t __th)
{
    return pthread_cancel(__th);
}

/*wrapper function for pthread_testcancel*/
void PThread::w_pthread_testcancel (void)
{
   pthread_testcancel();
}

/*wrapper function for ThreadCtl*/
int32_t PThread::w_ThreadCtl(int32_t cmd, void * data)
{
#ifdef QNX_VERSION
   return  ThreadCtl(cmd,data);
#else
   (void*)data;
   cmd = 0;
   return  1;
#endif
}
}
}
}
