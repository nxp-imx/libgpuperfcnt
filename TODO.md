TODO
====


Fri 28 Apr 2017, 14:50:23 +0300
--------------------------------

* Library: 
	- seems to be some confusion between perf_profiler_enable() and perf_trace_start()
both of them achieve the same thing -- but perf_profiler_enable() also creates a context
for the current application (which is not what we actually need -- but there was issue in 
kernel regarding this and need to see if this is still the case)
	- the library is somehow polished but might still need some minor touches and much
needed documentation improvments.

* gputop:
	- gputop has increased in complexity we need to re-write some parts to make much
more readable.
	
* Kernel side:
	- Bug regarding reading continously the counters still present: Only found that 
PE pixep pipe 1 when selected / read from is causing application to stall. This needs
fixing as it makes gputop unusuable for reading counters.
	- Retrieving application contexts -- this should be useful to get rid of the debugfs
interface -- and for tracing application(s) -- to retrieve the correct context the application
is using -- we can't be sure at the moment which contexts as application use more than 1.
	- The same application (user-space process) can't open multiple connections with the
driver. This makes tracing also complicated as we need to use procfs to determine which
file descriptor has the application opened and use the same file descriptor. The driver
should allow the same application to issue commands over other fds (Do not know if this
is indeed possible).

Sat Mar 25 09:41:53 EET 2017
----------------------------

* port gputop to new libgpuperfcnt API (DONE)

* support for gpu-viv5? (most likely this does not work!) -- tested on 5.x
version the ioctl most likely is different. RESOLUTION: no, we won't support it at all.

* gputop/vivante_profiler_check_profiler_is_enabled() only works for Linux,
a version for QNX is required: RESOLUTION 

Really old
----------

* viv_write_read_register(), viv_read_register(), requires
gcdREGISTER_ACCESS_FROM_USER=1, is there a way to enable this dynamically? --
no longer needed, seems that even QNX has this option enabled in the driver.

* replace Makefile with autoconf/automake? -- no longer needed, replaced
with cmake

* make it build for aarch64? (Currently it builds using x86_64 compiler but no
testing has been done on i.MX8 using aarch64 yocto toolchain.) -- no longer
needed as 

* i.MX8 has two gpus making parsing database client in a wrong
way -- semms to be fixed but further test would be needed.

* add some checks to verify that indeed gpuProfiler is set to 1 (most likely
in `vivante_open()`) -- added some methods to verify this.


