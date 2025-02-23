#include<stdint.h>
#include<stdio.h>
#include<signal.h>
#include<fcntl.h>
#include<limits.h>
#include<sys/procfs.h>
#include<sys/neutrino.h>
#include<sys/states.h>
#include<dirent.h>
#include <ioctl.h>
#include "osal.h"
#include "get_loading.h"
#include "hw/led_common.h"


cur_load_t cur_load;

#define MAX_CPUS 32

unsigned int min_cpu_idle[MAX_CPUS];
unsigned int max_cpu_idle[MAX_CPUS];
unsigned int tot_cpu_idle[ MAX_CPUS ]; 

typedef struct process_tree_ process_tree;
typedef struct process_entry_ process_entry;
typedef struct thread_entry_ thread_entry;

struct process_tree_
{
    struct process_tree_        *next;
    int                 n_processes;
    int                 n_threads;
    uint64_t            idle_time[ MAX_CPUS ];
    uint64_t            kernel_time;
    uint64_t            user_time;
    uint64_t            total_time;
    process_entry *     process_list_p;
    long                magic;
};

struct process_entry_
{
    struct process_entry_ *     next;
    process_tree *      up;
    procfs_info         info;
    int32_t             total_memory;
    int                 n_threads;
    char                name[_POSIX_PATH_MAX];
    thread_entry *      thread_list_p;
    long                magic;
};

struct thread_entry_
{
    struct thread_entry_ *      next;
    process_entry *     up;
    uint64_t            time_used;
    procfs_status       status;
    long                magic;
};

const long MAGIC = 0x8BADF00D;

process_tree * free_process_trees = 0;
process_entry * free_process_entries = 0;
thread_entry * free_thread_entries = 0;

process_entry * new_process_entry (pid_t pid)
{
    process_entry * p;
    if (free_process_entries == NULL) {
        p = malloc(sizeof(*p));
    } else {
        p = free_process_entries;
        free_process_entries = p->next;
    }

    if (p != NULL) {
        memset(p, 0, sizeof(*p));
        p->info.pid = pid;
        p->magic = MAGIC;
    } else {
        perror("Couldn't allocate process entry");
        exit(1);
    }

    return p;
}

/* Allocate and init a new thread entry structure */

thread_entry * new_thread_entry (pid_t pid, int tid)
{
    thread_entry * t;
    if (free_thread_entries == NULL) {
        t = malloc(sizeof(*t));
    } else {
        t = free_thread_entries;
        free_thread_entries = t->next;
    }

    if (t != NULL) {
        memset(t, 0, sizeof(*t));
        t->status.pid = pid;
        t->status.tid = tid;
        t->magic = MAGIC;
    } else {
        perror("Couldn't allocate thread entry");
        exit(1);
    }
    return t;
}

process_tree * new_process_tree (void)
{
    process_tree * tree_p;

    if (free_process_trees == NULL) {
        tree_p = malloc(sizeof(*tree_p));
    } else {
        tree_p = free_process_trees;
        free_process_trees = tree_p->next;
    }

    if (tree_p == NULL) {
        perror("Couldn't allocate process tree");
        exit(1);
    }
    memset(tree_p, 0, sizeof(*tree_p));
    tree_p->magic = MAGIC;

    return tree_p;
}

/* Free a tree entry. */

void free_thread_entry (thread_entry * te_p)
{
    if (te_p != NULL) {
        te_p->magic = 0;

        te_p->next = free_thread_entries;
        free_thread_entries = te_p;
    }
}

/* free a process_entry
 */

void free_process_entry (process_entry * pe_p)
{
    if (pe_p != NULL) {
        pe_p->magic = 0;

        pe_p->next = free_process_entries;
        free_process_entries = pe_p;
    }
}

/* Free a process tree, freeing the process list as well */

void free_process_tree (process_tree * tree_p)
{
    process_entry * pe_p;
    void * tmp;

    pe_p = tree_p->process_list_p;
    while (pe_p != NULL) {
        thread_entry * te_p = pe_p->thread_list_p;

        while (te_p != NULL) {
            tmp = te_p->next;
            free_thread_entry(te_p);
            te_p = tmp;
        }

        tmp = pe_p->next;
        free_process_entry(pe_p);
        pe_p = tmp;
    }

    tree_p->magic = 0;
    tree_p->next = free_process_trees;
    free_process_trees = tree_p;
}


int procfs_get_process_name(int fd, char *filename, int length)
{
   static struct {
       procfs_debuginfo  info;
       char              buff[_POSIX_PATH_MAX];
   } name;

   if (devctl(fd, DCMD_PROC_MAPDEBUG_BASE, &name, sizeof(name), 0) != EOK) {
       return -1;
   }
   strncpy(filename, name.info.path, length);
   filename[length-1]='\0'; // strncpy might not zero-terminate if name.info.path is too long
   return 0;
}

process_entry * do_process(pid_t pid, int calc_mem)
{
    int                 fd;
    char                buff[128];
    static char *       e = "Unable to build the process tree";
    process_entry *     pe_p;

    pe_p = new_process_entry(pid);
    if (pe_p == NULL) {
        perror(e);
        exit(-1);
    }

    sprintf(buff, "/proc/%d/as", pid);
    
    if ((fd = open(buff, O_RDONLY)) == -1) {
        /* The pid may have died, just ignore it */
        free_process_entry(pe_p);
        return NULL;
    }

    if (devctl(fd, DCMD_PROC_INFO, &pe_p->info, sizeof(pe_p->info), NULL) != -1) {
        int             lasttid, tid;

        if (pe_p->info.flags & _NTO_PF_ZOMBIE) {
            free_process_entry(pe_p);
            pe_p = NULL;
        } else {
            if (pe_p->info.pid == 1) {
                strcpy(pe_p->name, "kernel");
            } else {
                procfs_get_process_name(fd, pe_p->name, sizeof(pe_p->name));
         	}
            
            pe_p->total_memory = 0;
            
            for (lasttid = tid = 1; ; lasttid = ++tid) {
                thread_entry * te_p = new_thread_entry(pid, tid);
                if (te_p == NULL) {
                    perror(e);
                    exit(-1);
                }

                te_p->status.tid = tid;
                if (devctl(fd, DCMD_PROC_TIDSTATUS, &te_p->status,
                       sizeof(te_p->status), 0) != EOK) {
                    free_thread_entry(te_p);
                    break;
                }
                tid = te_p->status.tid;
                if (tid < lasttid) {
                	free_thread_entry(te_p);
                	break;
                }
                te_p->up = pe_p;
                te_p->next = pe_p->thread_list_p;
                pe_p->thread_list_p = te_p;
                pe_p->n_threads++;
            }
        }
    }else{}
    close(fd);
    return(pe_p);
}

process_tree * build_process_tree (void)
{
    DIR          *dir;
    char          fname[_POSIX_PATH_MAX];
    process_tree *tree_p;

    /* allocation failure taken care of in new_process_tree */
    tree_p = new_process_tree();

    dir = opendir("/proc");
    
    if (dir == NULL) {
        printf("/proc can't be opened: %s\n", strerror(errno));
        exit(-2);
    } else {
        struct dirent * dirent;

        while ((dirent = readdir(dir)) != NULL) {
            if (isdigit(dirent->d_name[0])) {
                process_entry * pe_p =
                    do_process(atoi(dirent->d_name), 0);

                if (pe_p != NULL) {
                    pe_p->next = tree_p->process_list_p;
                    pe_p->up = tree_p;
                    tree_p->process_list_p = pe_p;
                    tree_p->n_processes++;
                    tree_p->n_threads += pe_p->n_threads;
                }
            }
        }
        closedir(dir);
    }
    return tree_p;
}



/* find_thread_entry() searches a process tree for a particular thread.
 * as denoted by its pid/tid pair. If found, that thread_entry is returned.
 */
thread_entry * find_thread_entry (process_tree * tree_p, pid_t pid, int tid)
{
    process_entry * pe_p;

    for (pe_p = tree_p->process_list_p;
         pe_p != NULL;
         pe_p = pe_p->next) {

        thread_entry * te_p;

        if (pe_p->info.pid != pid) {
            continue;
        }

        for (te_p = pe_p->thread_list_p;
             te_p != NULL;
             te_p = te_p->next)
        {
            if (te_p->status.tid == tid) {
                return te_p;
            }
        }
    }
    return NULL;
}


/*
 * pick_active_threads() is the real heart of top. Given two process
 * trees, it attempts to order the threads from the newer tree into
 * decending order of first CPU usage, and then total CPU usage. It does
 * this by comparing the values of the ticks field in the tid
 * information.
 *
 * Every 10 ms, the ticks field is incremented for the running thread.
 * This means that the tid info returned by procfs can be compared to the
 * prior tid info, and an indication of how many ticks happened during
 * the delay between tree building can be determined for each thread.
 *
 * One other thing of note is that pid 1, tid 1 is the idle thread. This
 * is the thread that is run when there isn't anything else to do.
 *
 * So, the algorithm is
 *
 * for each thread in the new tree
 *
 *  find the thread in the old tree.
 *  time used during this interval is (new ticks - old ticks)
 *  total ticks is incremented by this amount
 *
 *  skipping the idle thread, sort the current thread into
 *  the supplied array.
 *
 * Return the number of elements added to the array.
 */

int pick_active_threads (
    int nCPUs,
    int nthreads,
    thread_entry ** stat_array,
    process_tree * prior_p,
    process_tree * now_p
    )
{
    process_entry * pe_p;
    int last_element = -1;

    memset(stat_array, 0, sizeof(thread_entry *) * nthreads);

    for (pe_p = now_p->process_list_p;
         pe_p != NULL;
         pe_p = pe_p->next) {

        thread_entry * te_p;

        for (te_p = pe_p->thread_list_p;
             te_p != NULL;
             te_p = te_p->next)
        {
            thread_entry * prior_te_p =
                find_thread_entry(prior_p, te_p->status.pid,
                                  te_p->status.tid);

            if (prior_te_p == NULL ||
                te_p->status.sutime < prior_te_p->status.sutime) {
                /* Here, prior_te_p either isn't set, or points to a
                 * thread with the same TID, but which isn't the same
                 * as the new one (since the elapsed_time is more than
                 * the new thread). Consequently, the time_used field is
                 * just the number of ticks in this one.
                 */

                te_p->time_used = te_p->status.sutime;
            } else {
                /* Here, we use the difference between this time
                 * and the last time.
                 */
                te_p->time_used =
                    te_p->status.sutime -
                    prior_te_p->status.sutime;
            }

            /* Count total time running */
            now_p->total_time += te_p->time_used;

            if (te_p->status.pid == 1 && te_p->status.tid <= nCPUs ) {
                /* We exclude the idle thread for fun */
                /* We also trust we never see a tid of 0. */
                now_p->idle_time[ te_p->status.tid - 1 ] = te_p->time_used;
            } else {
                int i;
                thread_entry * i_p = te_p;

                if (i_p->status.pid == 1) {
                    now_p->kernel_time += i_p->time_used;
                } else {
                    now_p->user_time += i_p->time_used;
                }

                for (i = 0; i < nthreads; i++) {
                    if (stat_array[i] == 0) {
                        /* We always replace null entries */
                        stat_array[i] = i_p;
                        last_element = i;
                        break;
                    }

                    if (stat_array[i]->time_used < i_p->time_used
                        ||
                        (stat_array[i]->time_used == i_p->time_used
                         &&
                         (stat_array[i]->status.sutime <
                          i_p->status.sutime))) {

                        /* The new one will replace the one at 'i' */
                        thread_entry * swap_p = i_p;
                        i_p = stat_array[i];
                        stat_array[i] = swap_p;
                    }
                }
            }
        }
    }
    return last_element + 1;
}


/*
 * pr_state()
 *
 *  return a print string for the state of a press.
 */

char * pr_state (_uint8 state)
{
    /* These need to be 4 characters */
    switch(state) {
    case STATE_DEAD:
        return "Dead";
        break;

    case STATE_RUNNING:
        return "Run ";
        break;

    case STATE_READY:
        return "Rdy ";
        break;

    case STATE_STOPPED:
        return "Stop";
        break;

    case STATE_SEND:
        return "Send";
        break;

    case STATE_RECEIVE:
        return "Rcv ";
        break;

    case STATE_REPLY:
        return "Rply";
        break;

    case STATE_WAITPAGE:
        return "WtPg";
        break;

    case STATE_SIGSUSPEND:
        return "SigS";
        break;

    case STATE_SIGWAITINFO:
        return "SigW";
        break;

    case STATE_NANOSLEEP:
        return "NSlp";
        break;

    case STATE_MUTEX:
        return "Mtx ";
        break;

    case STATE_CONDVAR:
        return "CdV ";
        break;

    case STATE_JOIN:
        return "Join";
        break;

    case STATE_INTR:
        return "Intr";
        break;

    case STATE_SEM:
        return "Sem ";
        break;
    }
    return "Unkn";
}


/* pr_elapsed_time prints the elapsed time into the supplied
 * buffer, and returns the buffer as a pointer.
 */

char * pr_elapsed_time (thread_entry * te_p, char * buffer, int len)
{
    uint32_t hours, minutes, seconds;

    seconds = te_p->status.sutime / 1000000000;
    minutes = seconds / 60;
    seconds = seconds % 60;
    hours   = minutes / 60;
    minutes = minutes % 60;
    snprintf(buffer, len, "%6d:%02d:%02d",
           hours, minutes, seconds);

    return buffer;
}


/* pr_real_name copies the real name into the supplied
 * buffer, after skipping the path.
 */

char * pr_real_name (char * name, char * buf, int len)
{
    char * p = strrchr(name, '/');

    if (p == NULL || *p == '\0') {
        p = name;
    } else {
        /* We found a '/', skip past it */
        p++;
    }

    strncpy(buf, p, len - 1);
    buf[len - 1] = '\0';

    return buf;
}


/* pr_scale formats a number into the supplied buffer. It
 * prints the number as meg, kilo, giga, or bytes, appending
 * the appropriate suffix.
 */

char * pr_scale (uint32_t v, char * buf, int len)
{
    if (v >= 1024 * 1024 * 1024) {
        snprintf(buf, len, "%dG", v / (1024 * 1024 * 1024));
    } else if (v >= 1024 * 1024) {
        snprintf(buf, len, "%dM", v / (1024 * 1024));
    } else if (v >= 1024) {
        snprintf(buf, len, "%dK", v / 1024);
    } else {
        snprintf(buf, len, "%d", v);
    }

    return buf;
}



/* Handle a SIGINT by cleaning up, clearing the screen, and dying */

/* Main program.
 *
 * The algorithm goes something like this:
 *
 * Create a model of the processes in the system.  Then, wait a
 * bit. After a while, create another model, and find those threads
 * which have used the most cpu time between the two models were
 * built.  sort those thread structures into an array, and then print
 * them out.
 *
 * Once you've printed them out, you need to wait a bit and do it
 * again, after tossing the old model and making the new one the old
 * one. (you get it).
 *
 * Oh, and while you are waiting, find out if the user wants to do
 * anything like quit, or kill a process, or that kind of thing.
 *
 */

void top()
{
    process_tree * prior_p;
    process_tree * now_p;
    thread_entry **thread_array = NULL;
    int number_of_threads = 10;
    int number_of_threads_allocated = 0;
    int number_of_CPUs = 6;
    int i;

    if ( number_of_CPUs > MAX_CPUS )
    {
        fprintf( stderr, "too many CPUs." );
        exit( EXIT_FAILURE );
    }

    
    for ( i = 0; i < number_of_CPUs; ++i )
    {
        min_cpu_idle[i] = 100;
    }

    osal_spin_init(&cur_load.lock);
    /**
     * Need to know how many CPUs there are in order
     * to know which threads are the idle threads.
     * 
     * It seems that the idle threads are pid == 1, tid = 1..n
     * where n is the number of CPUs.
     */

    /* The first time, we need a differential sample, so
     * we just wait one second
     */

    prior_p = build_process_tree();

    LED_LOGD("Execute here!\n");
    while (1) {
        int active;

        /* Create a new process tree for the new model, and build it */
        now_p = build_process_tree();

        if (number_of_threads != number_of_threads_allocated) {
            /* realloc the array when it changes size */
            thread_array =
                realloc(thread_array,
                        sizeof(thread_entry *) * number_of_threads);
            if (thread_array == 0) {
                perror("Unable to allocate thread array");
                exit(1);
            }
            number_of_threads_allocated = number_of_threads;
        }

        /*
         * Now, pick out the most active threads. These are threads that
         * accrued ticks between the times when the two models were
         * built. Sort them in decending order (not including the idle
         * thread (pid == 1, tid == 1). Return how many we got.
         *
         */
        active =
            pick_active_threads(
                number_of_CPUs,
                number_of_threads, thread_array,
                prior_p, now_p);
        osal_spin_lock(&cur_load.lock);
        cur_load.load = (((1000 * now_p->user_time) / now_p->total_time) + 
                        ((1000 * now_p->kernel_time) / now_p->total_time))/20;
        osal_spin_unlock(&cur_load.lock);

        /*
         * Free the 'old' model, and make the current one the prior one
         * for next time.
         */

        free_process_tree(prior_p);
        
        prior_p = now_p;

        osal_msleep(2000);
    }

    /* Fix tty */
    exit(0);
}