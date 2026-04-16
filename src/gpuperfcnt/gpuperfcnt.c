/*
 * Copyright 2017-2018, 2024 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stdint.h>

#include "gpuperfcnt/gpuperfcnt.h"

const char *version = "1.4";

#ifndef HAVE_GPU_MALI
struct perf_device *
perf_init(struct perf_ops *perf_ops)
{
	struct perf_device *dev;

	dev = malloc(sizeof(*dev));
	if (!dev)
		return NULL;

	memset(dev, 0, sizeof(*dev));


	dev->ops = perf_ops;
	return dev;
}

void
perf_exit(struct perf_device *dev)
{
	if (dev->ops && dev->ops->close)
		dev->ops->close(dev);

	free(dev);
	dev = NULL;
}

int
perf_open(uint32_t flags, struct perf_device *dev)
{
	return dev->ops->open(flags, dev);
}

int
perf_open_with_fd(int fd, uint32_t flags, struct perf_device *dev)
{
	return dev->ops->open_with_fd(fd, flags, dev);
}

int
perf_profiler_enable(struct perf_device *dev)
{
	return dev->ops->enable(dev);
}

int
perf_profiler_enable_with_ctx(uint32_t ctx, struct perf_device *dev)
{
	return dev->ops->enable_with_ctx(ctx, dev);
}

int
perf_profiler_disable(struct perf_device *dev)
{
	return dev->ops->disable(dev);
}


int
perf_profiler_start(struct perf_device *dev)
{
	return dev->ops->start(dev);
}

int
perf_profiler_stop(struct perf_device *dev)
{
	return dev->ops->stop(dev);
}

uint32_t
perf_get_num_counters(uint32_t type, struct perf_device *dev)
{
	return dev->ops->get_num_counters(type);
}

int
perf_read_counters_3d(uint32_t type, void *data, struct perf_device *dev)
{
	return dev->ops->read_counters_3d(type, data, dev);
}

int
perf_read_counters_2d(void *data, struct perf_device *dev)
{
	return dev->ops->read_counters_2d(data, dev);
}

int
perf_read_register(uint32_t core_id, uint32_t reg, uint32_t *data, struct perf_device *dev)
{
	return dev->ops->read_register(core_id, reg, data, dev);
}

int
perf_write_register(uint32_t core_id, uint32_t reg, uint32_t data, struct perf_device *dev)
{
	return dev->ops->write_register(core_id, reg, data, dev);
}

int
perf_reset_counters(bool val, struct perf_device *dev)
{
	return dev->ops->reset_counters(val, dev);
}

int
perf_check_profiler(int *state, struct perf_device *dev)
{
	return dev->ops->profiler_is_available(state);
}

int
perf_context_set(uint32_t ctx, struct perf_device *dev)
{
	return dev->ops->context_set(ctx, dev);
}

int
perf_get_contexts(uint32_t **ctxs, uint32_t *ctx_no, uint32_t pid, struct perf_device *dev)
{
	return dev->ops->get_contexts(ctxs, ctx_no, pid, dev);
}

struct perf_counter_info *
perf_get_counter_info(uint32_t type, uint32_t id, struct perf_device *dev)
{
	return dev->ops->get_counter_info(type, id);
}

int
perf_get_driver_info(struct perf_driver_info *drv_info, struct perf_device *dev)
{
	return dev->ops->get_driver_info(drv_info, dev);
}

int
perf_get_hw_info(struct perf_hw_info *hw_info, struct perf_device *dev)
{
	return dev->ops->get_hw_info(hw_info, dev);
}

int
perf_free_hw_info(struct perf_hw_info *hw_info, struct perf_device *dev)
{
	return dev->ops->free_hw_info(hw_info);
}

enum perf_core_type
perf_get_core_type(uint32_t id, struct perf_device *dev)
{
	return dev->ops->get_core_type(id, dev);
}

int
perf_get_client_memory(struct perf_client_memory *cmem, int pid, struct perf_device *dev)
{
	return dev->ops->get_client_memory(cmem, pid, dev);
}

const char *
perf_get_last_error(struct perf_device *dev)
{
	return dev->ops->get_last_error(dev);
}

struct perf_version
perf_get_library_version(void)
{
	return (struct perf_version) { .git_version = XSTR(GIT_SHA), .version = version };
}

#endif
