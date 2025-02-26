# DLT High Performance Log

Back to [README.md](../README.md)

## Overview

High performance logging (HP log) provides a mechanism to store log messages
into ring buffer (memory mapped RAM address) directly from user library calls,
the log messages are not sent to DLT daemon but are retrieved from converting
the log messages stored in ring buffer into DLT files. To use this feature,
application needs to call 2 newly introduced user library API's mentioned below.

1. Register application context for HP log

```
DLT_REGISTER_CONTEXT_HP(CONTEXT,CONTEXTID,DESCRIPTION,TYPE)
```

2. Log message

```
DLT_TRACE_NETWORK_HP(CONTEXT,TYPE,HEADERLEN,HEADER,PAYLOADLEN,PAYLOAD)
```

### Configuration

1. Create required directory in the target as configured by
  DLT\_EXT\_CTID\_DLT\_DIRECTORY macro in dlt\_user\_hp.h
2. Export ring buffer length as environment variable

```
export "DLT_NW_TRACE_HP_CFG"=<number_of_buffers>
```

### Example Application

The sample test application code using HP log specific API's is as mentioned
below.

```
int main(int argc, char* argv[])
{
    argc = argc;
    argv = argv;

    /* Register APP */
    DLT_REGISTER_APP("DLHP", "DLT log storage Test");
    /* Register CONTEXT */
    DLT_REGISTER_CONTEXT_HP(context, "TEST", "HP log test",
                            DLT_TRACE_BUF_SMALL);

    test_01();

    return 0;
}

int test_01()
{
    char buffer[1024 * 1];
    int num;
    for (num = 0; num < 1024 * 1; num++)
    {
        buffer[num] = num;
    }

    /* Show all log messages and traces */
    dlt_set_application_ll_ts_limit(DLT_LOG_VERBOSE, DLT_TRACE_STATUS_ON);
    /* Dummy message: 16 byte header, 1k payload */
    DLT_TRACE_NETWORK_HP(context, DLT_NW_TRACE_HP0, 16, buffer, 1024 * 1,
                         buffer);
    dlt_set_application_ll_ts_limit(DLT_LOG_DEFAULT, DLT_TRACE_STATUS_DEFAULT);

    sleep(2);

    return 0;
}
```

### Log Control

Logs stored in ring buffer can be converted to .dlt format and stored by using
control application *dlt-get-hplog*. This application supports obtaining the log
in following methods:

1. Instant snapshot of ring buffer
    - logs for required Application ID (option2: *-t*)
    - logs using file configuration (option 2: *-f*)

ex.
```
dlt-get-hplog -i -t LOG,TEST
dlt-get-hplog -i -f conf.txt
```

where conf.txt is a file containing application id and context id in the format

```
LOG TEST
```

2. Immediate trace by terminating the application
    - Terminating the application through Application ID (option 2: *-t*)
    - Terminating the application through file list path (option 2: *-f*)

ex.
```
dlt-get-hplog -a -t LOG,TEST
dlt-get-hplog -a -f conf.txt
```

3. Immediate trace by terminating the application using process ID

ex.
```
dlt-get-hplog -p <PID>
```

4. Convert ring buffer file contents to DLT log message (already available file)

```
-----------------------------------------------------------------------------------------------
Usage: dlt-get-hplog [option1] [option2] [option3]
 Get hp trace log and Convert to DLT log.
-----------------------------------------------------------------------------------------------
 Option1:
   -i                 Get snap-shot HP trace about Option2 specific.
   -a                 Get immediate HP trace about Option2 specific.
   -p <Pid>           Get immediate HP trace about <Pid>
   -c                 Convert HP trace about Option2 specific.
 Option2:
   -t <Apid>,<Ctid>   target DLT-ID specific. don't use if opt1 is '-p'.
   -f <ListFilepath>  target DLT-ID specific list file path. don't use if opt1 is '-p' or '-c'.
 Option3:
   -o <OutFilepath>   Output file path.
   -S                 Send message with serial header (Default: Without serial header)
   -R                 Enable resync serial header
-----------------------------------------------------------------------------------------------
```
