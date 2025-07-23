*************
Concurrency 
*************

Here you can find some usefull guidelines on concurrent programming

Thread-Safety
==============


Generic checklist for a thread-safe method:
-------------------------------------------

- It doesn't modify static local variables, unless the concurrent modification of these is protected by a mutex or another mechanism.
- It doesn't modify non-local memory and doesn't call any function that modifies non-local memory, unless the concurrent modification is protected by a mutex or another mechanism.
- It is free of data races.
- It doesn't cause a deadlock when accessed by several threads at the same time.

For additional information refer to https://en.cppreference.com/w/cpp/thread.

If thread safety needs to be verified, think about creating a penetration test to gain some confidence about the thread safety.
