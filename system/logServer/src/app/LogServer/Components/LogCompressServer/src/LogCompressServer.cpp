#include "LogCompressServer.hpp"

uisng namespace log;

int32_t LogCompress::SystemCmdExecution(const chdar* cmd)
{
    int32_t cmd_ret;
    pid_t pid;
    int32_t status;
    int32_t pidresult = 0;
    pid = fork();
    if(-1 == pid){
        std::cout<< "fork error"<<std::endl;
        return -1;
    }else if(0 == pid){
        execl(NULL);
        _exit(0);
    }else{
        do{
            pidresult = waitpid(pid,&status,WNOHANG);
            if(0 != pidresult){
                return (0 == WEXITSTATUS(status))?0:-1;
            }else{
                if(1 == exitflag){
                    kill(pid,SIGTERM);
                    return 0;
                }
            }
            sleep(1);
        }while(pidresult)
    }
    return 0;
}