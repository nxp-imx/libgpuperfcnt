/*
 * Copyright 2018-2019, 2024 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#define _GNU_SOURCE
#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <string.h>
#include <sys/stat.h>
#ifndef __QNXNTO__
#include <linux/perf_event.h>
#include <linux/limits.h>
#include <sys/syscall.h>
#include <asm/unistd.h>
#endif
#include <errno.h>

#include "ddrperfcnt/ddr-perf.h"

/*
 * Do note, Linux specific.
 */
#if defined __QNXNTO__ || defined __QNX__
int
perf_event_pmu_config(int pid, int cpu, uint32_t type, uint32_t config)
{
	(void) pid;
	(void) cpu;
	(void) type;
	(void) config;
	return -1;
}

int
perf_event_pmu_ddr_config(uint32_t type, uint32_t config)
{
	(void) type;
	(void) config;
	return -1;
}

void
perf_event_pmu_enable(int fd)
{
	(void) fd;
}

void
perf_event_pmu_disable(int fd)
{
	(void) fd;
}

void
perf_event_pmu_reset(int fd)
{
	(void) fd;
}

uint64_t
perf_event_pmu_read(int fd)
{
	(void) fd;
	return 0;
}

uint32_t
perf_event_pmu_get_type(const char *type)
{
	(void) type;
	return 0;
}

uint32_t
perf_event_pmu_get_event(const char *type, const char *event_name)
{
	(void) type;
	(void) event_name;
	return 0;
}

#else

static const char events_source[] = "/sys/bus/event_source/devices";
static long

perf_event_open(struct perf_event_attr *hw_event, pid_t pid,
		int cpu, int group_fd, unsigned long flags)
{
	int ret;

	ret = syscall(__NR_perf_event_open, hw_event, pid, cpu,
			group_fd, flags);
	return ret;
}

int
perf_event_pmu_config(int pid, int cpu, uint32_t type, uint32_t config)
{
	struct perf_event_attr pe;

	memset(&pe, 0, sizeof(struct perf_event_attr));

	pe.config = config;
	pe.type = type;
	pe.read_format = PERF_FORMAT_TOTAL_TIME_ENABLED |
			 PERF_FORMAT_TOTAL_TIME_RUNNING;
	pe.disabled = 1;
	pe.size = sizeof(struct perf_event_attr);

	return perf_event_open(&pe, pid, cpu, -1, 0);
}

int
perf_event_pmu_ddr_config(uint32_t type, uint32_t config)
{
	struct perf_event_attr pe;
	int ret;

	memset(&pe, 0, sizeof(struct perf_event_attr));

	pe.config = config;
	pe.type = type;
	pe.read_format = PERF_FORMAT_TOTAL_TIME_ENABLED |
			 PERF_FORMAT_TOTAL_TIME_RUNNING;
	pe.disabled = 1;
	pe.size = sizeof(struct perf_event_attr);

	ret = perf_event_open(&pe, -1, 0, -1, 0);

	if (ret < 0)
		fprintf(stderr, "perf_event_open() failed(%d): %s\n", ret, strerror(errno));

	return ret;
}

void
perf_event_pmu_enable(int fd)
{
	ioctl(fd, PERF_EVENT_IOC_ENABLE, 0);
}

void
perf_event_pmu_disable(int fd)
{
	ioctl(fd, PERF_EVENT_IOC_DISABLE, 0);
}

void
perf_event_pmu_reset(int fd)
{
	ioctl(fd, PERF_EVENT_IOC_RESET, 0);
}

uint64_t
perf_event_pmu_read(int fd)
{
	struct read_format {
		uint64_t value;
		uint64_t time_enabled;
		uint64_t time_running;
	} rd;

	memset(&rd, 0, sizeof(struct read_format));
	ssize_t nread = read(fd, &rd, sizeof(struct read_format));

	if (nread < 0 && errno != 0) {
		return 0;
	}

	return rd.value;
}

/*
 * You would normally call this
 *
 * pe.type = perf_event_pmu_get_type("ddr0");
 */
uint32_t
perf_event_pmu_get_type(const char *type)
{
	char buf_path[PATH_MAX];
	uint32_t count = 0;
	FILE *fp = NULL;

	memset(buf_path, 0, sizeof(buf_path));
	snprintf(buf_path, sizeof(buf_path), "%s/%s/type", events_source, type);

	fp = fopen(buf_path, "r");
	if (!fp) {

		fprintf(stderr, "fopen(%s) failed: %s\n", buf_path, strerror(errno));

		return 0;
	}

	if (fscanf(fp, "%u", &count) != 1) {
		fclose(fp);
		return 0;
	}

	fclose(fp);
	return count;
}

uint32_t
perf_event_pmu_exist(const char *type)
{
	struct stat sb;
	char buf_path[PATH_MAX];

	memset(buf_path, 0, sizeof(buf_path));
	snprintf(buf_path, sizeof(buf_path), "%s/%s", events_source, type);

	if (stat(buf_path, &sb) == 0 && S_ISDIR(sb.st_mode))
	{
		return 1;
	}
	return 0;
}

/*
 * You would normally call this
 *
 * pe.config = perf_event_pmu_get_type("ddr0", "read-cycles");
 */
uint32_t
perf_event_pmu_get_event(const char *type, const char *event_name)
{
	char buf_path[PATH_MAX];
	FILE *fp = NULL;
	uint32_t event = 0;

	memset(buf_path, 0, sizeof(buf_path));
	snprintf(buf_path, sizeof(buf_path), "%s/%s/events/%s", events_source, type, event_name);

	fp = fopen(buf_path, "r");
	if (!fp) {

		fprintf(stderr, "fopen(%s) failed: %s\n", buf_path, strerror(errno));

		return 0;
	}

	if (fscanf(fp, "event=0x%x", &event) != 1) {
		fclose(fp);
		return 0;
	}
#ifdef HAVE_GPU_MALI
	if(!strncmp(event_name, "eddrtq_pm_wr", strlen("eddrtq_pm_wr")))
		event |=(0x0200);
	if(!strncmp(event_name, "eddrtq_pm_rd", strlen("eddrtq_pm_rd")))
		event |=(0x0500);
#endif

	fclose(fp);
	return event;
}
#endif
