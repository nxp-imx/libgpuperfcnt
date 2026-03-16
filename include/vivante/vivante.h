/*
 * Copyright 2017-2018, 2020 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef __VIVANTE_H
#define __VIVANTE_H

#ifdef __cplusplus
extern "C" {
#endif

#ifndef __VSI_HAL__
/* use the one from the tool-chain */
#include "HAL/gc_hal_options.h" /* we need this to have a proper gcsHAL_INTERFACE */
#include "HAL/gc_hal.h"
#else
/* use the one supplied by the user at build time, tool-chain issue or QNX */
#include "gc_hal_options.h" /* idem as above */
#include "gc_hal.h"
#endif

#include <unistd.h>
#include <stdint.h>

#if defined __QNXTO__ || defined __QNX__
#include <sys/iomsg.h>
#include <sys/neutrino.h>
#ifndef _IOMGR_VIVANTE
#define _IOMGR_VIVANTE                  (_IOMGR_PRIVATE_BASE + 0x301)
#endif
#endif

#define PTR_TO_VIV(x)		((uint64_t) ((uintptr_t)(x)))
#define VIV_TO_PTR(x)		((void *) ((uintptr_t)(x)))
#define ARRAY_SIZE(array)	(sizeof(array)/sizeof(array[0]))

/* maximum amount of contexts possible, for two 3d gpus this is 4, for single
 * gpus this is 2, should be sufficient not allocate dynamically */
#define MAX_CONTEXTS_NR		10

struct vivante_conn;

struct vivante_private {
	struct perf_device *perf;	/** back-pointer to perf_device */
	enum vivante_hw_type hw_type;	/** the hw type we're opening with the driver */
	struct vivante_conn *conn;	/** the connection we're having with the driver */
};

/**
 * vivante specific err codes
 */
enum vivante_err_code {
	VIVANTE_ERR_NO_ERROR = 0,
	VIVANTE_ERR_NO_ACCESS = -1,
	VIVANTE_ERR_NO_GAL_DEVICE = -2,
	VIVANTE_ERR_KERNEL_MISMATCH = -3,
	VIVANTE_ERR_GET_BASE_ADDRESS = -4,
	VIVANTE_ERR_GET_CHIP_IDENTITY = -5,
	VIVANTE_ERR_GET_CHIP_INFO = -6,
	VIVANTE_ERR_GET_MEMORY_INFO = -7,
	VIVANTE_ERR_GET_DEBUGFS_INFO = -8,
};

/**
 *
 */
struct vivante_err {
	enum vivante_err_code err_code;
	const char *desc;
};

/**
 *
 */
enum vivante_core {
	VIVANTE_CORE_MAJOR, 	/* 0 */
	VIVANTE_CORE_3D1,		/* 1 */
	VIVANTE_CORE_3D2,
	VIVANTE_CORE_3D3,
	VIVANTE_CORE_3D4,
	VIVANTE_CORE_3D5,
	VIVANTE_CORE_3D6,
	VIVANTE_CORE_3D7,	/* 7 */
	VIVANTE_CORE_3D_MAX = VIVANTE_CORE_3D7, /* 7 */
	VIVANTE_CORE_2D, 	/* 8 */
	VIVANTE_CORE_VG,	/* 9 */
#if gcdDEC_ENABLE_AHB
	VIVANTE_CORE_DEC,
#endif      
	VIVANTE_CORE_COUNT
};

/**
 * vivante_kernel_driver: The vivante kernel driver
 */
struct vivante_kernel_driver {
	int major, minor;
	int patch, build;
};

/**
 * 
 */
enum vivante_features_word {
	viv_chipFeatures = 0,
	viv_chipMinorFeatures0 = 1,
	viv_chipMinorFeatures1 = 2,
	viv_chipMinorFeatures2 = 3,
	viv_chipMinorFeatures3 = 4,
	VIV_FEATURES_WORD_COUNT /* Must be last */
};

/**
 *
 */
struct vivante_chip {
	uint32_t chip_model;
	uint32_t chip_revision;
	uint32_t chip_features[VIV_FEATURES_WORD_COUNT];
	uint32_t stream_count;
	uint32_t chip_flags;
	uint32_t product_id;
	uint32_t gpu_core_count;
	uint32_t pixel_pipes;
	uint32_t resolve_pipes;
	uint32_t instruction_count;
	uint32_t num_constants;
	uint32_t varyings_count;
};

/**
 *
 */
struct vivante_chip_info {
	int count;
	enum vivante_hw_type types[VIVANTE_CORE_COUNT];
	uint32_t ids[VIVANTE_CORE_COUNT];
};

/**
 *
 * typedef struct _gcsDRIVER_ARGS {
 * 	gctUINT64   InputBuffer;
 * 	gctUINT64   InputBufferSize;
 * 	gctUINT64   OutputBuffer;
 * 	gctUINT64   OutputBufferSize;
 * }
 * gcsDRIVER_ARGS;
 */
struct vivante_ioctl_data {
	uint64_t in_buf;
	uint64_t in_size;

	uint64_t out_buf;
	uint64_t out_size;
};


#if defined __QNXTO__ || defined __QNX__
/**
 * QNX version
 */
struct vivante_ioctl_data_qnx {
	io_msg_t iomsg;
	struct _gcsHAL_INTERFACE iface;
};
#endif

/**
 *
 */
struct vivante_db_counters {
	uint64_t bytes;
	uint64_t max_bytes;
	uint64_t total_bytes;
	uint32_t alloc_count;
	uint32_t free_count;
};

/**
 *
 */
struct vivante_db_info {
	struct vivante_db_counters counters;
	uint64_t time;
};

/**
 *
 */
struct vivante_db {
	bool valid_process_id;
	uint32_t process_id;

	struct vivante_db_info vid_mem;
	struct vivante_db_info non_paged;
	struct vivante_db_info contigous;
	struct vivante_db_info gpu_idle;

	struct vivante_db_info vid_mem_pool[3];
};

/**
 *
 */
struct vivante_client_db {
	uint64_t total;
	uint64_t reserved;
	uint64_t contigous;
	uint64_t _virtual;
	uint64_t non_paged;

	float idle;
};

/**
 *
 */
struct vivante_memory_info {
	uint32_t internal_physical;
	uint32_t internal_size;

	uint32_t external_physical;
	uint32_t external_size;

	uint32_t contiguous_physical;
	uint32_t contiguous_size;
};

/**
 * while we have a ioctl() that could give us info about GPU, this doens't seem
 * to expose the 2D/VG side. So use this structure to store info from
 * $debugfs_path/info file, which shows that info.
 */
struct vivante_debugfs_gpu_info {
	uint32_t id;
	uint32_t model;
	uint32_t revision;
	uint32_t product;
	uint32_t eco;

	struct vivante_debugfs_gpu_info *next;
	struct vivante_debugfs_gpu_info *head;
};

enum vivante_conn_opts {
	FLAG_CLOSE = 1,
};

/**
 * vivante_conn: basic structure that holds basic info
 */
struct vivante_conn {
	int fd;
	enum vivante_hw_type hw_type;

	uint32_t opts;

	uint32_t base_addr;

	/** current process */
	uint32_t process;

	/** the context we're tracking */
	uint32_t context;

	uint32_t our_context;

	/** */
	enum vivante_err_code err_code;

	struct vivante_chip chip;
	struct vivante_chip_info chip_info;
	struct vivante_kernel_driver driver_info;
	/* a linked list with items found in info debugfs file */
	struct vivante_debugfs_gpu_info *info;
	struct vivante_memory_info mem_info;
};

struct vivante_debugfs_client {
	uint32_t pid;
	char *name;

	/** pointer to an array of contexts, used with gpuperf_debugfs_get_current_ctx() */
	uint32_t *ctx;
	uint32_t ctx_no;

	/** next client */
	struct vivante_debugfs_client *next;

	/** ist head */
	struct vivante_debugfs_client *head;
};

/**
 *
 */
int
vivante_ioctl(struct vivante_conn *conn, struct _gcsHAL_INTERFACE *cmd);

/**
 *
 */

#if (gcvVERSION_MAJOR==6)&&(gcvVERSION_MINOR>=4)
int
vivante_profile_ioctl(struct vivante_conn *conn, struct _gcsHAL_PROFILER_INTERFACE *cmd);
/**
 *
 */
#endif

enum vivante_err_code
vivante_open(enum vivante_hw_type hw_type, struct vivante_conn **conn);


/**
 *
 */
enum vivante_err_code
vivante_open_with_fd(int fd, enum vivante_hw_type hw_type, struct vivante_conn **__conn);

/**
 *
 */
int
vivante_close(struct vivante_conn *conn);

/**
 * @note Requires gcdREGISTER_ACCESS_FROM_USER=1
 */
int
vivante_read_register(struct vivante_conn *conn, uint32_t addr, uint32_t *data);


/**
 * @note Requires gcdREGISTER_ACCESS_FROM_USER=1
 */
int
vivante_write_register(struct vivante_conn *conn, uint32_t addr, uint32_t data);

int
vivante_read_register_core(struct vivante_conn *conn, uint32_t core_id, uint32_t addr, uint32_t *val);

int
vivante_write_register_core(struct vivante_conn *conn, uint32_t core_id, uint32_t addr, uint32_t val);

/**
 *
 */
void
vivante_show_chip_info(struct vivante_conn *conn);

/**
 *
 */
int
vivante_power_management_enable(struct vivante_conn *conn);

/**
 *
 */
int
vivante_power_management_disable(struct vivante_conn *conn);

/**
 *
 */

int
vivante_context_set(struct vivante_conn *conn, uint32_t ctx);
/**
 *
 */
int
vivante_context_create(struct vivante_conn *conn);

/**
 *
 */
int
vivante_context_create(struct vivante_conn *conn);

/**
 *
 */
int
vivante_context_destroy(struct vivante_conn *conn);

/**
 *
 */
void
vivante_show_memory_info(struct vivante_conn *conn);

/**
 *
 */
int
vivante_get_base_address(struct vivante_conn *conn);

/**
 *
 */
int
vivante_get_chip_identity(struct vivante_conn *conn);

int
vivante_get_chip_info(struct vivante_conn *conn);

/**
 *
 */
int
vivante_get_memory_info(struct vivante_conn *conn);

/**
 *
 */
int
vivante_get_kernel_version(struct vivante_conn *conn);

/**
 *
 */
int
vivante_get_debugfs_info(struct vivante_conn *conn, const char *path);

/**
 *
 */
int
vivante_destroy_debugfs_info(struct vivante_conn *conn);

/**
 *
 */
int
vivante_show_debugfs_info(struct vivante_conn *conn);

/**
 *
 */
int
vivante_mmap_memory(struct vivante_conn *conn);

/**
 *
 */
int
vivante_start_profiler(struct vivante_conn *conn);

/**
 *
 */
int
vivante_stop_profiler(struct vivante_conn *conn);

/**
 *
 */
int
vivante_dump_gpu_state(struct vivante_conn *conn);

/**
 *
 */
int
vivante_get_contexts(uint32_t **ctxs, uint32_t *ctx_no, uint32_t pid, struct vivante_conn *conn);

/**
 *
 */
int
vivante_query_db(struct vivante_conn *conn, pid_t pid, struct vivante_db *db);

/**
 *
 */
struct vivante_private *to_vivante(struct perf_device *dev);

#ifdef USE_DEBUG
void
vivante_debugfs_print_contexts(struct vivante_debugfs_client *clients);
#endif

#ifdef __cplusplus
}
#endif

#endif /* __VIVANTE_H */
