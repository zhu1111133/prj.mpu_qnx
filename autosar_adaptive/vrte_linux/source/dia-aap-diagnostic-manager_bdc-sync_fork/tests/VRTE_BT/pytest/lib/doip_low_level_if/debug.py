########################################################################################################################
# \file    
#
# \brief  taken over from Shrikants 'Garagtest'
#
# \copyright  (c) 2020 Robert Bosch GmbH
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#
########################################################################################################################
import datetime
##import colorama
import threading
flashcedereEnv=False
##try:
##    from flashcedere import *
##    from testcases_m import *
##except:
##    flashcedereEnv=False

VERBOSITIES = ['ERROR', 'WARNING', 'INFO', 'VERBOSE', 'DEBUG']
##PRINT_STYLES = {'ERROR': colorama.Fore.RED + colorama.Style.BRIGHT,
##                'WARNING': colorama.Fore.YELLOW + colorama.Style.BRIGHT,
##                'INFO': colorama.Fore.WHITE + colorama.Style.BRIGHT,
##                'VERBOSE': colorama.Fore.WHITE + colorama.Style.NORMAL,
##                'DEBUG': colorama.Fore.GREEN + colorama.Style.BRIGHT
##                }

verbose_level = 0
should_beep = False
##colorama.init()
thread_lock = None

def get_time():
    return datetime.datetime.now().isoformat().split('T')[1]

def splitMsg(msg,splitLength=8):
    s=''
    result=[]
    msg=msg.replace(' ','')
    count=0
    for i in range(0,len(msg),2):
        s+=msg[i:i+2]+' '
        count+=1
        if count==splitLength:
            result.append(s[:-1])
            s=''
            count=0
    if s!='':
        result.append(s[:-1])
    return result

def stringMsg(msg):
    s = ''
    try:
        msg=msg.replace(' ','')
        count=0
        for i in range(0,len(msg),2):
            s+= msg[i:i+2].upper()+' '
    except:
        s=msg
    return s
    
def htmlMsg(msg,flashcedereEnv=True):
    s=''
    msg=msg.replace(' ','')
    splitLength=32
    if(flashcedereEnv):
        splitLength=8
    for i in splitMsg(msg,splitLength):
        #print i
        s=s+i+'<BR>'
    return s[:-4]

def getHtmlText(id='',msg='',timeStamp='',note='',flashcedereEnv=True):
    if(timeStamp==''):
        timeStamp='%s'%get_time()
    return '\n\t<table border="1" width="100'+'%'+'"><tr class="elm"><td class="id">%s</td><td class="data">%s</td><td class="time">%s</td><td class="note">%s</td></tr></table>'%(id,htmlMsg(msg,flashcedereEnv),timeStamp,note)

def colorize(msg, dlevel):
##    return '{0}{1}{2}'.format(PRINT_STYLES[dlevel], msg, colorama.Style.RESET_ALL)
    return msg


##def dprint(msg, dlevel='INFO'):
##    # print 'ppp: ' + dlevel + ' ' + str(verbose_level) + ' ' + str(VERBOSITIES.index(dlevel))
##    if VERBOSITIES.index(dlevel) <= verbose_level:  # Todo: if the warning level is out ot the list this will raise an exception
##        if dlevel == 'ERROR' and should_beep:
##            beep_txt = '\x07'
##        else:
##            beep_txt = ''
##        if thread_lock:
##            tid = threading.current_thread().ident
##            formatted_msg = colorize('%s ({%s}):\t%s%s'%(get_time(),tid, msg, beep_txt ), dlevel)
##            #with thread_lock:
##            thread_lock.acquire()
##            print formatted_msg
##            thread_lock.release()
##        else:
##			#pass
##            #print colorize('%s:\t%s%s'%(get_time(), msg, beep_txt), dlevel)
##			assrt(True,'%s:\t%s%s'%(get_time(), msg, beep_txt), dlevel)

def dprint(id='',msg='',timeStamp='',note='', dlevel='INFO',result=True):
    # print 'ppp: ' + dlevel + ' ' + str(verbose_level) + ' ' + str(VERBOSITIES.index(dlevel))
    if VERBOSITIES.index(dlevel) <= verbose_level:  # Todo: if the warning level is out ot the list this will raise an exception
        if dlevel == 'ERROR' and should_beep:
            beep_txt = '\x07'
        else:
            beep_txt = ''
        if thread_lock:
            tid = threading.current_thread().ident
            formatted_msg = colorize('%s ({%s}):\t%s%s'%(get_time(),tid, msg, beep_txt ), dlevel)
            #with thread_lock:
            thread_lock.acquire()
            #print formatted_msg
            thread_lock.release()
        else:
            #pass
            #print colorize('%s:\t%s%s'%(get_time(), msg, beep_txt), dlevel)
            if(timeStamp==''):
                timeStamp='%s'%get_time()
            if flashcedereEnv:
                assrt(result,getHtmlText(id,msg,timeStamp,note))
            else:
                print(getHtmlText(id,msg,timeStamp,note))



def set_verbosity(new_val):
    global verbose_level
    verbose_level = VERBOSITIES.index(new_val)


def set_beep_on_error(new_val):
    global should_beep
    should_beep = new_val


def set_multi_threaded(new_val):
    global thread_lock
    if new_val:
        thread_lock = threading.RLock()
    else:
        thread_lock = None
