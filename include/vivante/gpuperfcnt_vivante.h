/*
 * Copyright 2017 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef __PRIVATE_GPUPERFCNT_VIVANTE_H
#define __PRIVATE_GPUPERFCNT_VIVANTE_H

#include <stdint.h>
#include <stdbool.h>


struct perf_device;

/**
 *
 */
int
__vivante_open(uint32_t flags, struct perf_device *dev);

/**
 *
 */
int
__vivante_open_with_fd(int fd, uint32_t flags, struct perf_device *dev);

/**
 *
 */
int
__vivante_close(struct perf_device *dev);


/**
 *
 */
int
__vivante_profiler_enable(struct perf_device *dev);

/**
 *
 */
int
__vivante_profiler_enable_with_ctx(uint32_t ctx, struct perf_device *dev);

/**
 *
 */
int
__vivante_profiler_disable(struct perf_device *dev);

/**
 *
 */
int
__vivante_profiler_start(struct perf_device *dev);

/**
 *
 */
int
__vivante_profiler_stop(struct perf_device *dev);

/**
 *
 */
int
__vivante_trace_start(uint32_t ctx, struct perf_device *dev);

/**
 *
 */
int
__vivante_trace_stop(struct perf_device *dev);

/**
 *
 */
int
__vivante_profiler_read_counters_3d(uint32_t type, void *data, struct perf_device *dev);

/**
 *
 */
int
__vivante_profiler_read_counters_2d(void *data, struct perf_device *dev);

/**
 *
 */
int
__vivante_read_register(uint32_t reg, uint32_t *data, struct perf_device *dev);

/**
 *
 */
int
__vivante_read_register_core(uint32_t core_id, uint32_t reg, uint32_t *data, struct perf_device *dev);

/**
 *
 */
int
__vivante_write_register(uint32_t reg, uint32_t data, struct perf_device *dev);

/**
 *
 */
int
__vivante_write_register_core(uint32_t core_id, uint32_t reg, uint32_t data, struct perf_device *dev);

/**
 *
 */
uint32_t
__vivante_profiler_get_num_counters(uint32_t type);

/**
 *
 */
struct perf_counter_info *
__vivante_get_counter_info(uint32_t type, uint32_t id);

/**
 *
 */
int
__vivante_profiler_reset_counters(bool val, struct perf_device *dev);

/**
 *
 */
void
__vivante_profiler_dump_counters_3d_part(FILE *fp, uint32_t type, void *data, bool dump_empty);

/**
 *
 */
int
__vivante_profiler_check_profiler_is_enabled(int *state);


/**
 *
 */
int
___vivante_context_set(uint32_t ctx, struct perf_device *dev);

/**
 *
 */
int
__vivante_get_driver_info(struct perf_driver_info *drv_info, struct perf_device *dev);

/**
 *
 */
int
__vivante_get_hw_info(struct perf_hw_info *hw_info, struct perf_device *dev);

/**
 *
 */
int
__vivante_free_hw_info(struct perf_hw_info *hw_info);

/**
 *
 */
uint32_t *
__vivante_find_current_contexts(uint32_t *ctx_no, struct perf_device *dev);

/**
 *
 */
int
__vivante_get_contexts(uint32_t **ctxs, uint32_t *ctx_no, uint32_t pid, struct perf_device *dev);

/**
 *
 */
enum perf_core_type
__vivante_get_core_type(uint32_t id, struct perf_device *dev);


const char *
__vivante_get_last_error(struct perf_device *dev);

/**
 *
 */
int
__vivante_get_client_memory(struct perf_client_memory *cmem, int pid, struct perf_device *dev);


#endif /* __PRIVATE_GPUPERFCNT_VIVANTE_H */
