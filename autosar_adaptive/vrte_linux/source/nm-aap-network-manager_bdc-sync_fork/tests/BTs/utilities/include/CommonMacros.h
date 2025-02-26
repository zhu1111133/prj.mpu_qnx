
#ifndef COMMON_MACROS_H
#define COMMON_MACROS_H

#define KILL_TCPDUMP()  // Not required (Python script will kill)
#define KILL_NM()       SEND_SIGTERM_TO_NM()
#define SYNC_LOG()      std::this_thread::sleep_for(std::chrono::milliseconds(10000));

#ifdef NM_SYSTEM_NAME
#define SEND_SIGTERM_TO_NM()                                                        \
if(strncmp(NM_SYSTEM_NAME, "QNX", strlen("QNX")) == 0){                             \
    if (-1 == system("#/bin/bash \nslay -15 -f rb-nm\n"))                           \
    std::cout << "send SIGTERM error" << std::endl;                                 \
}else{                                                                              \
    if (-1 == system("#/bin/bash \nps | grep rb-nm | grep -v grep | awk {\'print $1\'} | xargs kill -15\n")) \
    std::cout << "send SIGTERM error" << std::endl;                                 \
}
#endif // NM_SYSTEM_NAME
#endif // COMMON_MACROS_H