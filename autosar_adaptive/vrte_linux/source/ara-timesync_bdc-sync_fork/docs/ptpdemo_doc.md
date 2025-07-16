# TOC

1. Introduction
2. Dependencies
3. Hardcoded setup
4. Actors
5. Sequences

## 1. Introduction

The ptpdemo application is supposed to give a bit of an insight into the collaboration of the
different [actors](#actors) in the tsync realm. It is supposed to be self-contained, meaning
its complete [setup](#hardcoded-setup) is hardcoded. It does have some dependencies on other
binary artifacts, which are listed in [Dependencies](#dependencies).
The ptpdemo applicaton mimics the following roles:

1. tsync daemon\
    Manages the shared memory regions which hold timebase data
2. ptp daemon\
    Implements the Precision Time Protocol and updates timebases using\
    the tsync-ptp-lib
3. tsync consumer\
    Reads timestamps using the SynchronizedTimeBaseConsumer interface

## 2. Dependencies

The ptpdemo application depends on the following shared objects
- libcore-types.so
- librb-ara-exec.so
- librb-tsync.so
- librb-tsync-ptp.so

## 3. Hardcoded setup

The application operates on a single timebase. For ara-timesync, this timebase is identified
by an instance specifier. This instance specifier is named "ptpdemo" and an accordingly named
shared memory region is created for it. The ptp daemon has no notion of instance specifiers.
For this reason, a mapping has to created between instance specifiers and timebase ids,
which the ptp daemon can address. This timebase id comes into play when working with the
tsync-ptp-lib. The timebase identifier for the timebase with the instance specifier "ptpdemo"
has been set to be 42. This mapping is stored in a shared memory region used exclusively for this purpose.
It is named "tsync_id_mappings".

## 4. Actors

- main\
    Initializes ara core and sets up signal handlers.\
    Creates the timebase mappings.\
    Creates the shared memory region for timebase data.\
    Spawns the ptpd thread which updates timebase data.\
    Spawns the consumer thread which reads timebase data.
- ptp thread\
    This thread uses the tsync-ptp-lib to update timebase information like the ptp daemon would.
- consumer thread\
    This thread reads timebase information using the SynchronizedTimeBaseConsumer interface like a tsync client would

The timebase information written and read is printed to stdout.


## 5. Sequences

### 5.1 Initialization

```plantuml
@startuml ptpdemo initialization
box main #LightGrey
actor main
end box
box "ara::core" #Orange
control "ara::core"
end box
box "ara::tsync" #LightGreen
control TsyncIdMappingsHandler
control SharedMemTimeBaseWriter
end box
box "tsync-ptp-lib" #DarkGreen
control "tsync-ptp-lib"
end box

main -> "ara::core" : Initialize
main -> TsyncIdMappingsHandler : AddMapping
main -> TsyncIdMappingsHandler : CommitMappingsToSharedMemory
main -> SharedMemTimeBaseWriter : Open
main -> "tsync-ptp-lib" : Open
main -> "tsync-ptp-lib" : OpenTimebase
main -> main : Spawn threads
main -> main : Wait for exit
@enduml
```

### 5.2 Updating timebase data

```plantuml
@startuml Updating timebase data
box "ptp-thread" #LightGrey
actor "ptp-thread"
end box
box "tsync-ptp-lib" #DarkGreen
control "tsync-ptp-lib"
end box

loop
"ptp-thread" -> "tsync-ptp-lib" : TSync_GetCurrentVirtualLocalTime
"ptp-thread" -> "ptp-thread" : increment timestamp seconds counter
"ptp-thread" -> "tsync-ptp-lib" : TSync_BusSetGlobalTime
"ptp-thread" -> "ptp-thread" : print timestamp information
"ptp-thread" -> "ptp-thread" : sleep
end loop

@enduml
```

### 5.3 Reading timebase data

```plantuml
@startuml Reading timebase data
box "consumer-thread" #LightGrey
actor "consumer-thread"
end box
box "SynchronizedTimeBaseConsumer" #LightGreen
control "SynchronizedTimeBaseConsumer"
end box
loop
"consumer-thread" -> SynchronizedTimeBaseConsumer : GetCurrentTime
"consumer-thread" -> "consumer-thread" : print timestamp information
"consumer-thread" -> "consumer-thread" : sleep
end loop
@enduml
```
