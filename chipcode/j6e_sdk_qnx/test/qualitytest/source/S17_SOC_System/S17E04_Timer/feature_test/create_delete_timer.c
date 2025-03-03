#define _POSIX_C_SOURCE 199309L

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <time.h>
#include <unistd.h>

#define NUM_TIMERS 4
#define TIMER_INTERVAL_SEC 1
#define TIMER_INTERVAL_NSEC 0
#define PRINT_INTERVAL 120 //Print every 2 minutes

timer_t timers[NUM_TIMERS];
int timer_creation_count = 0;
int time_1_cnt = 0;
int time_3_cnt = 0;
void timer_handler(int signo, siginfo_t *si, void *uc) {
	

	if(1+SIGRTMIN == signo){
		time_1_cnt++;
		
	}
	if(3+SIGRTMIN == signo){
		time_3_cnt++;
	}
	
	if(time_1_cnt % (PRINT_INTERVAL /TIMER_INTERVAL_SEC) == 0){
		printf("Timer %d triggered!\n", signo-SIGRTMIN);
	}
}

 // Create and start periodic timer
void create_timer(timer_t *timer, int timer_id) {
    struct sigevent sev;
    struct itimerspec its;
    struct sigaction sa;

    // Set timer event handler function
    sa.sa_flags = SA_SIGINFO;
    sa.sa_sigaction = timer_handler;
    sigemptyset(&sa.sa_mask);
    sigaction(SIGRTMIN + timer_id, &sa, NULL);

    // Set timer event notification
    sev.sigev_notify = SIGEV_SIGNAL;
    sev.sigev_signo = SIGRTMIN + timer_id;//Specify what signal to use
    sev.sigev_value.sival_ptr = &timer_id;

    // Create timer
    if (timer_create(CLOCK_REALTIME, &sev, timer) == -1) {
        perror("timer_create");
        exit(EXIT_FAILURE);
    }

	timer_creation_count++;
    // Set the initial and interval time of the timer
    its.it_value.tv_sec = TIMER_INTERVAL_SEC;
    its.it_value.tv_nsec = TIMER_INTERVAL_NSEC;
    its.it_interval.tv_sec = TIMER_INTERVAL_SEC;  // Set to trigger periodically
    its.it_interval.tv_nsec = TIMER_INTERVAL_NSEC;

    // Start timer
    if (timer_settime(*timer, 0, &its, NULL) == -1) {
        perror("timer_settime");
        exit(EXIT_FAILURE);
    }
}

int main() {
    // Create and start four periodic timers
	printf("The timer process starts running\n");
    for (int i = 0; i < NUM_TIMERS; ++i) {
        create_timer(&timers[i], i);
    }
	int num_iterations = /*86400*/10;//24h

    // Start and stop two timers in a loop
   while(time_1_cnt < num_iterations )
    {

        // Stop the 0th and 1st timers
        timer_delete(timers[0]);
        timer_delete(timers[2]);

        //Recreate and start the 0th and 1st timer
        create_timer(&timers[0], 0);
        create_timer(&timers[2], 2);
    }
	//check 
	if((time_1_cnt > num_iterations-1) && (time_3_cnt > num_iterations-1)){
		printf("timer created %d times\r\n", timer_creation_count);
		printf("Timer test pass\r\n");
	}
	
    // Delete all timers
    for (int i = 0; i < NUM_TIMERS; ++i) {
        timer_delete(timers[i]);
    }

    return 0;
}
