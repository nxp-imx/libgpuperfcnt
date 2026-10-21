/*
 * Copyright 2017-2020, 2022, 2024 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef HAVE_GPU_MALI
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#if defined __QNXTO__ || defined __QNX__
#define __EXT_QNX
#endif
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <stdbool.h>
#include <inttypes.h>
#include <assert.h>

#include "gpuperfcnt/gpuperfcnt.h"
#include "gpuperfcnt/gpuperfcnt_vivante.h"
#include "gpuperfcnt/gpuperfcnt_log.h"
#if !defined(NO_DEBUGFS)
#include "gpuperfcnt/gpuperfcnt_debugfs.h"
#endif

#include "vivante/gpuperfcnt_vivante.h"
#include "vivante/vivante.h"
#include "vivante/vivante_profiler.h"


static const char *galcore_devices[] = {
	"/dev/gal3d", "/dev/galcore", "/dev/graphics/galcore", NULL
};

static const struct vivante_err vivante_errors[] = {
	{ VIVANTE_ERR_NO_ERROR, "" },
	{ VIVANTE_ERR_NO_ACCESS, "Invalid access" },
	{ VIVANTE_ERR_NO_GAL_DEVICE, "No galcore device present" },
	{ VIVANTE_ERR_KERNEL_MISMATCH, "Kernel mismatch" },
	{ VIVANTE_ERR_GET_CHIP_INFO, "Could not retrieve chip info" },
	{ VIVANTE_ERR_GET_MEMORY_INFO, "Could not retrieve memory info", },
	{ VIVANTE_ERR_GET_BASE_ADDRESS, "Could not retrieve base address" },
	{ VIVANTE_ERR_GET_CHIP_IDENTITY, "Could not retrieve chip identity" },
	{ VIVANTE_ERR_GET_DEBUGFS_INFO, "COuld not retrieve debugfs info" }
};


/** maintain state of the current err code */
static enum vivante_err_code err_code = VIVANTE_ERR_NO_ERROR;

#if defined __QNXTO__ || defined __QNX__
static int
__vivante_ioctl(struct vivante_conn *conn, int request, void *data, size_t size)
{
	int ret, err;

	struct _gcsHAL_INTERFACE *cmd = (struct _gcsHAL_INTERFACE *) data;
	struct vivante_ioctl_data_qnx args = {};

	/* Send interface data as value. */
	memcpy(&args.iface, cmd, sizeof(args.iface));

	args.iomsg.i.type = _IO_MSG;
	args.iomsg.i.subtype = request;
	args.iomsg.i.mgrid = _IOMGR_VIVANTE;
	args.iomsg.i.combine_len = sizeof(args);

	err = errno;

	do {
		errno = 0;
		ret = MsgSend(conn->fd, &args, args.iomsg.i.combine_len, cmd, size);
	} while (ret == -1 && errno == EINTR);

	if (errno == 0)
		errno = err;

	return ret;


}
#elif defined(INTEGRITY)
static int
__vivante_ioctl(struct vivante_conn *conn, int request, void *data, size_t size)
{
    gceSTATUS status;
    struct _gcsHAL_INTERFACE *iface = (struct _gcsHAL_INTERFACE*)data;

    status = gcoOS_DeviceControl(gcvNULL, IOCTL_GCHAL_INTERFACE, iface, size, iface, size);

    if (status != gcvSTATUS_OK) {
        fprintf(stderr, "ERR: device control failed. Code %d\n", status);
        return -1;
    }

    return 0;
}
#else
static int
__vivante_ioctl(struct vivante_conn *conn, int request, void *data, size_t size)
{

	struct vivante_ioctl_data d = {
		.in_buf = PTR_TO_VIV(data),
		.in_size = size,
		.out_buf = PTR_TO_VIV(data),
		.out_size = size
	};

	int ret, err = errno;

	do {
		errno = 0;
		ret = ioctl(conn->fd, request, &d);
	} while (ret == -1 && errno == EINTR);

	/* restore err no */
	if (errno == 0)
		errno = err;

	return ret;
}
#endif


int
vivante_ioctl(struct vivante_conn *conn, struct _gcsHAL_INTERFACE *cmd)
{
	int ret;
	size_t iface_size = sizeof(gcsHAL_INTERFACE);

	cmd->hardwareType = (gceHARDWARE_TYPE) conn->hw_type;

	ret = __vivante_ioctl(conn, IOCTL_GCHAL_INTERFACE, cmd, iface_size);

	if (ret < 0 || cmd->status < 0) {
		dprintf("(ioctl) Command %d failed: gcvSTATUS=%d errno=%d:%s\n",
			cmd->command, cmd->status, errno, strerror(errno));
	}

	return (ret < 0) ? -1 : cmd->status;
}

#if (gcvVERSION_MAJOR==6)&&(gcvVERSION_MINOR>=4)
int
vivante_profile_ioctl(struct vivante_conn *conn, struct _gcsHAL_PROFILER_INTERFACE *cmd)
 {
  int ret;
  size_t iface_size = sizeof(gcsHAL_PROFILER_INTERFACE);

  cmd->hardwareType = (gceHARDWARE_TYPE) conn->hw_type;
   ret = __vivante_ioctl(conn,  IOCTL_GCHAL_PROFILER_INTERFACE, cmd, iface_size);

  if (ret < 0 || cmd->status < 0) {
   dprintf("(ioctl) Command %d failed: gcvSTATUS=%d errno=%d:%s\n",
    cmd->command, cmd->status, errno, strerror(errno));
  }

  return (ret < 0) ? -1 : cmd->status;
 }

#endif

static void
convert_chip_specs(struct vivante_chip *chip,
		   const struct _gcsHAL_QUERY_CHIP_IDENTITY *drv_chip)
{
	chip->chip_model = drv_chip->chipModel;
	chip->chip_revision = drv_chip->chipRevision;

#ifdef VIV_ENABLE_VG
	chip->chip_features[0] = drv_chip->chipFeatures;
	chip->chip_features[1] = drv_chip->chipMinorFeatures;
	chip->chip_features[2] = drv_chip->chipMinorFeatures1;
	chip->chip_features[3] = drv_chip->chipMinorFeatures2;
	chip->chip_features[4] = drv_chip->chipMinorFeatures3;
#endif

	chip->stream_count = drv_chip->streamCount;
	chip->gpu_core_count = drv_chip->gpuCoreCount;
	chip->chip_flags = drv_chip->chipFlags;

	chip->pixel_pipes = drv_chip->pixelPipes;
	chip->resolve_pipes = drv_chip->resolvePipes;
	chip->instruction_count = drv_chip->instructionCount;
	chip->num_constants = drv_chip->numConstants;
	chip->product_id = drv_chip->productID;
	chip->varyings_count = drv_chip->varyingsCount;
}


static int
__vivante_power_management_set(struct vivante_conn *conn, bool val)
{
	struct _gcsHAL_INTERFACE id = {};
	int err;

	id.command = gcvHAL_CONFIG_POWER_MANAGEMENT;
	if (val) {
		id.u.ConfigPowerManagement.enable = gcvTRUE;
	} else {
		id.u.ConfigPowerManagement.enable = gcvFALSE;
	}

	if ((err = vivante_ioctl(conn, &id)) != gcvSTATUS_OK) {
		return -1;
	}
	return 0;
}

int
vivante_power_management_enable(struct vivante_conn *conn)
{
	return __vivante_power_management_set(conn, gcvTRUE);
}

int
vivante_power_management_disable(struct vivante_conn *conn)
{
	return __vivante_power_management_set(conn, gcvFALSE);
}


static int
__vivante_context_set(struct vivante_conn *conn, bool val)
{
	int err;
	struct _gcsHAL_INTERFACE id = {};

	id.ignoreTLS = gcvFALSE;
	if (val) {
		id.command = gcvHAL_ATTACH;
		id.u.Attach.map = gcvFALSE;
	} else {
		id.command = gcvHAL_DETACH;
		id.u.Detach.context = conn->our_context;
	}

	if ((err = vivante_ioctl(conn, &id)) != gcvSTATUS_OK) {
		return -1;
	}

	if (val)
		conn->our_context = id.u.Attach.context;
	else
		conn->our_context = 0;

	return 0;
}

int
vivante_context_set(struct vivante_conn *conn, uint32_t ctx)
{
	if (conn)
		conn->context = ctx;

	return 0;
}

int
vivante_context_create(struct vivante_conn *conn)
{
	return __vivante_context_set(conn, gcvTRUE);
}

int
vivante_context_destroy(struct vivante_conn *conn)
{
	return __vivante_context_set(conn, gcvFALSE);
}

void
vivante_show_chip_info(struct vivante_conn *conn)
{
	struct vivante_chip *chip;
	assert(conn->fd > 0);

	chip = &conn->chip;

	dprintf("* Chip info:\n");
	dprintf("  Chip model: 0x%x\n", chip->chip_model);
	dprintf("  Chip revision: 0x%x\n", chip->chip_revision);

#ifdef VIV_ENABLE_VG
	dprintf("  Chip feature 0x%x\n", chip->chip_features[0]);
	dprintf("  Chip feature 0x%x\n", chip->chip_features[1]);
	dprintf("  Chip feature 0x%x\n", chip->chip_features[2]):
	dprintf("  Chip feature 0x%x\n", chip->chip_features[3]);
	dprintf("  Chip feature 0x%x\n", chip->chip_features[4]);
#endif

	dprintf("  Chip stream count: 0x%x\n", chip->stream_count);
	dprintf("  Chip gpu core count: 0x%x\n", chip->gpu_core_count);
	dprintf("  Chip flags: 0x%x\n", chip->chip_flags);

	dprintf("  Chip pixel pipes: 0x%x\n", chip->pixel_pipes);
	dprintf("  Chip resolve pipes: 0x%x\n", chip->resolve_pipes);
	dprintf("  Chip instruction count:  0x%x\n", chip->instruction_count);
	dprintf("  Chip num constants: 0x%x\n", chip->num_constants);
	dprintf("  Chip product id: 0x%x\n", chip->product_id);
	dprintf("  Chip varyings count: 0x%x\n", chip->varyings_count);
}

void
vivante_show_memory_info(struct vivante_conn *conn)
{
	dprintf("* Video memory:\n");

	dprintf("  Internal physical: 0x%08x\n", conn->mem_info.internal_physical);
	dprintf("  Internal size: 0x%08x\n", conn->mem_info.internal_size);
	dprintf("  External physical: %08x\n", conn->mem_info.external_physical);
	dprintf("  External size: 0x%08x\n", conn->mem_info.external_size);
	dprintf("  Contiguous physical: 0x%08x\n", conn->mem_info.contiguous_physical);
	dprintf("  Contiguous size: 0x%08x\n", conn->mem_info.contiguous_size);
}

int
vivante_get_memory_info(struct vivante_conn *conn)
{

	struct _gcsHAL_INTERFACE id = {};
	int err;

	/* retrive memory/map contigous memory */
	id.command = gcvHAL_QUERY_VIDEO_MEMORY;
	if ((err = vivante_ioctl(conn, &id)) != gcvSTATUS_OK) {
		dprintf("Failed to retrieve video memory\n");
		return -1;
	}

#if (gcvVERSION_MAJOR==6)&&(gcvVERSION_MINOR>=4)&&(gcvVERSION_PATCH>=0)
	conn->mem_info.internal_physical = id.u.QueryVideoMemory.internalPhysName;
	conn->mem_info.external_physical = id.u.QueryVideoMemory.externalPhysName;
	conn->mem_info.contiguous_physical = id.u.QueryVideoMemory.contiguousPhysName;
#else
	conn->mem_info.internal_physical = id.u.QueryVideoMemory.internalPhysical;
	conn->mem_info.external_physical = id.u.QueryVideoMemory.externalPhysical;
	conn->mem_info.contiguous_physical = id.u.QueryVideoMemory.contiguousPhysical;
#endif
	conn->mem_info.internal_size = id.u.QueryVideoMemory.internalSize;
	conn->mem_info.external_size = id.u.QueryVideoMemory.externalSize;
	conn->mem_info.contiguous_size = id.u.QueryVideoMemory.contiguousSize;

	return 0;
}

int
vivante_get_chip_identity(struct vivante_conn *conn)
{
	struct _gcsHAL_INTERFACE id = {};
	int err;

	/* retrive chip details */
	id.command = gcvHAL_QUERY_CHIP_IDENTITY;
	if ((err = vivante_ioctl(conn, &id)) != gcvSTATUS_OK) {
		dprintf("Failed to query chip identity\n");
		return -1;
	}

	convert_chip_specs(&conn->chip, &id.u.QueryChipIdentity);
	return 0;
}

 
int
vivante_get_chip_info(struct vivante_conn *conn)
{
	struct _gcsHAL_INTERFACE id = {};
	int err;

	/* retrive chip details */
	id.command = gcvHAL_CHIP_INFO;
	if ((err = vivante_ioctl(conn, &id)) != gcvSTATUS_OK) {
		dprintf("Failed to query chip info\n");
		return -1;
	}

	memcpy(&conn->chip_info, (void *) &id.u.ChipInfo, sizeof(struct vivante_chip_info));

	return 0;
}

int
vivante_get_base_address(struct vivante_conn *conn)
{
	struct _gcsHAL_INTERFACE id = {};
	int err;

	/* retrive base address */
	id.command = gcvHAL_GET_BASE_ADDRESS;
	if ((err = vivante_ioctl(conn, &id)) != gcvSTATUS_OK) {
		dprintf("Failed to get BASE_ADDRESS\n");
		return -1;
	}

	conn->base_addr = id.u.GetBaseAddress.baseAddress;

	return 0;
}

static int
vivante_check_version(struct vivante_kernel_driver driver_info)
{
	if (driver_info.major == gcvVERSION_MAJOR &&
	    driver_info.minor == gcvVERSION_MINOR) {
		return 0;
	}

	return -1;
}

int
vivante_get_kernel_version(struct vivante_conn *conn)
{
	struct _gcsHAL_INTERFACE id = {};
	int err;

	/* get driver version/name */
	id.command = gcvHAL_VERSION;
	if ((err = vivante_ioctl(conn, &id)) != gcvSTATUS_OK) {
		dprintf("Failed to get HAL VERSION\n");
		return -1;
	}

	conn->driver_info.major = id.u.Version.major;
	conn->driver_info.minor = id.u.Version.minor;
	conn->driver_info.patch = id.u.Version.patch;
	conn->driver_info.build = id.u.Version.build;
	
	/* verify if indeed the version matches */
	if (vivante_check_version(conn->driver_info) < 0) {
		return -1;
	}

	return 0;
}

int
vivante_get_debugfs_info(struct vivante_conn *conn, const char *path)
{
#if defined(NO_DEBUGFS)
	return -1;
#else
	FILE *file;
	char buf[1024];
	uint32_t gpu_id, gpu_product, gpu_revision, gpu_eco, gpu_model;

	assert(conn != NULL);

	gpu_id = gpu_product = gpu_revision = gpu_eco = gpu_model = 0;

	if (!path) {
		file = debugfs_fopen("info", "r");
	} else {
		file = fopen(path, "r");
	}

	assert(file != NULL);
	while ((fgets(buf, 1024, file)) != NULL) {
		int err;
		char *line = buf;
		char *points = NULL;

		/*
		 * Normal under the form:
		 *
		 * entry	:	value
		 *
		 */

		/* 
		 * we have an empty line between entries so use that as 
		 * a sign to create a new node and add it
		 */
		if ((points = strchr(line, ':')) == NULL) {

			if (conn->info == NULL) {
				conn->info = malloc(sizeof(struct vivante_debugfs_gpu_info));

				assert(conn->info != NULL);
				memset(conn->info, 0, sizeof(struct vivante_debugfs_gpu_info));
			}

			struct vivante_debugfs_gpu_info *info;
			info = malloc(sizeof(*info));

			/* model and revision must always have != 0 value */ 
			assert(gpu_model != 0 || gpu_revision != 0);

			/* save the values */
			info->id = gpu_id;
			info->model = gpu_model;
			info->revision = gpu_revision;
			info->product = gpu_product;
			info->eco = gpu_eco;

			/* add this entry to the list */
			info->next = conn->info->head;
			conn->info->head = info;

			/* reset the values */
			gpu_id = gpu_model = gpu_revision = gpu_product = gpu_eco = 0;

			/* skip this line and go to next */
			continue;
		}

		char *name = calloc(512, sizeof(char));
		err = sscanf(line, "%511[a-zA-Z0-9-]s", name);
		(void) err;

		/* we got a valid name */
		assert(name != NULL);

		/* advance ':' */
		points++;

		/* skip whitespace */
		while (*points == ' ' || *points == '\t')
			points++;

		int value;
		err = sscanf(points, "%x", &value);

		/* extract the values */
		if (!strncmp(name, "gpu", 3))
			gpu_id = value;
		if (!strncmp(name, "model", 5))
			gpu_model = value;
		if (!strncmp(name, "revision", 8))
			gpu_revision = value;
		if (!strncmp(name, "product", 7))
			gpu_product = value;
		if (!strncmp(name, "eco", 3))
			gpu_eco = value;

		free(name);
	}

	fclose(file);

	return 0;
#endif
}

int
vivante_destroy_debugfs_info(struct vivante_conn *conn)
{
	struct vivante_debugfs_gpu_info *info_iter = NULL;

	if (!conn)
		return -1;

#if defined(NO_DEBUGFS)
	return -1;
#endif
	if (!conn->info)
		return -1;

	if (!conn->info->head)
		return -1;

	info_iter = conn->info->head;

	while (info_iter) {
		if (info_iter->next == NULL) {
			free(info_iter);
			info_iter = NULL;
		} else {

			/* need a way to remove the node but also allow to move
			 * forward in the list */
			struct vivante_debugfs_gpu_info *it_next = info_iter->next;
			free(info_iter);
			info_iter = it_next;
		}

		if (info_iter && info_iter->next)
			info_iter = info_iter->next;
	}

	free(conn->info);
	conn->info = NULL;

	return 0;
}

int
vivante_show_debugfs_info(struct vivante_conn *conn)
{
	struct vivante_debugfs_gpu_info *iter;
	uint8_t i = 0;

#if defined(NO_DEBUGFS)
#ifdef USE_DEBUG
    fprintf(stdout, "Debug FS not enabled.\n");
#endif
	return -1;
#endif
	for (iter = conn->info->head; iter != NULL; iter = iter->next) {
		fprintf(stdout, " id: %"PRIu32"\n", iter->id);
		fprintf(stdout, " model: %"PRIu32"\n", iter->model);
		i++;
	}

	fprintf(stdout, " Debugfs entries: %u\n", i);

	return 0;
}


enum vivante_err_code
vivante_open(enum vivante_hw_type hw_type, struct vivante_conn **__conn)
{
	const char **gal_name;
	enum vivante_err_code verr = VIVANTE_ERR_NO_ERROR;

	struct vivante_conn *conn;

	conn = malloc(sizeof(*conn));
	if (!conn)
		return -1;

	memset(conn, 0, sizeof(struct vivante_conn));
	conn->hw_type = hw_type;
	conn->fd = -1;

#if !defined(NO_DEBUGFS)
	/* find out which gal device exists in the system */
	for (gal_name = galcore_devices; *gal_name && conn->fd < 0; ++gal_name) {
		conn->fd = open(*gal_name, O_RDWR | O_CLOEXEC);
		/* bail early in case we find it but we're not root */
		if (conn->fd < 0 && errno == EACCES) {
			verr = VIVANTE_ERR_NO_ACCESS;
			goto err;
		}
	}

	if (conn->fd < 0) {
		verr = VIVANTE_ERR_NO_GAL_DEVICE;
		goto err;
	}
#endif


	/* allow to run even if we have a mis-match kernel */
	if (vivante_get_kernel_version(conn) < 0) {
		verr = VIVANTE_ERR_KERNEL_MISMATCH;
	}
	if (vivante_get_base_address(conn) < 0) {
		verr = VIVANTE_ERR_GET_BASE_ADDRESS;
		goto err;
	}
	if (vivante_get_chip_identity(conn) < 0) {
		verr = VIVANTE_ERR_GET_CHIP_IDENTITY;
		goto err;
	}
	if (vivante_get_chip_info(conn) < 0) {
		verr = VIVANTE_ERR_GET_CHIP_INFO;
		goto err;
	}
	if (vivante_get_memory_info(conn) < 0) {
		verr = VIVANTE_ERR_GET_MEMORY_INFO;
		goto err;
	}
#if !defined(NO_DEBUGFS)
	if (vivante_get_debugfs_info(conn, NULL) < 0) {
		verr = VIVANTE_ERR_GET_DEBUGFS_INFO;
		goto err;
	}
#endif

#ifdef USE_DEBUG
	vivante_show_memory_info(conn);
	vivante_show_chip_info(conn);
#if !defined(NO_DEBUGFS)
	vivante_show_debugfs_info(conn);
#endif
#endif

	conn->opts |= (1 << FLAG_CLOSE);
	conn->process = getpid();

	*__conn = conn;
	/* save the err code */
	conn->err_code = verr;
	return verr;

err:
	if (conn->fd >= 0)
		close(conn->fd);

	err_code = verr;
	if (conn)
		free(conn);
	return verr;
}

enum vivante_err_code
vivante_open_with_fd(int fd, enum vivante_hw_type hw_type, struct vivante_conn **__conn)
{
	enum vivante_err_code verr = VIVANTE_ERR_NO_ERROR;
	struct vivante_conn *conn = malloc(sizeof(*conn));
	if (!conn)
		return -1;

	if (fd < 0)
		goto err;

	memset(conn, 0, sizeof(struct vivante_conn));
	conn->hw_type = hw_type;
#if defined(NO_DEBUGFS)
	conn->fd = -1;
#else
	conn->fd = fd;
#endif

	if (vivante_get_kernel_version(conn) < 0) {
		verr = VIVANTE_ERR_KERNEL_MISMATCH;
	}
	if (vivante_get_base_address(conn) < 0) {
		verr = VIVANTE_ERR_GET_BASE_ADDRESS;
		goto err;
	}
	if (vivante_get_chip_identity(conn) < 0) {
		verr = VIVANTE_ERR_GET_CHIP_INFO;
		goto err;
	}
	if (vivante_get_chip_info(conn) < 0) {
		verr = VIVANTE_ERR_GET_CHIP_INFO;
		goto err;
	}
	if (vivante_get_memory_info(conn) < 0) {
		verr = VIVANTE_ERR_GET_BASE_ADDRESS;
		goto err;
	}
#if !defined(NO_DEBUGFS)
	if (vivante_get_debugfs_info(conn, NULL) < 0) {
		verr = VIVANTE_ERR_GET_DEBUGFS_INFO;
		goto err;
	}
#endif

#ifdef USE_DEBUG
	vivante_show_memory_info(conn);
	vivante_show_chip_info(conn);
#if !defined(NO_DEBUGFS)
	vivante_show_debugfs_info(conn);
#endif
#endif

	conn->process = getpid();
	/* save err code */
	conn->err_code = verr;

	*__conn = conn;
	return verr;

err:
	err_code = verr;
	if (conn)
		free(conn);
	return verr;
}

int
vivante_close(struct vivante_conn *conn)
{
	if (conn) {
#if !defined(NO_DEBUGFS)
		if (conn->opts & (1 << FLAG_CLOSE)) {
			close(conn->fd);
		}

		/* destroy the info database */
		vivante_destroy_debugfs_info(conn);
#endif

		free(conn);
		conn = NULL;
	}

	return 0;
}


int
vivante_read_register(struct vivante_conn *conn, uint32_t addr, uint32_t *val)
{
	int err = 0;
	struct _gcsHAL_INTERFACE id = {};

	id.command = gcvHAL_READ_REGISTER;
	id.u.ReadRegisterData.address = addr;

	err = vivante_ioctl(conn, &id);

	*val = id.u.ReadRegisterData.data;

	return err;
}

int
vivante_write_register(struct vivante_conn *conn, uint32_t addr, uint32_t val)
{
	int err;
	struct _gcsHAL_INTERFACE id = {};
	id.command = gcvHAL_WRITE_REGISTER;

	id.u.WriteRegisterData.address = addr;
	id.u.WriteRegisterData.data = val;

	err = vivante_ioctl(conn, &id);

	return err;
}

int
vivante_read_register_core(struct vivante_conn *conn, uint32_t core_id, uint32_t addr, uint32_t *val)
{
	int err = 0;
	struct _gcsHAL_INTERFACE id = {};

	id.command = gcvHAL_READ_REGISTER;
	id.coreIndex = core_id;
	id.u.ReadRegisterData.address = addr;


	err = vivante_ioctl(conn, &id);

	*val = id.u.ReadRegisterData.data;

	return err;
}

int
vivante_write_register_core(struct vivante_conn *conn, uint32_t core_id, uint32_t addr, uint32_t val)
{
	int err;
	struct _gcsHAL_INTERFACE id = {};

	id.command = gcvHAL_WRITE_REGISTER;
	id.coreIndex = core_id;
	id.u.WriteRegisterData.address = addr;
	id.u.WriteRegisterData.data = val;

	err = vivante_ioctl(conn, &id);

	return err;
}

int
vivante_dump_gpu_state(struct vivante_conn *conn)
{
	struct _gcsHAL_INTERFACE id = {};
	id.command = gcvHAL_DUMP_GPU_STATE;

	return vivante_ioctl(conn, &id);
}

static int
vivante_debugfs_get_current_ctx(struct vivante_debugfs_client *client, const char *path)
{
#if defined(NO_DEBUGFS)
	return -1;
#else
	FILE *file;
	char buf[1024];
	bool found_process = false;
	int __nr = 0;

	if (!path) {
		file = debugfs_fopen("database", "r");
	} else {
		file = fopen(path, "r");
	}

	if (!file)
		return -1;

	memset(buf, 0, sizeof(char) * 1024);

	while ((fgets(buf, 1024, file)) != NULL) {
		char *line = buf;

		/* check if this is the process we're interested in */
		if (strncmp(line, "Process:", 8) == 0) {
			uint32_t pid, err;

			char *name = calloc(512, sizeof(char));
			err = sscanf(line, "Process: %d   %511[a-zA-Z0-9-]s\n", &pid, name);

			if (name && err == 2) {
				if (client->pid == pid &&
				    !strncmp(client->name, name, strlen(name))) {
					client->ctx_no = 0;
					found_process = true;
				} else {
					/* it could be that other process
					 * follow this one so we might get
					 * invalid contexts */
					found_process = false;
				}
			}
			free(name);
		}

		/* go to next line if we didn't found our process */
		if (!found_process)
			continue;

		if (!strncmp(line, "Context", 7)) {
			char *str = line;
			uint32_t no = 0;

			/* skip context */
			str += 7;

			/* skip white-space */
			while (str && (*str == ' ' || *str == '\t'))
					str++;

			/* we might need to get this value 0 -> GPU0, 1 -> GPU1 */
			if (*str == '0' || *str == '1')
				str++;

			/* skip white-space */
			while (str && (*str == ' ' || *str == '\t'))
					str++;

			sscanf(str, "%x", &no);

			/* save it if we found a valid ctx */
			if (no) {
				if (client->ctx == NULL) {
					client->ctx = malloc(sizeof(uint32_t) * 10);

					assert(client->ctx != NULL);
					memset(client->ctx, 0, sizeof(uint32_t) * 10);
				}

				assert(__nr < 10);

				client->ctx[__nr] = no;
				__nr++;
			}
		}
	}

	client->ctx_no = __nr;

	fclose(file);
	return 0;
#endif
}

#ifdef USE_DEBUG
void
vivante_debugfs_print_contexts(struct vivante_debugfs_client *clients)
{
#if defined(NO_DEBUGFS)
	fprintf(stderr, "ERR: DEBUG_FS is disabled.\n");
	return;
#endif
	size_t i;

	if (clients->ctx_no) {
		fprintf(stdout, "Showing contexts %"PRIu32" for PID %"PRIu32": ",
				clients->ctx_no, clients->pid);

		for (i = 0; i < clients->ctx_no; i++) {
			if (i == (clients->ctx_no - 1))
				fprintf(stdout, "%u", clients->ctx[i]);
			else
				fprintf(stdout, "%u,", clients->ctx[i]);
		}

		fprintf(stdout, "\n");
	}
}
#endif

static int
vivante_debugfs_get_current_clients(struct vivante_debugfs_client *clients, const char *path)
{
#if defined(NO_DEBUGFS)
	return -1;
#else
	FILE *file = NULL;
	char buf[1024];
	int i = 0;

	memset(clients, 0, sizeof(*clients));

	if (!path) {
		file = debugfs_fopen("clients", "r");
	} else {
		file = fopen(path, "r");
	}

	if (!file)
		return 0;

	memset(buf, 0, sizeof(char) * 1024);

	while ((fgets(buf, 1024, file)) != NULL) {
		char *line = buf;

		/* skip PID and -- */
		if (*line == 'P' || *line == '-') {
			continue;
		}

		struct vivante_debugfs_client *client;
		int err;

		client = malloc(sizeof(*client));

		assert(client != NULL);
		memset(client, 0, sizeof(*client));

#if defined __QNXTO__ || defined __QNX__
		client->name = malloc(sizeof(char) * 512);
		err = sscanf(line, "%d  %511[a-zA-Z0-9-]s\n", &client->pid, client->name);
#else
		err = sscanf(line, "%u     %ms", &client->pid, &client->name);
#endif

		/* it could be we have garbage in clients */
		if (err != 2) {
			if (client->name)
				free(client->name);
			free(client);
			continue;
		}

		client->next = clients->head;
		clients->head = client;


		i++;
	}

	fclose(file);
	return i;
#endif
}

static void
vivante_debugfs_free_clients(struct vivante_debugfs_client *clients)
{
#if !defined(NO_DEBUGFS)
	struct vivante_debugfs_client *it = clients->head;

	while (it) {
		if (it->next == NULL) {
			/* this is the last one */
			if (it->ctx)
				free(it->ctx);
			free(it);

			break;
		} else {
			/* save next so we can remove the current node */
			struct vivante_debugfs_client *it_next = it->next;

			/* free all storage */
			if (it->ctx) {
				free(it->ctx);
				it->ctx = NULL;
			}

			free(it);
			it = it_next;
		}
	}

	memset(clients, 0, sizeof(*clients));
#endif
}

int
vivante_get_contexts(uint32_t **ctxs, uint32_t *ctx_no, uint32_t pid, struct vivante_conn *conn)
{
#if !defined(NO_DEBUGFS)
	(void) conn;
	struct vivante_debugfs_client clients;
	struct vivante_debugfs_client *client;

	static uint32_t __ctxs[MAX_CONTEXTS_NR];
	bool found = false;

	memset(__ctxs, 0, sizeof(__ctxs));
	*ctx_no = 0;

	if (vivante_debugfs_get_current_clients(&clients, NULL) < 0)
		return -1;

	for (client = clients.head; client != NULL; client = client->next) {
		/* we are specifically interested in this process */
		if (pid == client->pid) {

			/* retrieves all contexts */
			if (vivante_debugfs_get_current_ctx(client, NULL) < 0)
				break;

			for (uint32_t i = 0; i < client->ctx_no; i++) {
				/* in case we run over */
				assert(i <= MAX_CONTEXTS_NR);
				assert(client->ctx != NULL);
				__ctxs[i] = client->ctx[i]; 
				fprintf(stdout, "Added ctx %u\n", __ctxs[i]);
			}

			found = true;
			break;
		}
	}

  if (found) {
     *ctx_no = client->ctx_no;
  }

	vivante_debugfs_free_clients(&clients);
	
	if (found) {
		*ctxs = __ctxs;
		return 0;
	}
#endif

	return -1;
}


int
vivante_query_db(struct vivante_conn *conn, pid_t pid, struct vivante_db *db)
{
	int err = 0;
	struct _gcsHAL_INTERFACE id = {};

	id.command = gcvHAL_DATABASE;
	id.u.Database.processID = (uint32_t) pid;
	id.u.Database.validProcessID = gcvTRUE;

	if ((err = vivante_ioctl(conn, &id)) != gcvSTATUS_OK) {
		return err;
	}
	
	memcpy(db, (void *) &id.u.Database, sizeof(struct vivante_db));

	return err;
}

inline struct vivante_private *
to_vivante(struct perf_device *dev)
{
	return (struct vivante_private *) dev->_private;
}

int
__vivante_open(uint32_t flags, struct perf_device *dev)
{
	int err;
	struct vivante_private *priv = malloc(sizeof(*priv));

	if (!priv)
		return -1;

	dev->_private = priv;
	priv->perf = dev;

	priv->hw_type = flags;
	err = vivante_open(priv->hw_type, &priv->conn);

	return err;
}

int
__vivante_open_with_fd(int fd, uint32_t flags, struct perf_device *dev)
{
	int err;
	struct vivante_private *priv = malloc(sizeof(*priv));

	if (!priv)
		return -1;

	dev->_private = priv;
	priv->perf = dev;

	priv->hw_type = flags;
	err = vivante_open_with_fd(fd, priv->hw_type, &priv->conn);

	return err;
}

int
__vivante_close(struct perf_device *dev)
{
	assert(dev != NULL && dev->_private != NULL);

	struct vivante_private *priv = (struct vivante_private *) dev->_private;

	return vivante_close(priv->conn);
}

int
__vivante_profiler_enable(struct perf_device *dev)
{
	struct vivante_private *priv = (struct vivante_private *) dev->_private;
	return vivante_profiler_enable(priv->conn);
}

int
__vivante_profiler_enable_with_ctx(uint32_t ctx, struct perf_device *dev)
{
	struct vivante_private *priv = (struct vivante_private *) dev->_private;
	return vivante_profiler_enable_with_ctx(ctx, priv->conn);
}

int
__vivante_profiler_disable(struct perf_device *dev)
{
	struct vivante_private *priv = (struct vivante_private *) dev->_private;
	return vivante_profiler_disable(priv->conn);
}

int
__vivante_profiler_start(struct perf_device *dev)
{

	struct vivante_private *priv = (struct vivante_private *) dev->_private;
	return vivante_profiler_start(priv->conn);
}

int
__vivante_profiler_stop(struct perf_device *dev)
{
	struct vivante_private *priv = (struct vivante_private *) dev->_private;
	return vivante_profiler_stop(priv->conn);
}

int
__vivante_trace_start(uint32_t ctx, struct perf_device *dev)
{
	struct vivante_private *priv = (struct vivante_private *) dev->_private;
	return vivante_profiler_trace_start(priv->conn, ctx);
}

int
__vivante_trace_stop(struct perf_device *dev)
{
	struct vivante_private *priv = (struct vivante_private *) dev->_private;
	return vivante_profiler_trace_stop(priv->conn);
}

int
__vivante_profiler_read_counters_3d(uint32_t type, void *data, struct perf_device *dev)
{
	uint32_t *out_part = (uint32_t *) data;
	struct vivante_private *priv = (struct vivante_private *) dev->_private;

	assert(out_part != NULL);

	return vivante_profiler_read_counters_3d_new_part(priv->conn, type, out_part);
}

int
__vivante_profiler_read_counters_2d(void *data, struct perf_device *dev)
{
	uint32_t *out = (uint32_t *) data;
	struct vivante_private *priv = (struct vivante_private *) dev->_private;

	assert(out != NULL);
	return vivante_profiler_read_counters_2d(priv->conn, out);
}

uint32_t
__vivante_profiler_get_num_counters(uint32_t type)
{
	return vivante_profiler_get_num_counters(type);
}

struct perf_counter_info *
__vivante_get_counter_info(uint32_t type, uint32_t id)
{
	return (struct perf_counter_info *) vivante_profiler_get_counter_info(type, id);
}

int
__vivante_profiler_reset_counters(bool val, struct perf_device *dev)
{
	struct vivante_private *priv = (struct vivante_private *) dev->_private;

	return vivante_profiler_reset_counters(priv->conn, val);
}

void
__vivante_profiler_dump_counters_3d_part(FILE *fp, uint32_t type, void *data, bool dump_empty)
{
	uint32_t *ddata = (uint32_t *) data;

	assert(ddata != NULL);

	vivante_profiler_dump_3d_counters(fp, type, ddata, dump_empty);
}

int
__vivante_profiler_check_profiler_is_enabled(int *state)
{
	return vivante_profiler_check_profiler_is_enabled(state);
}

int
__vivante_get_contexts(uint32_t **ctxs, uint32_t *ctx_no, uint32_t pid, struct perf_device *dev)
{
	struct vivante_private *priv = (struct vivante_private *) dev->_private;
	return vivante_get_contexts(ctxs, ctx_no, pid, priv->conn);
}

int
__vivante_read_register(uint32_t reg, uint32_t *data, struct perf_device *dev)
{
	struct vivante_private *priv = to_vivante(dev);
	return vivante_read_register(priv->conn, reg, data);
}

int
__vivante_read_register_core(uint32_t core_id, uint32_t reg, uint32_t *data, struct perf_device *dev)
{
	struct vivante_private *priv = to_vivante(dev);
	return vivante_read_register_core(priv->conn, core_id, reg, data);
}

int
__vivante_write_register(uint32_t reg, uint32_t data, struct perf_device *dev)
{
	struct vivante_private *priv = to_vivante(dev);
	return vivante_write_register(priv->conn, reg, data);
}

int
__vivante_write_register_core(uint32_t core_id, uint32_t reg, uint32_t data, struct perf_device *dev)
{
	struct vivante_private *priv = to_vivante(dev);
	return vivante_write_register_core(priv->conn, core_id, reg, data);
}

int
___vivante_context_set(uint32_t ctx, struct perf_device *dev)
{
	return vivante_context_set(to_vivante(dev)->conn, ctx);
}

int
__vivante_get_driver_info(struct perf_driver_info *drv_info, struct perf_device *dev)
{
	struct vivante_private *priv = to_vivante(dev);

	drv_info->major = priv->conn->driver_info.major;
	drv_info->minor = priv->conn->driver_info.minor;
	drv_info->patch = priv->conn->driver_info.patch;
	drv_info->build = priv->conn->driver_info.build;

	return 0;
}

int
__vivante_get_hw_info(struct perf_hw_info *hw_info, struct perf_device *dev)
{
	struct vivante_private *priv = to_vivante(dev);
	struct vivante_debugfs_gpu_info *iter = NULL;

	memset(hw_info, 0, sizeof(struct perf_hw_info));

	if (!priv->conn)
		return -1; /* Connection not opened yet */

	if (!priv->conn->info)
		return -1; /* DEBUG_FS disabled, or data not loaded yet */

	for (iter = priv->conn->info->head; iter != NULL; iter = iter->next) {

		struct perf_hw_info *h_info = malloc(sizeof(*h_info));

		assert(h_info != NULL);
		h_info->model = iter->model;
		h_info->id = iter->id;
		h_info->product = iter->product;
		h_info->revision = iter->revision;

		h_info->next = hw_info->head;
		hw_info->head = h_info;
	}

	return 0;
}


int
__vivante_free_hw_info(struct perf_hw_info *hw_info)
{
	struct perf_hw_info *info_iter = NULL;

	if (!hw_info->head)
		return -1;

	info_iter = hw_info->head;

	while (info_iter) {
		if (info_iter->next == NULL) {
			free(info_iter);
			info_iter = NULL;

			break;
		} else {

			/* need a way to remove the node but also allow to move
			 * forward in the list */
			struct perf_hw_info *it_next = info_iter->next;
			free(info_iter);
			info_iter = it_next;
		}
	}

	memset(hw_info, 0, sizeof(struct perf_hw_info));
	return 0;
}

enum perf_core_type
__vivante_get_core_type(uint32_t id, struct perf_device *dev)
{
	struct vivante_private *priv = to_vivante(dev);
	(void) priv;

	if (id <= VIVANTE_CORE_3D_MAX)
		return PERF_CORE_3D;

	if (id == VIVANTE_CORE_2D)
		return PERF_CORE_2D;

	if (id == VIVANTE_CORE_VG)
		return PERF_CORE_VG;


	return PERF_CORE_INVALID;
}

int
__vivante_get_client_memory(struct perf_client_memory *cmem, int pid, struct perf_device *dev)
{
	struct vivante_private *priv = to_vivante(dev);
	struct vivante_db db = {};

	if (vivante_query_db(priv->conn, pid, &db) < 0)
		return -1;

	cmem->reserved 	= db.vid_mem_pool[0].counters.bytes;
	cmem->contigous = db.vid_mem_pool[1].counters.bytes;
	cmem->_virtual 	= db.vid_mem_pool[2].counters.bytes;

#if (gcvVERSION_MAJOR==6)&&(gcvVERSION_MINOR>=4)&&(gcvVERSION_PATCH>=0)
          cmem->non_paged =db.non_paged.counters.bytes;

#else
	cmem->non_paged = db.contigous.counters.bytes +
			  db.non_paged.counters.bytes;
#endif

	cmem->idle 	= db.gpu_idle.time / 1000000.0f;

	cmem->total = cmem->reserved + cmem->contigous +
		      cmem->_virtual + cmem->non_paged;

	return 0;
}

const char *
__vivante_get_last_error(struct perf_device *dev)
{
	struct vivante_private *priv = to_vivante(dev);
	uint32_t i;

	for (i = 0; i < ARRAY_SIZE(vivante_errors); i++) {
		if (priv->conn) {
			if (vivante_errors[i].err_code == priv->conn->err_code)
				return vivante_errors[i].desc;
		} else {
			if (vivante_errors[i].err_code == err_code)
				return vivante_errors[i].desc;
		}
	}

	return NULL;
}

#endif
