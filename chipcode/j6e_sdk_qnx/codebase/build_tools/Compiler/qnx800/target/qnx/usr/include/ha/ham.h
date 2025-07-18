/*
 * Copyright (c) 2007, 2020-2022, BlackBerry Limited. All rights reserved.
 *
 * BlackBerry Limited and its licensors retain all intellectual property and
 * proprietary rights in and to this software and related documentation. Any
 * use, reproduction, disclosure or distribution of this software and related
 * documentation without an express license agreement from BlackBerry Limited
 * is strictly prohibited.
 */

#ifndef _HA_HAM_H_INCLUDED
#define _HA_HAM_H_INCLUDED

#include <sys/platform.h>
#include <sys/neutrino.h>
#include <inttypes.h>
#include <signal.h>
#include <sys/types.h>

__BEGIN_DECLS

/* General flags   */
#define HREARMAFTERRESTART 0x00000001  /* retains it across a restart       */

/* Condition Flags */
#define HCONDINDEPENDENT   0x00000002  /* Independent actions in condition  */
#define HCONDNOWAIT        0x00000004  /* No waitfors in this condition     */
#define HCONDOTHER         0x00000008  /* Other condition                   */
#define HCONDKEEPONEMPTY   0x00000010  /* retain if it becomes empty        */

/* special condition flags */
#define HCONDSTATEFROMSET  0x00001000  /* from state is a map               */
#define HCONDSTATETOSET    0x00002000  /* to state is a map                 */
#define HCONDSTATEFROMINV  0x00004000  /* invert from state map             */
#define HCONDSTATETOINV    0x00008000  /* invert to state map               */

/* Action flags    */
#define HACTIONDONOW       0x00000002   /* executes the action now          */
#define HACTIONBREAKONFAIL 0x00000004   /* break out of action list         */
#define HACTIONKEEPONFAIL  0x00000008   /* retain an action if it fails     */

/* Entity Flags    */
#define HENTITYKEEPONDEATH 0x00000002   /* un-attached entities stay        */

/* Flags from 0x00000001 to 0x00088888 are above */

/* Common Flags */
#define HRECURSE           0x00100000   /* apply rule recursively           */

#define HAMHBEATMIN        1000000000UL /* minimum hb interval (1000 msec)  */

struct __ham_lib_handle;
typedef struct __ham_lib_handle ham_entity_t;    /* handle to entity    */
typedef struct __ham_lib_handle ham_condition_t; /* handle to condition */
typedef struct __ham_lib_handle ham_action_t;    /* handle to action    */

/* Basic connect functions                           */
/* returns success(0) or failure(-1, with errno set) */
int ham_connect(unsigned __flags);
int ham_disconnect(unsigned __flags);

/* Get/Free handles    */
ham_entity_t *ham_entity_handle(int __reserved, __const char *__ename, unsigned __flags);
ham_condition_t *ham_condition_handle(int __reserved, __const char *__ename, __const char *__cname, unsigned __flags);
ham_action_t *ham_action_handle(int __reserved, __const char *__ename, __const char *__cname, __const char *__aname, unsigned __flags);
int ham_entity_handle_free(ham_entity_t *__ehdl);
int ham_condition_handle_free(ham_condition_t *__chdl);
int ham_action_handle_free(ham_action_t *__ahdl);

/* Ham Functions       */
ham_entity_t *ham_attach_self(__const char *__ename, uint64_t __hp, int __hpdl, int __hpdh, unsigned __flags);
ham_entity_t *ham_attach(__const char *__ename, int __reserved, pid_t __pid, __const char *__line, unsigned __flags);
int ham_detach_self(ham_entity_t *__ehdl, unsigned __flags);
int ham_detach(ham_entity_t *__ehdl, unsigned __flags);
int ham_detach_name(int __reserved, __const char *__ename, unsigned __flags);
ham_entity_t *ham_entity(const char *__ename, int __reserved, unsigned __flags);

/* types of conditions */
/* cond types CONDSTATE and CONDRAISE are special 
   condition types, that are not used with the 
   ham_condition call, instead they will use 
   specialised ham_condition_* calls since they 
   associate extra data items with the condition */
#define CONDANY             0  /* any condition                         */
#define CONDDEATH           1  /* entity died                           */
#define CONDDETACH          2  /* entity detach                         */
#define CONDRESTART         3  /* entity restarted                      */
#define CONDHBEATMISSEDLOW  4  /* entity missed heartbeat severity low  */
#define CONDHBEATMISSEDHIGH 5  /* entity missed heartbeat severity high */
#define CONDABNORMALDEATH   6  /* something died abnormally (dumper)    */
#define CONDATTACH          7  /* entity joins                          */
#define CONDSTATE           8  /* entity reports state change           */
#define CONDRAISE           9  /* condition raised by entity            */
#define CONDMIN CONDANY        /* lowest condition value                */
#define CONDMAX CONDRAISE      /* highest condition value               */

/* special condition types */
#define CONDSTATEANY         0x00000000 /* ANY state                       */
#define CONDRAISETYPEANY     0x00000000 /* ANY type     : raised condition */
#define CONDRAISECLASSANY    0x00000000 /* ANY class    : raised condition */
#define CONDRAISESEVERITYANY 0x00000000 /* ANY severity : raised condition */

/* attach to a condition         */
ham_condition_t *ham_condition(ham_entity_t *__ehdl, int __type, __const char *__cname, unsigned __flags);
/* attach to a special condition */
ham_condition_t *ham_condition_state(ham_entity_t *__ehdl, __const char *__cname, unsigned __fromstate, unsigned __tostate, unsigned __flags);
ham_condition_t *ham_condition_raise(ham_entity_t *__ehdl, __const char *__cname, unsigned __rtype, unsigned __rclass, unsigned __rseverity, unsigned __flags);
/* remove a condition            */
int ham_condition_remove(ham_condition_t *__chdl, unsigned __flags);

/* action operations             */
ham_action_t *ham_action_restart(ham_condition_t *__chdl, __const char *__aname, __const char *__path, unsigned __flags);
ham_action_t *ham_action_execute(ham_condition_t *__chdl, __const char *__aname, __const char *__path, unsigned __flags);
ham_action_t *ham_action_waitfor(ham_condition_t *__chdl, __const char *__aname, __const char *__path, int __delay, unsigned __flags);
ham_action_t *ham_action_notify_pulse(ham_condition_t *__chdl, __const char *__aname, int __reserved, pid_t __topid, int __chid, int __pulsecode, int __value, unsigned __flags);
ham_action_t *ham_action_notify_signal(ham_condition_t *__chdl, __const char *__aname, int __reserved, pid_t __topid, int __signum, int __code, int __value, unsigned __flags);
ham_action_t *ham_action_heartbeat_healthy(ham_condition_t *__chdl, __const char *__aname, unsigned __flags);
ham_action_t *ham_action_log(ham_condition_t *__chdl, __const char *__aname, __const char *__msg, unsigned __attachprefix, int __verbosity, unsigned __flags);

/* remove an action              */
int ham_action_remove(ham_action_t *__ahdl, unsigned __flags);

/* terminate                     */
int ham_stop(void);

/* record a heart-beat */
int ham_heartbeat(void);

/* trigger a special condition   */
int ham_entity_condition_state(ham_entity_t *__ehdl, unsigned __tostate, unsigned __flags);
int ham_entity_condition_raise(ham_entity_t *__ehdl, unsigned __rtype, unsigned __rclass, unsigned __rseverity, unsigned __flags);

/* verbosity operations          */
#define VERBOSE_SET_INCR 1  /* increment verbosity              */
#define VERBOSE_SET_DECR 2  /* decrement verbosity              */
#define VERBOSE_SET      3  /* set verbosity (specific value)   */
#define VERBOSE_GET      4  /* get verbosity                    */

/* Heart-beat control operations/state */
#define HAM_HEARTBEAT_SUSPEND 1 /* suspend checking for expired heart-beats */
#define HAM_HEARTBEAT_ACTIVE  2 /* resume checking for expired heart-beats */
#define HAM_HEARTBEAT_QUERY   3 /* return the current state (suspend/resume) of heart-beats */

/* Control Commands */
#define HENABLE         1  /* enable item                           */
#define HDISABLE        2  /* disable item                          */
#define HADDFLAGS       3  /* add flag                              */
#define HREMOVEFLAGS    4  /* remove flag                           */
#define HSETFLAGS       5  /* set flag to specific                  */
#define HGETFLAGS       6  /* get flag                              */

/* Global behavior control - not associated with a particular entity */
int ham_verbose(const char *__reserved, int __command, int __value);
int ham_heartbeat_control(const char *__reserved, int __command);

/* control operations              */
int ham_entity_control(ham_entity_t *__ehdl, int __command, unsigned __flags);
int ham_condition_control(ham_condition_t *__chdl, int __command, unsigned __flags);
int ham_action_control(ham_action_t *__ahdl, int __command, unsigned __flags);

/* action fail operations          */
int ham_action_fail_execute(ham_action_t *__ahdl, __const char *__aname, __const char *__path, unsigned __flags);
int ham_action_fail_waitfor(ham_action_t *__ahdl, __const char *__aname, __const char *__path, int __delay, unsigned __flags);
int ham_action_fail_notify_pulse(ham_action_t *__ahdl, __const char *__aname, int __reserved, pid_t __topid, int __chid, int __pulsecode, int __value, unsigned __flags);
int ham_action_fail_notify_signal(ham_action_t *__ahdl, __const char *__aname, int __reserved, pid_t __topid, int __signum, int __code, int __value, unsigned __flags);
int ham_action_fail_log(ham_action_t *__ahdl, __const char *__aname, __const char *__message, unsigned __attachprefix, int __verbosity, unsigned __flags);

/* remove an action fail operation */
int ham_action_fail_remove(ham_action_t *__ahdl, __const char *__aname, unsigned __flags);

__END_DECLS

#endif
