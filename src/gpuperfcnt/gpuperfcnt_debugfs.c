/*
 * Copyright 2017-2018, 2022, 2024 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/mount.h>
#include <fcntl.h>
#include <string.h>
#include <stdbool.h>
#include <assert.h>

#include "gpuperfcnt/gpuperfcnt_log.h"
#include "gpuperfcnt/gpuperfcnt_debugfs.h"

#if defined __QNXTO__ || defined __QNX__
#include <string.h>
#include <errno.h>
#endif

/*
 * for QNX root is "/dev/gc"
 */
struct debugfs_t {
	char root[ROOT_DEBUG_PATH];	/* usually /sys/kernel/debug */
	char path[ROOT_GC_PATH];	/* for vivante this is 'gc' */
};

#if defined __QNXTO__ || defined __QNX__
static const char *
debugfs_mount(void)
{
	/* this is hard-coded at the moment */
	return "/dev/gc";
}
#else

/*
 * verifies if path is mounted by making use of stat, st_dev
 */
static bool
debugfs_is_mounted(const char *path)
{
	dev_t dot, dotdot;
	struct stat st;

	char buf[ROOT_GC_PATH];

	memset(buf, 0, sizeof(char) * ROOT_GC_PATH);
	snprintf(buf, sizeof(buf), "%s", path);
	if (stat(buf, &st) < 0)
		return false;

	dot = st.st_dev;

	memset(buf, 0, sizeof(char) * ROOT_GC_PATH);
	snprintf(buf, sizeof(buf), "%s/..", path);
	if (stat(buf, &st) < 0)
		return false;

	dotdot = st.st_dev;

	/* if st_dev matches it means that path has not been mounted */
	return dot != dotdot;
}

static const char *
debugfs_mount(void)
{
	struct stat st;

	if (stat("/debug/gc", &st) == 0)
		return "/debug/gc";

#ifndef HAVE_GPU_MALI
	if (stat("/sys/kernel/debug/gc", &st) == 0)
		return "/sys/kernel/debug";
#else
	if (stat("/sys/kernel/debug/mali0", &st) == 0)
		return "/sys/kernel/debug";

#endif
	/* if it is not mounted, try to mount it */
	if (!debugfs_is_mounted("/sys/kernel/debug")) {
		dprintf("debufs is not mounted yet\n");
		if (mount("debug", "/sys/kernel/debug", "debugfs", 0, 0) < 0) {
			dprintf("Failed to mount debugfs. Make sure you are root!\n");
			return NULL;
		}
	}

	return "/sys/kernel/debug";
}
#endif

/*
 * this works as singleton from C++
 */
static struct debugfs_t *
debugfs_init(void)
{
	static bool init_done = false;
	static struct debugfs_t debugfs;
	const char *mnt_point;

	if (init_done)
		return &debugfs;

	mnt_point = debugfs_mount();
	if (!mnt_point) {
		dprintf("Failed to mount debugfs!\n");
		return NULL;
	}

	if ((strlen(mnt_point)+1) > ROOT_DEBUG_PATH) {
		dprintf("debug root length too long!\n");
		return NULL;
	}

	memcpy(debugfs.root, mnt_point, strlen(mnt_point)+1);

#if !defined __QNXTO__ && !defined __QNX__
	struct stat st;
#ifndef HAVE_GPU_MALI
	snprintf(debugfs.path, sizeof(debugfs.path), "%s/%s", debugfs.root, "gc");
#else
snprintf(debugfs.path, sizeof(debugfs.path), "%s/%s", debugfs.root, "mali0");
#endif
	//dprintf("debugfs %s\n", debugfs.path);
	if (stat(debugfs.path, &st) < 0) {
		dprintf("Failed stat debugfs %s\n", debugfs.path);
		memset(debugfs.root, 0, sizeof(debugfs.root));
		memset(debugfs.path, 0, sizeof(debugfs.path));
		return NULL;
	}
#endif
	init_done = true;
	return &debugfs;
}

int
debugfs_open(const char *fn, int mode)
{
	struct debugfs_t *debugfs = debugfs_init();

	if (!debugfs) {
		dprintf("Failed to init debugfs\n");
		return -1;
	}

#if defined __QNXTO__ || defined __QNX__
	struct stat st;

	snprintf(debugfs->path, sizeof(debugfs->path), "%s/%s", debugfs->root, fn);

	/* check first if there is already and if not bail out */
	if (stat(debugfs->path, &st) == -1) {
		dprintf("Resource manager not started? Could not found directory %s\n", debugfs->path);
		return -1;
		
	}

	return open(debugfs->path, mode);
#else
	char buf[1024];
	memset(buf, 0, sizeof(char) * 1024);
	snprintf(buf, sizeof(buf), "%s/%s", debugfs->path, fn);
	return open(buf, mode);
#endif
}

FILE *
debugfs_fopen(const char *fn, const char *mode)
{
	struct debugfs_t *debugfs = debugfs_init();

	if (!debugfs) {
		dprintf("Failed to init debugfs\n");
		return NULL;
	}

#if defined __QNXTO__ || defined __QNX__
	struct stat st;

	snprintf(debugfs->path, sizeof(debugfs->path), "%s/%s", debugfs->root, fn);

	/* check first if there. */
	if (stat(debugfs->path, &st) == -1) {
		dprintf("Resource manager not started? Could not found directory %s\n", debugfs->path);
		return NULL;
	}

	return fopen(debugfs->path, mode);
#else
	char buf[1024];
	memset(buf, 0, sizeof(char) * 1024);
	snprintf(buf, sizeof(buf), "%s/%s", debugfs->path, fn);
	return fopen(buf, mode);
#endif
}

void
debugfs_read(const char *fn, char *buf, size_t buf_size)
{
	FILE *file;
	size_t n;

	file = debugfs_fopen(fn, "r");
	assert(file != NULL);

	n = fread(buf, 1, buf_size - 1, file);
	assert(n > 0);
	assert(feof(file));

	buf[n] = '\0';

	fclose(file);
}

void
debugfs_write(char *buf, size_t buf_size, FILE *file)
{
	size_t n;


	n = fwrite(buf, sizeof(char), buf_size, file);
	assert(n > 0);
}

void
debugfs_reopen(FILE *stream, const char *mode)
{
	struct debugfs_t *debugfs = debugfs_init();
	
	assert(debugfs != NULL);
	assert(freopen(debugfs->path, mode, stream) != NULL);
}

void
__debugfs_read(char *buf, size_t buf_size, FILE *file)
{
	size_t n;

	n = fread(buf, 1, buf_size - 1, file);
	assert(n > 0);
	assert(feof(file));

	buf[n] = '\0';
}
