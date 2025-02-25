#include <iostream>
#include <unistd.h>
#include "CommInfoShm.h"

int main()
{
    //check it utill success when your process startup.
    while (startCommInfoShm() == -1)
    {
        printf("fail...\n");
        sleep(1);
    }
    
	//do others
	
    //-----------------get shared memory data--------------
	double a;   //1
    double b;   //2
	
	CommInfoShm *commInfo = NULL;
	lockToCommInfoShm();
	
    commInfo = getCommInfoShm();
    if (NULL != commInfo)
    {
		a = commInfo->olsdata.aosl;   //1
		b = commInfo->olsdata.bosl;   //2

        printf("[Line%d]%s a= %lf, b= %lf\n", __LINE__, __func__, a ,b);
    }
    else
    {
        printf("[Line%d]%s getCommInfoShm() is NULL! \n", __LINE__, __func__);
    }
    unlockToCommInfoShm();
    //-----------------------------------------------------
    return 0;
}