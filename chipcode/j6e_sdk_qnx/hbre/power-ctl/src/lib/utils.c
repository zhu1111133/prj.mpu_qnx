/*
 * utils.c --- utils
 *
 * Copyright (C) 2023, Schspa, all rights reserved.
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL
 * THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 * THE SOFTWARE.
 */
#include <unistd.h>
#include <stdint.h>
#include <errno.h>
#include <sys/epoll.h>



//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
extern ssize_t read_with_timeout(int fd, void *buf, size_t nbyte, int timeout)
{
	struct epoll_event fevent, event;
	int epoll_fd;
	ssize_t count;
	ssize_t ret;

	epoll_fd = epoll_create1(0);
	if (epoll_fd == -1) {
		return -1;
	}
#ifdef __linux__
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	fevent.events = EPOLLIN | EPOLLHUP | EPOLLERR | EPOLLRDHUP;
#else
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	fevent.events = EPOLLIN | EPOLLHUP | EPOLLERR | EPOLLHUP;
#endif
	fevent.data.fd = fd;

	if (epoll_ctl(epoll_fd, EPOLL_CTL_ADD, fd, &fevent))
	{
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason 15_1_violation
		goto err_free_fd;
	}

	count = epoll_wait(epoll_fd, &event, 1, timeout);
	if (count == 0) {
		ret = -ETIMEDOUT;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason 15_1_violation
		goto err_free_fd;
	}

	count = read(fd, buf, nbyte);
	close(epoll_fd);

	return count;

err_free_fd:
	close(epoll_fd);

	return ret;
}
