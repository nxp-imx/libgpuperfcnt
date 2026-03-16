/*
 * Copyright 2017, 2024 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <fcntl.h>
#include <assert.h>
#include <inttypes.h>

#include "gpuperfcnt/gpuperfcnt.h"
#include "gpuperfcnt/gpuperfcnt_vivante.h"
#include "vivante/gpuperfcnt_vivante.h"

#ifndef HAVE_GPU_MALI

/**
 * vivante_ops 
 */
struct perf_ops vivante_ops = {
	.open 				= __vivante_open,
	.open_with_fd 			= __vivante_open_with_fd,
	.close 				= __vivante_close,

	.enable 			= __vivante_profiler_enable,
	.enable_with_ctx 		= __vivante_profiler_enable_with_ctx,
	.disable 			= __vivante_profiler_disable,

	.start 				= __vivante_profiler_start,
	.stop 				= __vivante_profiler_stop,

	.read_counters_3d		= __vivante_profiler_read_counters_3d,
	.read_counters_2d 		= __vivante_profiler_read_counters_2d,

	.read_register 			= __vivante_read_register_core,
	.write_register 		= __vivante_write_register_core,

	.get_num_counters		= __vivante_profiler_get_num_counters,
	.get_counter_info 		= __vivante_get_counter_info,

	.reset_counters			= __vivante_profiler_reset_counters,
	.profiler_is_available		= __vivante_profiler_check_profiler_is_enabled,

	.get_contexts			= __vivante_get_contexts,

	.context_set			= ___vivante_context_set,

	.get_driver_info 		= __vivante_get_driver_info,
	.get_hw_info 			= __vivante_get_hw_info,
	.free_hw_info     		= __vivante_free_hw_info,

	.get_client_memory 		= __vivante_get_client_memory,
	.get_core_type			= __vivante_get_core_type,
	.get_last_error			= __vivante_get_last_error,
};
#endif
