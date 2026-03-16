ifneq ($(PREBUILT_FSL_IMX_GPU),true)
LOCAL_PATH := $(call my-dir)

include $(CLEAR_VARS)

LOCAL_MODULE := libgpuperfcnt

LOCAL_C_INCLUDES += \
  $(TOP)/vendor/nxp-private/libgpuperfcnt/include \
  $(TOP)/vendor/nxp-private/gpu-viv6/driver/hal/inc

LOCAL_CFLAGS += \
  -D__VSI_HAL__ \
  -Wall -Wextra -Werror \
  -Wstrict-prototypes \
  -Wmissing-prototypes \
  -std=c99 \
  -O2 \
  -UNDEBUG

LOCAL_SRC_FILES := \
  src/gpuperfcnt/gpuperfcnt.c \
  src/gpuperfcnt/gpuperfcnt_debugfs.c \
  src/gpuperfcnt/gpuperfcnt_vivante.c \
  src/ddrperfcnt/ddr-perf.c \
  src/vivante/vivante.c \
  src/vivante/vivante_profiler.c

# MALI_GPU: 1 for imx95, 0 for imx8
MALI_GPU ?= 0
ifeq ($(MALI_GPU), 1)
LOCAL_CFLAGS += -DHAVE_GPU_MALI=1
endif

LOCAL_VENDOR_MODULE  := true
LOCAL_MODULE_TAGS    := optional
include $(BUILD_STATIC_LIBRARY)
endif
