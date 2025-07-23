Release Notes
#############

[x.y.z]
*******************************************************************************

**Added:**


**Changed:**


**Fixed:**



[1.0.0]
*******************************************************************************

Initial release of pipc and pipc-sa.

**Added:**


**Changed:**


**Fixed:**


Defect 36992: Large size data (over 100MB) can not be transferred
  In case the method was configured with 120MB, the daemon will try to create a shm file with the size of 120 * 2 * 20 = 4800MB, which was 
  larger than an uint32_t. Changed segmentSize type from uint32_t to size_t

Defect 40472: Processing a method response with concurrent client disconnect leads to a segfault
  The sample storage related to the RPC client is now closed after there are no more references to it.
  Also the sample storage was not closed properly previously but only lazily re-opened when a new client connects, this is also fixed now.
