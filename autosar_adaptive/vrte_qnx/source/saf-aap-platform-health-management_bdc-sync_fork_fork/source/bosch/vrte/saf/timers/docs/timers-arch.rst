#################################
Timers
#################################

.. sw_comp:: Timers
   :id: SC_BOSCH_VRTE_SAF_TIMERS
   :status: accepted

   'interface operating system' is collecting OS-related interface implementations, e.g. system time.

   **Main design pattern:**
      - Adapter

   .. uml:: timers.puml

   **Provided Interface**:

   - :cpp:class:`bosch::vrte::saf::timers::TimeConversion`
   - :cpp:class:`bosch::vrte::saf::timers::OsClock`
   - :cpp:class:`bosch::vrte::saf::timers::CycleTimer`
   - :cpp:class:`bosch::vrte::saf::timers::CycleTimeValidator`
   - :cpp:class:`bosch::vrte::saf::timers::OsClockInterface`

   **Detailed Design**:

   - :cpp:class:`bosch::vrte::saf::timers::TimeConversion`
   - :cpp:class:`bosch::vrte::saf::timers::OsClock`
   - :cpp:class:`bosch::vrte::saf::timers::CycleTimer`
   - :cpp:class:`bosch::vrte::saf::timers::CycleTimeValidator`
   - :cpp:class:`bosch::vrte::saf::timers::OsClockInterface`

***************************
Design Decisions
***************************

.. des_dec:: AbstractTimers
   :id: DD_ABSTRACT_TIMERS
   :status: accepted
   :relates_to: SC_BOSCH_VRTE_SAF_TIMERS

   The `timers` software component collects classes, which are abstracting OS or hardware timers
   and in addition provides time conversion functionalities.

.. des_dec:: POSIX-compliant clock interface (HW-independent layer)
   :id: DD_TIMERS_POSIX_HW_INDEPENDENT_CLOCK
   :status: accepted
   :relates_to: SC_BOSCH_VRTE_SAF_TIMERS

   Mechanism for clock interface shall be decided.

   Potential Alternatives:

      Option 1: (preferred)
         - A standardized, hardware-independent POSIX interface to access the clock is used. 
           (POSIX clock interface as a wrapper)

      Option 2:
         - Hardware-dependent clock, which may provide highest timing precision is used.

   Rationale for selecting option 1:
      - Option 1 is selected due to following reasons.
         - interoperability of PHM daemon for Linux, QNX and other POSIX OSes (like PikeOS)
         - cross hardware platform operability
         - the timer precision of a POSIX clock interface is sufficient for typical safety-relevant real-time 
           applications running on a POSIX OS platform (soft or firm real-time requirements). Hard real-time 
           requirements and the monitoring fallback are typically then allocated to the microcontroller as a safety 
           master, where a higher timing precision is potentially needed. (performance)

***************************
Satisfies Requirements
***************************

.. needtable::
   :filter: type == "sw_req" and "SC_BOSCH_VRTE_SAF_TIMERS" in satisfied_by
   :style: table
   :columns: id;content

***************************
Tested by
***************************

.. needtable::
   :filter: type == "test_spec" and "SC_BOSCH_VRTE_SAF_TIMERS" in tests
   :style: table
   :columns: id;status
