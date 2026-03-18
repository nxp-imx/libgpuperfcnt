LOCAL_PATH := $(call my-dir)

ifeq ($(HAVE_FSL_IMX_GPU3D),true)

include $(CLEAR_VARS)

LOCAL_MODULE := libgpuperfcnt

LOCAL_C_INCLUDES += \
  $(LOCAL_PATH)/include \
  $(FSL_PROPRIETARY_PATH)/fsl-proprietary/include/hal/inc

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
ifeq ($(BOARD_SOC_CLASS),IMX8)
MALI_GPU ?= 0
else ifeq ($(BOARD_SOC_CLASS),IMX9)
MALI_GPU ?= 1
endif

ifeq ($(MALI_GPU), 1)
LOCAL_CFLAGS += -DHAVE_GPU_MALI=1
endif

LOCAL_VENDOR_MODULE  := true
LOCAL_MODULE_TAGS    := optional
include $(BUILD_STATIC_LIBRARY)

endif
