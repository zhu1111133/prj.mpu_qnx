A78 STL
Support the following error:
1. Core-RAS(CE,UE,DE,OF)
2. Core-lockstep
3. Dsu-IFP
4. Dsu-Lockstep
5. Dsu-faultirq

Question:
1. In rare cases, injecting dsu ce-overflow error will cause SError
2. Inject core-ce will be failed after injecting ce error.After we inject overflow error, ce bit will never be reported but ce bit is always high!

A78 SBIST
Support the following function:
1. Run arm sbist in bl31 peridoclly
2. Set the interval time
3. Set the start and end case
4. Inject sbist error superficially