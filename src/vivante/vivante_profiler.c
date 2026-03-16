/*
 * Copyright 2017-2022, 2024 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef HAVE_GPU_MALI
#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <assert.h>

#include "gpuperfcnt/gpuperfcnt.h"
#include "gpuperfcnt/gpuperfcnt_log.h"
#include "gpuperfcnt/gpuperfcnt_vivante.h"

#include "vivante/vivante.h"
#include "vivante/vivante_profiler.h"

/* no longer used */
static struct vivante_profiler_counter_info viv_profile_counters_part0[] = {

	/* HW static counters. */
	[VIV_PROF_PART0_GPU_CLOCK] 
		= { "GPU_CLOCK", "GPU clock" },
	[VIV_PROF_PART0_AXI_CLOCK]
		= { "AXI_CLOCK", "AXI clock" },
	[VIV_PROF_PART0_SHADER_CLOCK]
		= { "SHADER_CLOCK", "Shader clock" },

	/* HW vairable counters. */
	[VIV_PROF_PART0_GPU_CLOCK_START]
		= { "GPU_CLOCK_START", "GPU clock start" },
	[VIV_PROF_PART0_GPU_CLOCK_END]
		= { "GPU_CLOCK_END", "GPU clock end" },

	/* HW vairable counters. */
	[VIV_PROF_PART0_GPU_CYCLES_COUNTER]
		= { "GPU_CYCLES_COUNTER",
			"GPU cycles counter" },
	[VIV_PROF_PART0_GPU_TOTAL_CYCLES_COUNTER]
		= { "GPU_TOTAL_CYCLES_COUNTER",
			"GPU total cycles counter" },
	[VIV_PROF_PART0_GPU_IDLE_CYCLES_COUNTER]
		= { "GPU_IDLE_CYCLES_COUNTER",
			"GPU idle cycles counter" },
	[VIV_PROF_PART0_GPU_TOTAL_READ_64_BYTES_PER_FRAME]
		= { "GPU_TOTAL_READ_64_BYTES_PER_FRAME",
			"GPU total read 64 bytes per frame" },
	[VIV_PROF_PART0_GPU_TOTAL_WRITE_64_BYTES_PER_FRAME]
		= { "GPU_TOTAL_WRITE_64_BYTES_PER_FRAME",
			"GPU total write 64 bytes per frame" },

	/* PE */
	[VIV_PROF_PART0_PE_PIXEL_COUNT_KILLED_BY_COLOR_PIPE]
		= { "PE_PIXEL_COUNT_KILLED_BY_COLOR_PIPE",
			"PE pixel count killed by color pipe" },
	[VIV_PROF_PART0_PE_PIXEL_COUNT_KILLED_BY_DEPTH_PIPE]
		= { "PE_PIXEL_COUNT_KILLED_BY_DEPTH_PIPE",
			"PE pixel count killed by depth pipe" },
	[VIV_PROF_PART0_PE_PIXEL_COUNT_DRAWN_BY_COLOR_PIPE]
		= { "PE_PIXEL_COUNT_DRAWN_BY_COLOR_PIPE",
			"PE pixel count drawn by color pipe" },
	[VIV_PROF_PART0_PE_PIXEL_COUNT_DRAWN_BY_DEPTH_PIPE]
		= { "PE_PIXEL_COUNT_DRAWN_BY_DEPTH_PIPE",
			"PE pixel count drawn by depth pipe" },

	/* SH */
	[VIV_PROF_PART0_PS_INST_COUNTER]
		= { "PS_INST_COUNTER",
			"PS instruction counter" },
	[VIV_PROF_PART0_RENDERED_PIXEL_COUNTER]
		= { "RENDERED_PIXEL_COUNTER",
			"Rendered pixel counter" },
	[VIV_PROF_PART0_VS_INST_COUNTER]
		= { "VS_INST_COUNTER",
			"VS instruction counter" },
	[VIV_PROF_PART0_RENDERED_VERTICE_COUNTER]
		= { "RENDERED_VERTICE_COUNTER",
			"Rendered vertice counter" },
	[VIV_PROF_PART0_VTX_BRANCH_INST_COUNTER]
		= { "VTX_BRANCH_INST_COUNTER",
			"VTX branch instruction counter" },
	[VIV_PROF_PART0_VTX_TEXLD_INST_COUNTER]
		= { "VTX_TEXLD_INST_COUNTER",
			"VTX texld instruction counter" },
	[VIV_PROF_PART0_PXL_BRANCH_INST_COUNTER]
		= { "PXL_BRANCH_INST_COUNTER",
			"PXEL branch instruction counter" },
	[VIV_PROF_PART0_PXL_TEXLD_INST_COUNTER]
		= { "PXL_TEXLD_INST_COUNTER",
			"PXL texld instruction counter" },
	[VIV_PROF_PART0_VS_NON_IDLE_STARVE_COUNT]
		= { "VS_NON_IDLE_STARVE_COUNT",
			"VS non-idle starve count" },
	[VIV_PROF_PART0_VS_STARVE_COUNT]
		= { "VS_STARVE_COUNT",
			"VS starve count" },
	[VIV_PROF_PART0_VS_STALL_COUNT]
		= { "VS_STALL_COUNT",
			"VS stall count" },
	[VIV_PROF_PART0_VS_PROCESS_COUNT]
		= { "VS_PROCESS_COUNT",
			"VS process count" },
	[VIV_PROF_PART0_PS_NON_IDLE_STARVE_COUNT]
		= { "PS_NON_IDLE_STARVE_COUNT",
			"PS non-idle starve count" },
	[VIV_PROF_PART0_PS_STARVE_COUNT]
		= { "PS_STARVE_COUNT",
			"PS starve count" },
	[VIV_PROF_PART0_PS_STALL_COUNT]
		= { "PS_STALL_COUNT",
			"PS stall count" },
	[VIV_PROF_PART0_PS_PROCESS_COUNT]
		= { "PS_PROCESS_COUNT",
			"PS process count" },
	[VIV_PROF_PART0_SHADER_CYCLE_COUNT]
		= { "SHADER_CYCLE_COUNT",
			"Shader cycle count" },


	/* PA */
	[VIV_PROF_PART0_PA_INPUT_VTX_COUNTER]
		= { "PA_INPUT_VTX_COUNTER",
			"PA input VTX count" },
	[VIV_PROF_PART0_PA_INPUT_PRIM_COUNTER]
		= { "PA_INPUT_PRIM_COUNTER",
			"PA input prim counter" },
	[VIV_PROF_PART0_PA_OUTPUT_PRIM_COUNTER]
		= { "PA_OUTPUT_PRIM_COUNTER",
			"PA output prim counter" },
	[VIV_PROF_PART0_PA_DEPTH_CLIPPED_COUNTER]
		= { "PA_DEPTH_CLIPPED_COUNTER",
			"PA depth clipped counter" },
	[VIV_PROF_PART0_PA_TRIVIAL_REJECTED_COUNTER]
		= { "PA_TRIVIAL_REJECTED_COUNTER",
			"PA trivial rejected counter" },
	[VIV_PROF_PART0_PA_CULLED_COUNTER]
		= { "PA_CULLED_COUNTER",
			"PA culled counter" },
	[VIV_PROF_PART0_PA_NON_IDLE_STARVE_COUNT]
		= { "PA_NON_IDLE_STARVE_COUNT",
			"PA non-idle starve count" },
	[VIV_PROF_PART0_PA_STARVE_COUNT]
		= { "PA_STARVE_COUNT",
			"PA starve count" },
	[VIV_PROF_PART0_PA_STALL_COUNT]
		= { "PA_STALL_COUNT",
			"PA stall count" },
	[VIV_PROF_PART0_PA_PROCESS_COUNT]
		= { "PA_PROCESS_COUNT",
			"PA process count" },

	/* SE */
	[VIV_PROF_PART0_SE_CULLED_TRIANGLE_COUNT]
		= { "SE_CULLED_TRIANGLE_COUNT",
			"SE culled triangle count" },
	[VIV_PROF_PART0_SE_CULLED_LINES_COUNT]
		= { "SE_CULLED_LINES_COUNT",
			"SE culled lines count" },
	[VIV_PROF_PART0_SE_STARVE_COUNT]
		= { "SE_STARVE_COUNT",
			"SE starve count" },
	[VIV_PROF_PART0_SE_STALL_COUNT]
		= { "SE_STALL_COUNT",
			"SE stall count" },
	[VIV_PROF_PART0_SE_RECEIVE_TRIANGLE_COUNT]
		= { "SE_RECEIVE_TRIANGLE_COUNT",
			"SE receive triangle count" },
	[VIV_PROF_PART0_SE_SEND_TRIANGLE_COUNT]
		= { "SE_SEND_TRIANGLE_COUNT",
			"SE send triangle count" },
	[VIV_PROF_PART0_SE_RECEIVE_LINES_COUNT]
		= { "SE_RECEIVE_LINES_COUNT",
			"SE receive lines count" },
	[VIV_PROF_PART0_SE_SEND_LINES_COUNT]
		= { "SE_SEND_LINES_COUNT",
			"SE send lines count" },
	[VIV_PROF_PART0_SE_PROCESS_COUNT]
		= { "SE_PROCESS_COUNT",
			"SE process count" },
	[VIV_PROF_PART0_SE_NON_IDLE_STARVE_COUNT]
		= { "SE_NON_IDLE_STARVE_COUNT",
			"SE non-idle starve count" },

	/* RA */
	[VIV_PROF_PART0_RA_VALID_PIXEL_COUNT]
		= { "RA_VALID_PIXEL_COUNT",
			"RA valid pixel count" },
	[VIV_PROF_PART0_RA_TOTAL_QUAD_COUNT]
		= { "RA_TOTAL_QUAD_COUNT",
			"RA total quad count" },
	[VIV_PROF_PART0_RA_VALID_QUAD_COUNT_AFTER_EARLY_Z]
		= { "RA_VALID_QUAD_COUNT_AFTER_EARLY_Z",
			"RA valid quad count after early-Z"},
	[VIV_PROF_PART0_RA_TOTAL_PRIMITIVE_COUNT]
		= { "RA_TOTAL_PRIMITIVE_COUNT",
			"RA total primitive count"},
	[VIV_PROF_PART0_RA_PIPE_CACHE_MISS_COUNTER]
		= { "RA_PIPE_CACHE_MISS_COUNTER",
			"RA pipe cache miss counter"},
	[VIV_PROF_PART0_RA_PREFETCH_CACHE_MISS_COUNTER]
		= { "RA_PREFETCH_CACHE_MISS_COUNTER",
			"RA prefech cache miss counter"},
	[VIV_PROF_PART0_RA_EEZ_CULLED_COUNTER]
		= { "RA_EEZ_CULLED_COUNTER",
			"RA EEZ culled counter"},
	[VIV_PROF_PART0_RA_NON_IDLE_STARVE_COUNT]
		= { "RA_NON_IDLE_STARVE_COUNT",
			"RA non-idle starve count"},
	[VIV_PROF_PART0_RA_STARVE_COUNT]
		= { "RA_STARVE_COUNT",
			"RA starve count"},
	[VIV_PROF_PART0_RA_STALL_COUNT]
		= { "RA_STALL_COUNT",
			"RA stall count"},
	[VIV_PROF_PART0_RA_PROCESS_COUNT]
		= { "RA_PROCESS_COUNT",
			"RA process count"},

	/* TX */
	[VIV_PROF_PART0_TX_TOTAL_BILINEAR_REQUESTS]
		= { "TX_TOTAL_BILINEAR_REQUESTS",
			"TX total bilinear requests"},
	[VIV_PROF_PART0_TX_TOTAL_TRILINEAR_REQUESTS]
		= { "TX_TOTAL_TRILINEAR_REQUESTS",
			"TX total trilinear requests" },
	[VIV_PROF_PART0_TX_TOTAL_DISCARDED_TEXTURE_REQUESTS]
		= { "TX_TOTAL_DISCARDED_TEXTURE_REQUESTS",
			"TX total discarded texture requests"},
	[VIV_PROF_PART0_TX_TOTAL_TEXTURE_REQUESTS]
		= { "TX_TOTAL_TEXTURE_REQUESTS",
			"TX total texture requests"},
	[VIV_PROF_PART0_TX_MEM_READ_COUNT]
		= { "TX_MEM_READ_COUNT",
			"TX mem read count"},
	[VIV_PROF_PART0_TX_MEM_READ_IN_8B_COUNT]
		= { "X_MEM_READ_IN_8B_COUNT",
			"X mem read in 8b count"},
	[VIV_PROF_PART0_TX_CACHE_MISS_COUNT]
		= { "TX_CACHE_MISS_COUNT",
			"TX cache miss count"},
	[VIV_PROF_PART0_TX_CACHE_HIT_TEXEL_COUNT]
		= { "TX_CACHE_HIT_TEXEL_COUNT",
			"TX cache hit texel count"},
	[VIV_PROF_PART0_TX_CACHE_MISS_TEXEL_COUNT]
		= { "TX_CACHE_MISS_TEXEL_COUNT",
			"TX cache miss texel count"},
	[VIV_PROF_PART0_TX_NON_IDLE_STARVE_COUNT]
		= { "TX_NON_IDLE_STARVE_COUNT",
			"TX non-idle starve count"},
	[VIV_PROF_PART0_TX_STARVE_COUNT]
		= { "TX_STARVE_COUNT",
			"TX starve count"},
	[VIV_PROF_PART0_TX_STALL_COUNT]
		= { "TX_STALL_COUNT",
			"TX stall count"},
	[VIV_PROF_PART0_TX_PROCESS_COUNT]
		= { "TX_PROCESS_COUNT",
			"TX process count"},

	/* MC */
	[VIV_PROF_PART0_MC_TOTAL_READ_REQ_8B_FROM_PIPELINE]
		= { "MC_TOTAL_READ_REQ_8B_FROM_PIPELINE",
			"MC total read req 8b from pipeline"},
	[VIV_PROF_PART0_MC_TOTAL_READ_REQ_8B_FROM_IP]
		= { "MC_TOTAL_READ_REQ_8B_FROM_IP",
			"MC total read req 8b from IP"},
	[VIV_PROF_PART0_MC_TOTAL_WRITE_REQ_8B_FROM_PIPELINE]
		= { "MC_TOTAL_WRITE_REQ_8B_FROM_PIPELINE",
			"MC total write req 8b from pipeline"},
	[VIV_PROF_PART0_MC_AXI_TOTAL_LATENCY]
		= { "MC_AXI_TOTAL_LATENCY",
			"MC AXI total latency"},
	[VIV_PROF_PART0_MC_AXI_SAMPLE_COUNT]
		= { "MC_AXI_SAMPLE_COUNT",
			"MX AXI sample count"},
	[VIV_PROF_PART0_MC_AXI_MAX_LATENCY]
		= { "MC_AXI_MAX_LATENCY",
			"MX AXI max latency"},
	[VIV_PROF_PART0_MC_AXI_MIN_LATENCY]
		= { "MC_AXI_MIN_LATENCY",
			"MX AXI min latency"},

	/* HI */
	[VIV_PROF_PART0_HI_AXI_CYCLES_READ_REQUEST_STALLED]
		= { "HI_AXI_CYCLES_READ_REQUEST_STALLED",
			"HI AXI cycles read request stalled"},
	[VIV_PROF_PART0_HI_AXI_CYCLES_WRITE_REQUEST_STALLED]
		= { "HI_AXI_CYCLES_WRITE_REQUEST_STALLED",
			"HI AXI cycles write requests stalled"},
	[VIV_PROF_PART0_HI_AXI_CYCLES_WRITE_DATA_STALLED]
		= { "HI_AXI_CYCLES_WRITE_DATA_STALLED",
			"HI AXI cycles write data stalled"},

	/* FE */
	[VIV_PROF_PART0_FE_DRAW_COUNT]
		= { "FE_DRAW_COUNT",
			"FE draw count"},
	[VIV_PROF_PART0_FE_OUT_VERTEX_COUNT]
		= { "FE_OUT_VERTEX_COUNT",
			"FE out vertex count"},
	[VIV_PROF_PART0_FE_STALL_COUNT]
		= { "FE_STALL_COUNT",
			"FE stall count"},
	[VIV_PROF_PART0_FE_STARVE_COUNT]
		= { "FE_STARVE_COUNT",
			"FE starve count"},

};

static struct vivante_profiler_counter_info viv_profile_counters_part1[] = {

	/* 0 */
	[VIV_PROF_PART1_GPU_TOTAL_READ_64_BYTES_PER_FRAME]
		= { "GPU_TOTAL_READ_64_BYTES_PER_FRAME",
			"GPU total read 64 bit" },
	/* 1 */
	[VIV_PROF_PART1_GPU_TOTAL_WRITE_64_BYTES_PER_FRAME]
		= { "GPU_TOTAL_WRITE_64_BYTES_PER_FRAME",
			"GPU total write 64 bit" },

	/* Fragment engine */

	/* 2 */
	[VIV_PROF_PART1_FE_DRAW_COUNT]
		= { "FE_DRAW_COUNT", "FE draw count" },
	/* 3 */
	[VIV_PROF_PART1_FE_OUT_VERTEX_COUNT] =
		{ "FE_OUT_VERTEX_COUNT", "FE out vertex count" },
	/* 4 */
	[VIV_PROF_PART1_FE_CACHE_MISS_COUNT] =
		{ "FE_CACHE_MISS_COUNT", "FE cache miss count" },
	/* 5 */
	[VIV_PROF_PART1_FE_CACHE_LK_COUNT] =
		{ "FE_CACHE_LK_COUNT", "FE cache LK count" },
	[VIV_PROF_PART1_FE_STALL_COUNT]	=
		{ "FE_STALL_COUNT", "FE stall count" },
	[VIV_PROF_PART1_FE_STARVE_COUNT] =
		{ "FE_STARVE_COUNT", "FE starve count" },
	[VIV_PROF_PART1_FE_PROCESS_COUNT] =
		{ "FE_PROCESS_COUNT", "FE process count" },

	/* Pixel engine */
	[VIV_PROF_PART1_PE_0_PIXEL_COUNT_KILLED_BY_COLOR_PIPE]
		= { "PE_0_PIXEL_COUNT_KILLED_BY_COLOR_PIPE",
			"PE0 pixel count killed by color pipe" },
	[VIV_PROF_PART1_PE_0_PIXEL_COUNT_KILLED_BY_DEPTH_PIPE]
		= { "PE_0_PIXEL_COUNT_KILLED_BY_DEPTH_PIPE",
			"PE0 pixel count killed by depth pipe" },
	[VIV_PROF_PART1_PE_0_PIXEL_COUNT_DRAWN_BY_COLOR_PIPE] 
		= { "PE_0_PIXEL_COUNT_DRAWN_BY_COLOR_PIPE",
			"PE0 pixel count drawn by color pipe" },
	[VIV_PROF_PART1_PE_0_PIXEL_COUNT_DRAWN_BY_DEPTH_PIPE] 
		= { "PE_0_PIXEL_COUNT_DRAWN_BY_DEPTH_PIPE",
			"PE0 pixel count drawn by depth pipe" },
	[VIV_PROF_PART1_PE_1_PIXEL_COUNT_KILLED_BY_COLOR_PIPE]
		= { "PE_1_PIXEL_COUNT_KILLED_BY_COLOR_PIPE",
			"PE1 pixel count killed by color pipe" },
	[VIV_PROF_PART1_PE_1_PIXEL_COUNT_KILLED_BY_DEPTH_PIPE]
		= { "PE_1_PIXEL_COUNT_KILLED_BY_DEPTH_PIPE",
			"PE1 pixel count by depth pipe" },
	[VIV_PROF_PART1_PE_1_PIXEL_COUNT_DRAWN_BY_COLOR_PIPE] 
		= { "PE_1_PIXEL_COUNT_DRAWN_BY_COLOR_PIPE",
			"PE1 pixel count drawn by color pipe" },
	[VIV_PROF_PART1_PE_1_PIXEL_COUNT_DRAWN_BY_DEPTH_PIPE]
		= { "PE_1_PIXEL_COUNT_DRAWN_BY_DEPTH_PIPE",
			"PE1 pixel count drawn by depth pipe" },

	/* Shader */
	[VIV_PROF_PART1_SHADER_CYCLE_COUNT]	
		= { "SHADER_CYCLE_COUNT", "Shader cycle count" },
	[VIV_PROF_PART1_VS_SHADER_CYCLE_COUNT]
		= { "VS_SHADER_CYCLE_COUNT", "VS shader cycle count" },
	[VIV_PROF_PART1_PS_SHADER_CYCLE_COUNT]
		= { "PS_SHADER_CYCLE_COUNT", "PS shader cycle count" },
	[VIV_PROF_PART1_PS_INST_COUNTER]
		= { "PS_INST_COUNTER", "PS instruction counter" },
	[VIV_PROF_PART1_PS_RENDERED_PIXEL_COUNTER]
		= { "PS_RENDERED_PIXEL_COUNTER", "PS rendered pixel counter" },
	[VIV_PROF_PART1_VS_INST_COUNTER]
		= { "VS_INST_COUNTER", "VS instruction counter" },
	[VIV_PROF_PART1_VS_RENDERED_VERTICE_COUNTER]
		= { "VS_RENDERED_VERTICE_COUNTER", "VS rendered vertice counter" },
	[VIV_PROF_PART1_VS_BRANCH_INST_COUNTER]	
		= { "VS_BRANCH_INST_COUNTER", "VS branch instruction counter" },
	[VIV_PROF_PART1_VS_TEXLD_INST_COUNTER]
		= { "VS_TEXLD_INST_COUNTER", "VS texld instruction counter" },
	[VIV_PROF_PART1_PS_BRANCH_INST_COUNTER]	
		= { "PS_BRANCH_INST_COUNTER", "PS branch instruction counter" },
	[VIV_PROF_PART1_PS_TEXLD_INST_COUNTER]
		= { "PS_TEXLD_INST_COUNTER", "PS textld instruction counter" },
	[VIV_PROF_PART1_VS_NON_IDLE_STARVE_COUNT]
		= { "VS_NON_IDLE_STARVE_COUNT", "VS non-idle starve counter" },
	[VIV_PROF_PART1_VS_STARVE_COUNT]
		= { "VS_STARVE_COUNT", "VS starve count" },
	[VIV_PROF_PART1_VS_STALL_COUNT]	
		= { "VS_STALL_COUNT", "VS stall count" },
	[VIV_PROF_PART1_VS_PROCESS_COUNT]
		= { "VS_PROCESS_COUNT", "VS process count" },
	[VIV_PROF_PART1_PS_NON_IDLE_STARVE_COUNT]
		= { "PS_NON_IDLE_STARVE_COUNT", "PS non-idle starve count" },
	[VIV_PROF_PART1_PS_STARVE_COUNT]
		= { "PS_STARVE_COUNT", "PS starve count" },
	[VIV_PROF_PART1_PS_STALL_COUNT]
		= { "PS_STALL_COUNT", "PS stall count" },
	[VIV_PROF_PART1_PS_PROCESS_COUNT]
		= { "PS_PROCESS_COUNT", "PS process count" },

	/* Primitive assembly */
	[VIV_PROF_PART1_PA_INPUT_VTX_COUNTER]
		= { "PA_INPUT_VTX_COUNTER", "PA input vtx counter" },
	[VIV_PROF_PART1_PA_INPUT_PRIM_COUNTER]
		= { "PA_INPUT_PRIM_COUNTER", "PA input primitive counter" },
	[VIV_PROF_PART1_PA_OUTPUT_PRIM_COUNTER]
		= { "PA_OUTPUT_PRIM_COUNTER", "PA output primitive counter" },
	[VIV_PROF_PART1_PA_DEPTH_CLIPPED_COUNTER]
		= { "PA_DEPTH_CLIPPED_COUNTER", "PA depth clipped counter" },
	[VIV_PROF_PART1_PA_TRIVIAL_REJECTED_COUNTER]
		= { "PA_TRIVIAL_REJECTED_COUNTER", "PA trivial rejected counter" },
	[VIV_PROF_PART1_PA_CULLED_PRIM_COUNTER]
		= { "PA_CULLED_PRIM_COUNTER", "PA culled primitive counter" },
	[VIV_PROF_PART1_PA_DROPED_PRIM_COUNTER]
		= { "PA_DROPED_PRIM_COUNTER", "PA droppped primitive counter" },
	[VIV_PROF_PART1_PA_FRUSTUM_CLIPPED_PRIM_COUNTER]
		= { "PA_FRUSTUM_CLIPPED_PRIM_COUNTER", "PA frustum clipped primitive counter" },
	[VIV_PROF_PART1_PA_FRUSTUM_CLIPDROPED_PRIM_COUNTER]
		= { "PA_FRUSTUM_CLIPDROPED_PRIM_COUNTER", "PA frustum clipped droped primitive counter" },
	[VIV_PROF_PART1_PA_NON_IDLE_STARVE_COUNT]
		= { "PA_NON_IDLE_STARVE_COUNT", "PA non-idle starve counter" },
	[VIV_PROF_PART1_PA_STARVE_COUNT]
		= { "PA_STARVE_COUNT", "PA starve count" },
	[VIV_PROF_PART1_PA_STALL_COUNT]	
		= { "PA_STALL_COUNT", "PA stall count" },
	[VIV_PROF_PART1_PA_PROCESS_COUNT]
		= { "PA_PROCESS_COUNT", "PA process count" },

	/* Setup */
	[VIV_PROF_PART1_SE_CULLED_TRIANGLE_COUNT]
		= { "SE_CULLED_TRIANGLE_COUNT", "SE culled triangle count" },
	[VIV_PROF_PART1_SE_CULLED_LINES_COUNT]
		= { "SE_CULLED_LINES_COUNT", "SE culled lines count" },
	[VIV_PROF_PART1_SE_CLIPPED_TRIANGLE_COUNT]
		= { "SE_CLIPPED_TRIANGLE_COUNT", "SE clipped triangle count" },
	[VIV_PROF_PART1_SE_CLIPPED_LINE_COUNT]
		= { "SE_CLIPPED_LINE_COUNT", "SE clipped line count" },
	[VIV_PROF_PART1_SE_STARVE_COUNT]
		= { "SE_STARVE_COUNT", "SE starve count" },
	[VIV_PROF_PART1_SE_STALL_COUNT]
		= { "SE_STALL_COUNT", "SE stall count" },
	[VIV_PROF_PART1_SE_RECEIVE_TRIANGLE_COUNT]
		= { "SE_RECEIVE_TRIANGLE_COUNT", "SE receive triangle count" },
	[VIV_PROF_PART1_SE_SEND_TRIANGLE_COUNT]
		= { "SE_SEND_TRIANGLE_COUNT", "SE send triangle count" },
	[VIV_PROF_PART1_SE_RECEIVE_LINES_COUNT]
		= { "SE_RECEIVE_LINES_COUNT", "SE receive line count" },
	[VIV_PROF_PART1_SE_SEND_LINES_COUNT]
		= { "SE_SEND_LINES_COUNT", "SE send lines count" },
	[VIV_PROF_PART1_SE_PROCESS_COUNT]
		= { "SE_PROCESS_COUNT", "SE process count" },
	[VIV_PROF_PART1_SE_TRIVIAL_REJECTED_LINE_COUNT]
		= { "SE_TRIVIAL_REJECTED_LINE_COUNT", "SE trivial rejected line count" },
	[VIV_PROF_PART1_SE_NON_IDLE_STARVE_COUNT]
		= { "SE_NON_IDLE_STARVE_COUNT", "SE non-idle starve count" },

	/* Rasterization */
	[VIV_PROF_PART1_RA_INPUT_PRIM_COUNT]
		= { "RA_INPUT_PRIM_COUNT", "RA input primitive count" },
	[VIV_PROF_PART1_RA_TOTAL_QUAD_COUNT]
		= { "RA_TOTAL_QUAD_COUNT", "RA total quad count" },
	[VIV_PROF_PART1_RA_VALID_QUAD_COUNT_AFTER_EARLY_Z]
		= { "RA_VALID_QUAD_COUNT_AFTER_EARLY_Z", "RA valid quad count after early Z" },
	[VIV_PROF_PART1_RA_VALID_PIXEL_COUNT_TO_RENDER]
		= { "RA_VALID_PIXEL_COUNT_TO_RENDER", "RA valid pixel count to render" },
	[VIV_PROF_PART1_RA_OUTPUT_VALID_QUAD_COUNT]
		= { "RA_OUTPUT_VALID_QUAD_COUNT", "RA output valid quad count" },
	[VIV_PROF_PART1_RA_OUTPUT_VALID_PIXEL_COUNT]
		= { "RA_OUTPUT_VALID_PIXEL_COUNT", "RA output valid pixel count" },
	[VIV_PROF_PART1_RA_PIPE_CACHE_MISS_COUNTER]
		= { "RA_PIPE_CACHE_MISS_COUNTER", "RA pipe cache miss counter" },
	[VIV_PROF_PART1_RA_PIPE_HZ_CACHE_MISS_COUNTER]
		= { "RA_PIPE_HZ_CACHE_MISS_COUNTER", "RA pipe HZ cache miss counter" },
	[VIV_PROF_PART1_RA_PREFETCH_CACHE_MISS_COUNTER]
		= { "RA_PREFETCH_CACHE_MISS_COUNTER", "RA prefetch cache miss counter" },
	[VIV_PROF_PART1_RA_PREFETCH_HZ_CACHE_MISS_COUNTER]
		= { "RA_PREFETCH_HZ_CACHE_MISS_COUNTER", "RA prefetch HZ cache miss counter" },
	[VIV_PROF_PART1_RA_EEZ_CULLED_COUNTER]
		= { "RA_EEZ_CULLED_COUNTER", "RA EEZ culled counter" },
	[VIV_PROF_PART1_RA_NON_IDLE_STARVE_COUNT]
		= { "RA_NON_IDLE_STARVE_COUNT", "RA non-idle starve count" },
	[VIV_PROF_PART1_RA_STARVE_COUNT]
		= { "RA_STARVE_COUNT", "RA starve count" },
	[VIV_PROF_PART1_RA_STALL_COUNT]
		= { "RA_STALL_COUNT", "RA stall count" },
	[VIV_PROF_PART1_RA_PROCESS_COUNT]
		= { "RA_PROCESS_COUNT", "RA process count" },

	/* Texturing */
	[VIV_PROF_PART1_TX_TOTAL_BILINEAR_REQUESTS]	
		= { "TX_TOTAL_BILINEAR_REQUESTS", "TX total bilinear requests" },
	[VIV_PROF_PART1_TX_TOTAL_TRILINEAR_REQUESTS]
		= { "TX_TOTAL_TRILINEAR_REQUESTS", "TX total triliniar requests" },
	[VIV_PROF_PART1_TX_TOTAL_DISCARDED_TEXTURE_REQUESTS]
		= { "TX_TOTAL_DISCARDED_TEXTURE_REQUESTS", "TX total discarded texture requests" },
	[VIV_PROF_PART1_TX_TOTAL_TEXTURE_REQUESTS]
		= { "TX_TOTAL_TEXTURE_REQUESTS", "TX total texture requests" },
	[VIV_PROF_PART1_TX_MC0_MISS_COUNT]
		= { "TX_MC0_MISS_COUNT", "TX MC0 miss count" },
	[VIV_PROF_PART1_TX_MC0_REQUEST_BYTE_COUNT]
		= { "TX_MC0_REQUEST_BYTE_COUNT", "TX MC0 request byte count" },
	[VIV_PROF_PART1_TX_MC1_MISS_COUNT]
		= { "TX_MC1_MISS_COUNT", "TX MC1 miss count" },
	[VIV_PROF_PART1_TX_MC1_REQUEST_BYTE_COUNT]
		= { "TX_MC1_REQUEST_BYTE_COUNT", "TX MC1 request byte count" },
	[VIV_PROF_PART1_TX_NON_IDLE_STARVE_COUNT]
		= { "TX_NON_IDLE_STARVE_COUNT", "TX non-idle starve count" },
	[VIV_PROF_PART1_TX_STARVE_COUNT]
		= { "TX_STARVE_COUNT", "TX starve count" },
	[VIV_PROF_PART1_TX_STALL_COUNT]	
		= { "TX_STALL_COUNT", "TX stall count" },
	[VIV_PROF_PART1_TX_PROCESS_COUNT]
		= { "TX_PROCESS_COUNT", "TX process count" },
};

static struct vivante_profiler_counter_info viv_profile_counters_part2[] = {

	/* MMC */
	[VIV_PROF_PART2_MCC_TOTAL_READ_REQ_8B_FROM_COLORPIPE]
		= { "MCC_TOTAL_READ_REQ_8B_FROM_COLORPIPE",
			"MMC total read req 8b from color pipe" },
	[VIV_PROF_PART2_MCC_TOTAL_READ_REQ_8B_SENTOUT_FROM_COLORPIPE]
		= { "MCC_TOTAL_READ_REQ_8B_SENTOUT_FROM_COLORPIPE",
			"MMC total read req 8b sent out from colorpipe" },
	[VIV_PROF_PART2_MCC_TOTAL_WRITE_REQ_8B_FROM_COLORPIPE]
		= { "MCC_TOTAL_WRITE_REQ_8B_FROM_COLORPIPE",
			"MMC total write req 8b from colorpipe" },
	[VIV_PROF_PART2_MCC_TOTAL_READ_REQ_SENTOUT_FROM_COLORPIPE]
		= { "MCC_TOTAL_READ_REQ_SENTOUT_FROM_COLORPIPE",
			"MMC total read req sentout from colorpipe" },
	[VIV_PROF_PART2_MCC_TOTAL_WRITE_REQ_FROM_COLORPIPE]
		= { "MCC_TOTAL_WRITE_REQ_FROM_COLORPIPE",
			"MMC total write req from color pipe" },
	[VIV_PROF_PART2_MCC_TOTAL_READ_REQ_8B_FROM_DEPTHPIPE]
		= { "MCC_TOTAL_READ_REQ_8B_FROM_DEPTHPIPE",
			"MMC total read req 8b from depth pipe" },
	[VIV_PROF_PART2_MCC_TOTAL_READ_REQ_8B_SENTOUT_FROM_DEPTHPIPE]
		= { "MCC_TOTAL_READ_REQ_8B_SENTOUT_FROM_DEPTHPIPE",
			"MMC total read req 8b sent out from depth pipe" },
	[VIV_PROF_PART2_MCC_TOTAL_WRITE_REQ_8B_FROM_DEPTHPIPE]
		= { "MCC_TOTAL_WRITE_REQ_8B_FROM_DEPTHPIPE",
			"MMC total write req 8b from depth pipe" },

	/* MMC total */
	[VIV_PROF_PART2_MCC_TOTAL_READ_REQ_SENTOUT_FROM_DEPTHPIPE]
		= { "MCC_TOTAL_READ_REQ_SENTOUT_FROM_DEPTHPIPE",
			"MMC total read req sent out from depth pipe" },
	[VIV_PROF_PART2_MCC_TOTAL_WRITE_REQ_FROM_DEPTHPIPE]
		= { "MCC_TOTAL_WRITE_REQ_FROM_DEPTHPIPE",
			"MMC total write req from depth pipe" },
	[VIV_PROF_PART2_MCC_TOTAL_READ_REQ_8B_FROM_OTHERS]
		= { "MCC_TOTAL_READ_REQ_8B_FROM_OTHERS",
			"MMC total read req 8b from others" },
	[VIV_PROF_PART2_MCC_TOTAL_WRITE_REQ_8B_FROM_OTHERS]
		= { "MCC_TOTAL_WRITE_REQ_8B_FROM_OTHERS",
			"MMC total write req 8b from others" },
	[VIV_PROF_PART2_MCC_TOTAL_READ_REQ_FROM_OTHERS]
		= { "MCC_TOTAL_READ_REQ_FROM_OTHERS",
			"MMC total read req from others" },
	[VIV_PROF_PART2_MCC_TOTAL_WRITE_REQ_FROM_OTHERS]
		= { "MCC_TOTAL_WRITE_REQ_FROM_OTHERS",
			"MMC total write req from others" },

	/* MMC AXI */
	[VIV_PROF_PART2_MCC_AXI_TOTAL_LATENCY]
		= { "MCC_AXI_TOTAL_LATENCY",
			"MMC AXI total latency" },
	[VIV_PROF_PART2_MCC_AXI_SAMPLE_COUNT]
		= { "MCC_AXI_SAMPLE_COUNT",
			"MMC AXI sample count" },
	[VIV_PROF_PART2_MCC_AXI_MAX_LATENCY]
		= { "MCC_AXI_MAX_LATENCY",
			"MMC AXI max latency" },
	[VIV_PROF_PART2_MCC_AXI_MIN_LATENCY]
		= { "MCC_AXI_MIN_LATENCY",
			"MMC AXI min latency" },

	/* MCZ */
	[VIV_PROF_PART2_MCZ_TOTAL_READ_REQ_8B_FROM_COLORPIPE]
		= { "MCZ_TOTAL_READ_REQ_8B_FROM_COLORPIPE",
			"MCZ total read req from 8b from color pipe" },
	[VIV_PROF_PART2_MCZ_TOTAL_READ_REQ_8B_SENTOUT_FROM_COLORPIPE]
		= { "MCZ_TOTAL_READ_REQ_8B_SENTOUT_FROM_COLORPIPE",
			"MCZ total read req 8b sent out from color pipe" },
	[VIV_PROF_PART2_MCZ_TOTAL_WRITE_REQ_8B_FROM_COLORPIPE]
		= { "MCZ_TOTAL_WRITE_REQ_8B_FROM_COLORPIPE",
			"MCZ total write req 8b from color pipe" },
	[VIV_PROF_PART2_MCZ_TOTAL_READ_REQ_SENTOUT_FROM_COLORPIPE]
		= { "MCZ_TOTAL_READ_REQ_SENTOUT_FROM_COLORPIPE",
			"MCZ total read req sent out from color pipe" },
	[VIV_PROF_PART2_MCZ_TOTAL_WRITE_REQ_FROM_COLORPIPE]
		= { "MCZ_TOTAL_WRITE_REQ_FROM_COLORPIPE",
			"MCZ total write req from color pipe" },
	[VIV_PROF_PART2_MCZ_TOTAL_READ_REQ_8B_FROM_DEPTHPIPE]
		= { "MCZ_TOTAL_READ_REQ_8B_FROM_DEPTHPIPE",
			"MCZ total read req 8b from depth pipe" },
	[VIV_PROF_PART2_MCZ_TOTAL_READ_REQ_8B_SENTOUT_FROM_DEPTHPIPE]
		= { "MCZ_TOTAL_READ_REQ_8B_SENTOUT_FROM_DEPTHPIPE",
			"MCZ total read req 8b sent out from depth pipe" },
	[VIV_PROF_PART2_MCZ_TOTAL_WRITE_REQ_8B_FROM_DEPTHPIPE]
		= { "MCZ_TOTAL_WRITE_REQ_8B_FROM_DEPTHPIPE",
			"MCZ total write req 8b from depth pipe" },
	[VIV_PROF_PART2_MCZ_TOTAL_READ_REQ_SENTOUT_FROM_DEPTHPIPE]
		= { "MCZ_TOTAL_READ_REQ_SENTOUT_FROM_DEPTHPIPE",
			"MCZ total read req sent out from depth pipe" },
	[VIV_PROF_PART2_MCZ_TOTAL_WRITE_REQ_FROM_DEPTHPIPE]
		= { "MCZ_TOTAL_WRITE_REQ_FROM_DEPTHPIPE",
			"MCZ total write req from depth pipe" },
	[VIV_PROF_PART2_MCZ_TOTAL_READ_REQ_8B_FROM_OTHERS]
		= { "MCZ_TOTAL_READ_REQ_8B_FROM_OTHERS",
			"MCZ total read req 8b from others" },
	[VIV_PROF_PART2_MCZ_TOTAL_WRITE_REQ_8B_FROM_OTHERS]
		= { "MCZ_TOTAL_WRITE_REQ_8B_FROM_OTHERS",
			"MCZ total write req 8b from others" },
	[VIV_PROF_PART2_MCZ_TOTAL_READ_REQ_FROM_OTHERS]
		= { "MCZ_TOTAL_READ_REQ_FROM_OTHERS",
			"MCZ total read req from others" },
	[VIV_PROF_PART2_MCZ_TOTAL_WRITE_REQ_FROM_OTHERS]
		= { "MCZ_TOTAL_WRITE_REQ_FROM_OTHERS",
			"MCZ total write req from others" },
	[VIV_PROF_PART2_MCZ_AXI_TOTAL_LATENCY]
		= { "MCZ_AXI_TOTAL_LATENCY",
			"MCZ AXI total latency" },
	[VIV_PROF_PART2_MCZ_AXI_SAMPLE_COUNT]
		= { "MCZ_AXI_SAMPLE_COUNT",
			"MCZ AXI sample count" },
	[VIV_PROF_PART2_MCZ_AXI_MAX_LATENCY]
		= { "MCZ_AXI_MAX_LATENCY",
			"MCZ AXI max latency" },
	[VIV_PROF_PART2_MCZ_AXI_MIN_LATENCY]
		= { "MCZ_AXI_MIN_LATENCY",
			"MCZ AXI min latency" },

	/* HI0 */

	[VIV_PROF_PART2_HI0_TOTAL_READ_8B_COUNT]
		= { "HI0_TOTAL_READ_8B_COUNT",
			"HI0 total read 8b count" },
	[VIV_PROF_PART2_HI0_TOTAL_WRITE_8B_COUNT]
		= { "HI0_TOTAL_WRITE_8B_COUNT",
			"HI0 total write 8b count" },
	[VIV_PROF_PART2_HI0_TOTAL_READ_REQUEST_COUNT]
		= { "HI0_TOTAL_READ_REQUEST_COUNT",
			"HI0 total read request count" },
	[VIV_PROF_PART2_HI0_TOTAL_WRITE_REQUEST_COUNT]
		= { "HI0_TOTAL_WRITE_REQUEST_COUNT",
			"HI0 total write request count" },
	[VIV_PROF_PART2_HI0_AXI_CYCLES_READ_REQUEST_STALLED]
		= { "HI0_AXI_CYCLES_READ_REQUEST_STALLED",
			"HI0 AXI cycles read request stalled" },
	[VIV_PROF_PART2_HI0_AXI_CYCLES_WRITE_REQUEST_STALLED]
		= { "HI0_AXI_CYCLES_WRITE_REQUEST_STALLED",
			"HI0 AXI cycles write request stalled" },
	[VIV_PROF_PART2_HI0_AXI_CYCLES_WRITE_DATA_STALLED]
		= { "HI0_AXI_CYCLES_WRITE_DATA_STALLED",
			"HI0 AXI cycles write data stalled" },

	/* HI1 */
	[VIV_PROF_PART2_HI1_TOTAL_READ_8B_COUNT]
		= { "HI1_TOTAL_READ_8B_COUNT",
			"HI1 total read 8b count" },
	[VIV_PROF_PART2_HI1_TOTAL_WRITE_8B_COUNT]
		= { "HI1_TOTAL_WRITE_8B_COUNT",
			"HI1 total write 8b count" },
	[VIV_PROF_PART2_HI1_TOTAL_READ_REQUEST_COUNT]
		= { "HI1_TOTAL_READ_REQUEST_COUNT",
			"HI1 total read request count" },
	[VIV_PROF_PART2_HI1_TOTAL_WRITE_REQUEST_COUNT]
		= { "HI1_TOTAL_WRITE_REQUEST_COUNT",
			"HI1 total write request count" },
	[VIV_PROF_PART2_HI1_AXI_CYCLES_READ_REQUEST_STALLED]
		= { "HI1_AXI_CYCLES_READ_REQUEST_STALLED",
			"HI1 AXI cycles read request stalled" },
	[VIV_PROF_PART2_HI1_AXI_CYCLES_WRITE_REQUEST_STALLED]
		= { "HI1_AXI_CYCLES_WRITE_REQUEST_STALLED",
			"HI1 AXI cycles write request stalled" },
	[VIV_PROF_PART2_HI1_AXI_CYCLES_WRITE_DATA_STALLED]
		= { "HI1_AXI_CYCLES_WRITE_DATA_STALLED",
			"HI1 AXI cycles write data stalled" },

	/* HI Total */
	[VIV_PROF_PART2_HI_TOTAL_CYCLE_COUNT]
		= { "HI_TOTAL_CYCLE_COUNT",
			"HI total cycle count" },
	[VIV_PROF_PART2_HI_TOTAL_IDLE_CYCLE_COUNT]
		= { "HI_TOTAL_IDLE_CYCLE_COUNT",
			"HI total idle cycle count" },
	[VIV_PROF_PART2_HI_TOTAL_READ_8B_COUNT]
		= { "HI_TOTAL_READ_8B_COUNT",
			"HI total read 8b count" },
	[VIV_PROF_PART2_HI_TOTAL_WRITE_8B_COUNT]
		= { "HI_TOTAL_WRITE_8B_COUNT",
			"HI total write 8b count" },

	/* L2 */
	[VIV_PROF_PART2_L2_TOTAL_AXI0_READ_REQUEST_COUNT]
		= { "L2_TOTAL_AXI0_READ_REQUEST_COUNT",
			"L2 total AXI0 read request count" },
	[VIV_PROF_PART2_L2_TOTAL_AXI1_READ_REQUEST_COUNT]
		= { "L2_TOTAL_AXI1_READ_REQUEST_COUNT",
			"L2 total AXI1 read request count" },
	[VIV_PROF_PART2_L2_TOTAL_AXI0_WRITE_REQUEST_COUNT]
		= { "L2_TOTAL_AXI0_WRITE_REQUEST_COUNT",
			"L2 total AXI0 write request count" },
	[VIV_PROF_PART2_L2_TOTAL_AXI1_WRITE_REQUEST_COUNT]
		= { "L2_TOTAL_AXI1_WRITE_REQUEST_COUNT",
			"L2 total AXI1 write request count" },

	[VIV_PROF_PART2_L2_TOTAL_READ_TRANSACTIONS_REQUEST_BY_AXI0]
		= { "L2_TOTAL_READ_TRANSACTIONS_REQUEST_BY_AXI0",
			"L2 total read transactions request by AXI0" },
	[VIV_PROF_PART2_L2_TOTAL_READ_TRANSACTIONS_REQUEST_BY_AXI1]
		= { "L2_TOTAL_READ_TRANSACTIONS_REQUEST_BY_AXI1",
			"L2 total read transactions request by AXI1" },
	[VIV_PROF_PART2_L2_TOTAL_WRITE_TRANSACTIONS_REQUEST_BY_AXI0]
		= { "L2_TOTAL_WRITE_TRANSACTIONS_REQUEST_BY_AXI0",
			"L2 total write transactions request by AX0" },
	[VIV_PROF_PART2_L2_TOTAL_WRITE_TRANSACTIONS_REQUEST_BY_AXI1]
		= { "L2_TOTAL_WRITE_TRANSACTIONS_REQUEST_BY_AXI1",
			"L2 total write transactions request by AXI1" },

	[VIV_PROF_PART2_L2_AXI0_MINMAX_LATENCY]
		= { "L2_AXI0_MINMAX_LATENCY",
			"L2 AX0 min-max latency" },
	[VIV_PROF_PART2_L2_AXI0_MIN_LATENCY]
		= { "L2_AXI0_MIN_LATENCY",
			"L2 AXI0 min latency" },
	[VIV_PROF_PART2_L2_AXI0_MAX_LATENCY]
		= { "L2_AXI0_MAX_LATENCY",
			"L2 AXI0 max lantecy" },
	[VIV_PROF_PART2_L2_AXI0_TOTAL_LATENCY]
		= { "L2_AXI0_TOTAL_LATENCY",
			"L2 AXI0 total latency" },
	[VIV_PROF_PART2_L2_AXI0_TOTAL_REQUEST_COUNT]
		= { "L2_AXI0_TOTAL_REQUEST_COUNT",
			"L2 AX0 total request count" },
	[VIV_PROF_PART2_L2_AXI1_MINMAX_LATENCY]
		= { "L2_AXI1_MINMAX_LATENCY",
			"L2 AX1 min-max latency" },
	[VIV_PROF_PART2_L2_AXI1_MIN_LATENCY]
		= { "L2_AXI1_MIN_LATENCY",
			"L2 AXI1 min latency" },
	[VIV_PROF_PART2_L2_AXI1_MAX_LATENCY]
		= { "L2_AXI1_MAX_LATENCY",
			"L2 AXI1 max latency" },
	[VIV_PROF_PART2_L2_AXI1_TOTAL_LATENCY]
		= { "L2_AXI1_TOTAL_LATENCY",
			"L2 AXI1 total latency" },
	[VIV_PROF_PART2_L2_AXI1_TOTAL_REQUEST_COUNT]
		= { "L2_AXI1_TOTAL_REQUEST_COUNT",
			"L2 AXI1 total request count" },
};

uint32_t
vivante_profiler_get_num_counters(enum vivante_profiler_type_counter type)
{
	switch (type) {
	case VIV_PROF_COUNTER_PART0:
		return VIV_PROF_PART0_NUM_COUNTERS;
	case VIV_PROF_COUNTER_PART1:
		return VIV_PROF_PART1_NUM_COUNTERS;
	case VIV_PROF_COUNTER_PART2:
		return VIV_PROF_PART2_NUM_COUNTERS;
	default:
		break;
	}

	return 0;
}

/**
 *
 */
struct vivante_profiler_counter_info *
vivante_profiler_get_counter_info(enum vivante_profiler_type_counter type, uint32_t id)
{

	switch (type) {
	case VIV_PROF_COUNTER_PART0:
		if (id >= VIV_PROF_PART0_NUM_COUNTERS)
			return NULL;
		else
			return &viv_profile_counters_part0[id];
		break;
	case VIV_PROF_COUNTER_PART1:
		if (id >= VIV_PROF_PART1_NUM_COUNTERS)
			return NULL;
		else
			return &viv_profile_counters_part1[id];
		break;
	case VIV_PROF_COUNTER_PART2:
		if (id >= VIV_PROF_PART2_NUM_COUNTERS)
			return NULL;
		else
			return &viv_profile_counters_part2[id];
		break;
	}
	return NULL;
}

static int
__vivante_profiler_read_counters_3d_part(enum vivante_profiler_type_counter type,
					 struct vivante_conn *conn, 
					 struct vivante_profiler_counter *out)
{
	int err;
#if (gcvVERSION_MAJOR==6)&&(gcvVERSION_MINOR>=4)
  struct _gcsHAL_PROFILER_INTERFACE  id = {};
#else
  struct _gcsHAL_INTERFACE id = {};
#endif

	switch (type) {
#if (gcvVERSION_MAJOR==6)&&(gcvVERSION_MINOR<=2)&&(gcvVERSION_PATCH<4)
	case VIV_PROF_COUNTER_PART0:
		id.command = gcvHAL_READ_ALL_PROFILE_REGISTERS;
		if (conn->context) {
			id.u.RegisterProfileData.context = conn->context;
		} else if (conn->our_context) {
			id.u.RegisterProfileData.context = conn->our_context;
		} else {
			fprintf(stderr, "Aborting due to invalid ctx\n");
			abort();
		}

		err = vivante_ioctl(conn, &id);
		if (err < 0)
			return err;

		out->old_counters = id.u.RegisterProfileData.counters;
		break;
#endif
	case VIV_PROF_COUNTER_PART1:
#if (gcvVERSION_MAJOR==6)&&(gcvVERSION_MINOR<=2)&&(gcvVERSION_PATCH<4)
		id.command = gcvHAL_READ_ALL_PROFILE_NEW_REGISTERS_PART1;
#else
		id.command = gcvHAL_READ_ALL_PROFILE_REGISTERS_PART1;
#endif
		if (conn->context) {
#if (gcvVERSION_MAJOR==6)&&(gcvVERSION_MINOR<=2)&&(gcvVERSION_PATCH<4)
			id.u.RegisterProfileNewData_part1.context = conn->context;
#else
			id.u.RegisterProfileData_part1.context = conn->context;
#endif
		} else if (conn->our_context) {
#if (gcvVERSION_MAJOR==6)&&(gcvVERSION_MINOR<=2)&&(gcvVERSION_PATCH<4)
			id.u.RegisterProfileNewData_part1.context = conn->our_context;
#else
			id.u.RegisterProfileData_part1.context = conn->our_context;
#endif
		} else {
			/* should never get here */
			fprintf(stderr, "Aborting due to invalid ctx\n");
			abort();
		}
#if (gcvVERSION_MAJOR==6)&&(gcvVERSION_MINOR>=4)
   err = vivante_profile_ioctl(conn, &id);
#else
   err = vivante_ioctl(conn, &id);
#endif
		if (err < 0) {
			return err;
		}
#if (gcvVERSION_MAJOR==6)&&(gcvVERSION_MINOR<=2)&&(gcvVERSION_PATCH<4)
		out->counters.counters_part1 = id.u.RegisterProfileNewData_part1.newCounters;
#else
		out->counters.counters_part1 = id.u.RegisterProfileData_part1.Counters;
#endif
		break;
	case VIV_PROF_COUNTER_PART2:
#if (gcvVERSION_MAJOR==6)&&(gcvVERSION_MINOR<=2)&&(gcvVERSION_PATCH<4)
		id.command = gcvHAL_READ_ALL_PROFILE_NEW_REGISTERS_PART2;
#else
		id.command = gcvHAL_READ_ALL_PROFILE_REGISTERS_PART2;
#endif

		if (conn->context) {
#if (gcvVERSION_MAJOR==6)&&(gcvVERSION_MINOR<=2)&&(gcvVERSION_PATCH<4)
			id.u.RegisterProfileNewData_part2.context = conn->context;
#else
			id.u.RegisterProfileData_part2.context = conn->context;
#endif
		} else if (conn->our_context) {
#if (gcvVERSION_MAJOR==6)&&(gcvVERSION_MINOR<=2)&&(gcvVERSION_PATCH<4)
			id.u.RegisterProfileNewData_part2.context = conn->our_context;
#else
			id.u.RegisterProfileData_part2.context = conn->our_context;
#endif
		} else {
			/* should never get here */
			fprintf(stderr, "Aborting due to invalid ctx\n");
			abort();
		}
#if (gcvVERSION_MAJOR==6)&&(gcvVERSION_MINOR>=4)
    err = vivante_profile_ioctl(conn, &id);
#else
		err = vivante_ioctl(conn, &id);
#endif
		if (err < 0) {
			return err;
		}
#if (gcvVERSION_MAJOR==6)&&(gcvVERSION_MINOR<=2)&&(gcvVERSION_PATCH<4)
		out->counters.counters_part2 = id.u.RegisterProfileNewData_part2.newCounters;
#else
		out->counters.counters_part2 = id.u.RegisterProfileData_part2.Counters;
#endif

		break;
	default:
		dprintf("Invalid type given!\n");
		return -1;
		break;
	}

	return 0;
}

static int
__vivante_profiler_read_counters_3d_new(struct vivante_conn *conn, 
					struct vivante_profiler_counter *out)
{

#if (gcvVERSION_MAJOR==6)&&(gcvVERSION_MINOR<=2)&&(gcvVERSION_PATCH<4)
	if (__vivante_profiler_read_counters_3d_part(VIV_PROF_COUNTER_PART0, conn, out) < 0)
		return -1;
#endif

	if (__vivante_profiler_read_counters_3d_part(VIV_PROF_COUNTER_PART1, conn, out) < 0)
		return -1;

	if (__vivante_profiler_read_counters_3d_part(VIV_PROF_COUNTER_PART2, conn, out) < 0)
		return -1;

	return 0;
}

int
vivante_profiler_read_counters_3d_new_part(struct vivante_conn *conn,
					   enum vivante_profiler_type_counter type,
					   uint32_t *out)
{
	int err;

	struct vivante_profiler_counter g_profile = {};

	assert(type == VIV_PROF_COUNTER_PART0 ||
	       type == VIV_PROF_COUNTER_PART1 ||
	       type == VIV_PROF_COUNTER_PART2);

	err = __vivante_profiler_read_counters_3d_part(type, conn, &g_profile);
	if (err < 0) {
		dprintf("__vivante_profiler_read_counters_3d_part() failed!\n");
		return -1;
	}

#if (gcvVERSION_MAJOR==6)&&(gcvVERSION_MINOR<=2)&&(gcvVERSION_PATCH<4)
	if (type == VIV_PROF_COUNTER_PART0) {

		out[VIV_PROF_PART0_GPU_CLOCK]
			= g_profile.old_counters.gpuClock;
		out[VIV_PROF_PART0_AXI_CLOCK]
			= g_profile.old_counters.axiClock;
		out[VIV_PROF_PART0_SHADER_CLOCK]
			= g_profile.old_counters.shaderClock;

		out[VIV_PROF_PART0_GPU_CLOCK_START]
			= g_profile.old_counters.gpuClockStart;
		out[VIV_PROF_PART0_GPU_CLOCK_END]
			= g_profile.old_counters.gpuClockEnd;

		out[VIV_PROF_PART0_GPU_CYCLES_COUNTER]
			= g_profile.old_counters.gpuCyclesCounter;
		out[VIV_PROF_PART0_GPU_TOTAL_CYCLES_COUNTER]
			= g_profile.old_counters.gpuTotalCyclesCounter;
		out[VIV_PROF_PART0_GPU_IDLE_CYCLES_COUNTER]
			= g_profile.old_counters.gpuIdleCyclesCounter;
		out[VIV_PROF_PART0_GPU_TOTAL_READ_64_BYTES_PER_FRAME]
			= g_profile.old_counters.gpuTotalRead64BytesPerFrame;
		out[VIV_PROF_PART0_GPU_TOTAL_WRITE_64_BYTES_PER_FRAME]
			= g_profile.old_counters.gpuTotalWrite64BytesPerFrame;

		out[VIV_PROF_PART0_PE_PIXEL_COUNT_KILLED_BY_COLOR_PIPE]
			= g_profile.old_counters.pe_pixel_count_killed_by_color_pipe;
		out[VIV_PROF_PART0_PE_PIXEL_COUNT_KILLED_BY_DEPTH_PIPE]
			= g_profile.old_counters.pe_pixel_count_killed_by_depth_pipe;
		out[VIV_PROF_PART0_PE_PIXEL_COUNT_DRAWN_BY_COLOR_PIPE]
			= g_profile.old_counters.pe_pixel_count_drawn_by_color_pipe;
		out[VIV_PROF_PART0_PE_PIXEL_COUNT_DRAWN_BY_DEPTH_PIPE]
			= g_profile.old_counters.pe_pixel_count_drawn_by_depth_pipe;

		out[VIV_PROF_PART0_PS_INST_COUNTER]
			= g_profile.old_counters.ps_inst_counter;
		out[VIV_PROF_PART0_RENDERED_PIXEL_COUNTER]
			= g_profile.old_counters.rendered_pixel_counter;
		out[VIV_PROF_PART0_VS_INST_COUNTER]
			= g_profile.old_counters.vs_inst_counter;
		out[VIV_PROF_PART0_RENDERED_VERTICE_COUNTER]
			= g_profile.old_counters.rendered_vertice_counter;
		out[VIV_PROF_PART0_VTX_BRANCH_INST_COUNTER]
			= g_profile.old_counters.vtx_branch_inst_counter;
		out[VIV_PROF_PART0_VTX_TEXLD_INST_COUNTER]
			= g_profile.old_counters.vtx_texld_inst_counter;
		out[VIV_PROF_PART0_PXL_BRANCH_INST_COUNTER]
			= g_profile.old_counters.pxl_branch_inst_counter;
		out[VIV_PROF_PART0_PXL_TEXLD_INST_COUNTER]
			= g_profile.old_counters.pxl_texld_inst_counter;
		out[VIV_PROF_PART0_VS_NON_IDLE_STARVE_COUNT]
			= g_profile.old_counters.vs_non_idle_starve_count;
		out[VIV_PROF_PART0_VS_STARVE_COUNT]
			= g_profile.old_counters.vs_starve_count;
		out[VIV_PROF_PART0_VS_STALL_COUNT]
			= g_profile.old_counters.vs_stall_count;
		out[VIV_PROF_PART0_VS_PROCESS_COUNT]
			= g_profile.old_counters.vs_process_count;
		out[VIV_PROF_PART0_PS_NON_IDLE_STARVE_COUNT]
			= g_profile.old_counters.ps_non_idle_starve_count;
		out[VIV_PROF_PART0_PS_STARVE_COUNT]
			= g_profile.old_counters.ps_starve_count;
		out[VIV_PROF_PART0_PS_STALL_COUNT]
			= g_profile.old_counters.ps_stall_count;
		out[VIV_PROF_PART0_PS_PROCESS_COUNT]
			= g_profile.old_counters.ps_process_count;
		out[VIV_PROF_PART0_SHADER_CYCLE_COUNT]
			= g_profile.old_counters.shader_cycle_count;

		out[VIV_PROF_PART0_PA_INPUT_VTX_COUNTER]
			= g_profile.old_counters.pa_input_vtx_counter;
		out[VIV_PROF_PART0_PA_INPUT_PRIM_COUNTER]
			= g_profile.old_counters.pa_input_prim_counter;
		out[VIV_PROF_PART0_PA_OUTPUT_PRIM_COUNTER]
			= g_profile.old_counters.pa_output_prim_counter;
		out[VIV_PROF_PART0_PA_DEPTH_CLIPPED_COUNTER]
			= g_profile.old_counters.pa_depth_clipped_counter;
		out[VIV_PROF_PART0_PA_TRIVIAL_REJECTED_COUNTER]
			= g_profile.old_counters.pa_trivial_rejected_counter;
		out[VIV_PROF_PART0_PA_CULLED_COUNTER]
			= g_profile.old_counters.pa_culled_counter;
		out[VIV_PROF_PART0_PA_NON_IDLE_STARVE_COUNT]
			= g_profile.old_counters.pa_non_idle_starve_count;
		out[VIV_PROF_PART0_PA_STARVE_COUNT]
			= g_profile.old_counters.pa_starve_count; 
		out[VIV_PROF_PART0_PA_STALL_COUNT]
			= g_profile.old_counters.pa_stall_count; 
		out[VIV_PROF_PART0_PA_PROCESS_COUNT]
			= g_profile.old_counters.pa_process_count;

		out[VIV_PROF_PART0_SE_CULLED_TRIANGLE_COUNT]
			= g_profile.old_counters.se_culled_triangle_count;
		out[VIV_PROF_PART0_SE_CULLED_LINES_COUNT]
			= g_profile.old_counters.se_culled_lines_count; 
		out[VIV_PROF_PART0_SE_STARVE_COUNT]
			= g_profile.old_counters.se_starve_count;
		out[VIV_PROF_PART0_SE_STALL_COUNT]
			= g_profile.old_counters.se_stall_count; 
		out[VIV_PROF_PART0_SE_RECEIVE_TRIANGLE_COUNT]
			= g_profile.old_counters.se_receive_triangle_count;
		out[VIV_PROF_PART0_SE_SEND_TRIANGLE_COUNT]
			= g_profile.old_counters.se_send_triangle_count;
		out[VIV_PROF_PART0_SE_RECEIVE_LINES_COUNT]
			= g_profile.old_counters.se_receive_lines_count;
		out[VIV_PROF_PART0_SE_SEND_LINES_COUNT]
			= g_profile.old_counters.se_send_lines_count; 
		out[VIV_PROF_PART0_SE_PROCESS_COUNT]
			= g_profile.old_counters.se_process_count; 
		out[VIV_PROF_PART0_SE_NON_IDLE_STARVE_COUNT]
			= g_profile.old_counters.se_non_idle_starve_count; 

		out[VIV_PROF_PART0_RA_VALID_PIXEL_COUNT]
			= g_profile.old_counters.ra_valid_pixel_count; 
		out[VIV_PROF_PART0_RA_TOTAL_QUAD_COUNT]
			= g_profile.old_counters.ra_total_quad_count; 
		out[VIV_PROF_PART0_RA_VALID_QUAD_COUNT_AFTER_EARLY_Z]
			= g_profile.old_counters.ra_valid_quad_count_after_early_z; 
		out[VIV_PROF_PART0_RA_TOTAL_PRIMITIVE_COUNT]
			= g_profile.old_counters.ra_total_primitive_count; 
		out[VIV_PROF_PART0_RA_PIPE_CACHE_MISS_COUNTER]
			= g_profile.old_counters.ra_pipe_cache_miss_counter; 
		out[VIV_PROF_PART0_RA_PREFETCH_CACHE_MISS_COUNTER]
			= g_profile.old_counters.ra_prefetch_cache_miss_counter; 
		out[VIV_PROF_PART0_RA_EEZ_CULLED_COUNTER]
			= g_profile.old_counters.ra_eez_culled_counter;
		out[VIV_PROF_PART0_RA_NON_IDLE_STARVE_COUNT]
			= g_profile.old_counters.ra_non_idle_starve_count;
		out[VIV_PROF_PART0_RA_STARVE_COUNT]
			= g_profile.old_counters.ra_starve_count;
		out[VIV_PROF_PART0_RA_STALL_COUNT]
			= g_profile.old_counters.ra_stall_count;
		out[VIV_PROF_PART0_RA_PROCESS_COUNT]
			= g_profile.old_counters.ra_process_count;

		out[VIV_PROF_PART0_TX_TOTAL_BILINEAR_REQUESTS]
			= g_profile.old_counters.tx_total_bilinear_requests;
		out[VIV_PROF_PART0_TX_TOTAL_TRILINEAR_REQUESTS]
			= g_profile.old_counters.tx_total_trilinear_requests; 
		out[VIV_PROF_PART0_TX_TOTAL_DISCARDED_TEXTURE_REQUESTS]
			= g_profile.old_counters.tx_total_discarded_texture_requests; 
		out[VIV_PROF_PART0_TX_TOTAL_TEXTURE_REQUESTS]
			= g_profile.old_counters.tx_total_texture_requests;
		out[VIV_PROF_PART0_TX_MEM_READ_COUNT]
			= g_profile.old_counters.tx_mem_read_count;
		out[VIV_PROF_PART0_TX_MEM_READ_IN_8B_COUNT]
			= g_profile.old_counters.tx_mem_read_in_8B_count;
		out[VIV_PROF_PART0_TX_CACHE_MISS_COUNT]
			= g_profile.old_counters.tx_cache_miss_count;
		out[VIV_PROF_PART0_TX_CACHE_HIT_TEXEL_COUNT]
			= g_profile.old_counters.tx_cache_hit_texel_count;
		out[VIV_PROF_PART0_TX_CACHE_MISS_TEXEL_COUNT]
			= g_profile.old_counters.tx_cache_miss_texel_count; 
		out[VIV_PROF_PART0_TX_NON_IDLE_STARVE_COUNT]
			= g_profile.old_counters.tx_non_idle_starve_count; 
		out[VIV_PROF_PART0_TX_STARVE_COUNT]
			= g_profile.old_counters.tx_starve_count;
		out[VIV_PROF_PART0_TX_STALL_COUNT]
			= g_profile.old_counters.tx_stall_count; 
		out[VIV_PROF_PART0_TX_PROCESS_COUNT]
			= g_profile.old_counters.tx_process_count; 

		out[VIV_PROF_PART0_MC_TOTAL_READ_REQ_8B_FROM_PIPELINE]
			= g_profile.old_counters.mc_total_read_req_8B_from_pipeline; 
		out[VIV_PROF_PART0_MC_TOTAL_READ_REQ_8B_FROM_IP]
			= g_profile.old_counters.mc_total_read_req_8B_from_IP; 
		out[VIV_PROF_PART0_MC_TOTAL_WRITE_REQ_8B_FROM_PIPELINE]
			= g_profile.old_counters.mc_total_write_req_8B_from_pipeline; 
		out[VIV_PROF_PART0_MC_AXI_TOTAL_LATENCY]
			= g_profile.old_counters.mc_axi_total_latency; 
		out[VIV_PROF_PART0_MC_AXI_SAMPLE_COUNT]
			= g_profile.old_counters.mc_axi_sample_count; 
		out[VIV_PROF_PART0_MC_AXI_MAX_LATENCY]
			= g_profile.old_counters.mc_axi_max_latency; 
		out[VIV_PROF_PART0_MC_AXI_MIN_LATENCY]
			= g_profile.old_counters.mc_axi_min_latency; 

		out[VIV_PROF_PART0_HI_AXI_CYCLES_READ_REQUEST_STALLED]
			= g_profile.old_counters.hi_axi_cycles_read_request_stalled; 
		out[VIV_PROF_PART0_HI_AXI_CYCLES_WRITE_REQUEST_STALLED]
			= g_profile.old_counters.hi_axi_cycles_write_request_stalled; 
		out[VIV_PROF_PART0_HI_AXI_CYCLES_WRITE_DATA_STALLED]
			= g_profile.old_counters.hi_axi_cycles_write_data_stalled; 

		out[VIV_PROF_PART0_FE_DRAW_COUNT]
			= g_profile.old_counters.fe_draw_count; 
		out[VIV_PROF_PART0_FE_OUT_VERTEX_COUNT]
			= g_profile.old_counters.fe_out_vertex_count; 
		out[VIV_PROF_PART0_FE_STALL_COUNT]
			= g_profile.old_counters.fe_stall_count; 
		out[VIV_PROF_PART0_FE_STARVE_COUNT]
			= g_profile.old_counters.fe_starve_count; 

	}
#endif
	if (type == VIV_PROF_COUNTER_PART1) {

		out[VIV_PROF_PART1_GPU_TOTAL_READ_64_BYTES_PER_FRAME] =
			g_profile.counters.counters_part1.gpuTotalRead64BytesPerFrame;
		out[VIV_PROF_PART1_GPU_TOTAL_WRITE_64_BYTES_PER_FRAME] =
			g_profile.counters.counters_part1.gpuTotalWrite64BytesPerFrame;

		out[VIV_PROF_PART1_FE_DRAW_COUNT] =
			g_profile.counters.counters_part1.fe_draw_count;
		out[VIV_PROF_PART1_FE_OUT_VERTEX_COUNT] =
			g_profile.counters.counters_part1.fe_out_vertex_count;
		out[VIV_PROF_PART1_FE_CACHE_MISS_COUNT] =
			g_profile.counters.counters_part1.fe_cache_miss_count;
		out[VIV_PROF_PART1_FE_CACHE_LK_COUNT] =
			g_profile.counters.counters_part1.fe_cache_lk_count;
		out[VIV_PROF_PART1_FE_STALL_COUNT] =
			g_profile.counters.counters_part1.fe_stall_count;
		out[VIV_PROF_PART1_FE_STARVE_COUNT] =
			g_profile.counters.counters_part1.fe_starve_count;
		out[VIV_PROF_PART1_FE_PROCESS_COUNT] =
			g_profile.counters.counters_part1.fe_process_count;

		out[VIV_PROF_PART1_PE_0_PIXEL_COUNT_KILLED_BY_COLOR_PIPE] =
			g_profile.counters.counters_part1.pe0_pixel_count_killed_by_color_pipe;
		out[VIV_PROF_PART1_PE_0_PIXEL_COUNT_KILLED_BY_DEPTH_PIPE] =
			g_profile.counters.counters_part1.pe0_pixel_count_killed_by_depth_pipe;
		out[VIV_PROF_PART1_PE_0_PIXEL_COUNT_DRAWN_BY_COLOR_PIPE] =
			g_profile.counters.counters_part1.pe0_pixel_count_drawn_by_color_pipe;
		out[VIV_PROF_PART1_PE_0_PIXEL_COUNT_DRAWN_BY_DEPTH_PIPE] =
			g_profile.counters.counters_part1.pe0_pixel_count_drawn_by_depth_pipe;
		out[VIV_PROF_PART1_PE_1_PIXEL_COUNT_KILLED_BY_COLOR_PIPE] =
			g_profile.counters.counters_part1.pe1_pixel_count_killed_by_color_pipe;
		out[VIV_PROF_PART1_PE_1_PIXEL_COUNT_KILLED_BY_DEPTH_PIPE] =
			g_profile.counters.counters_part1.pe1_pixel_count_killed_by_depth_pipe;
		out[VIV_PROF_PART1_PE_1_PIXEL_COUNT_DRAWN_BY_COLOR_PIPE] =
			g_profile.counters.counters_part1.pe1_pixel_count_drawn_by_color_pipe;
		out[VIV_PROF_PART1_PE_1_PIXEL_COUNT_DRAWN_BY_DEPTH_PIPE] =
			g_profile.counters.counters_part1.pe1_pixel_count_drawn_by_depth_pipe;

		out[VIV_PROF_PART1_SHADER_CYCLE_COUNT] =
			g_profile.counters.counters_part1.shader_cycle_count;
		out[VIV_PROF_PART1_VS_SHADER_CYCLE_COUNT] =
			g_profile.counters.counters_part1.vs_shader_cycle_count;
		out[VIV_PROF_PART1_PS_SHADER_CYCLE_COUNT] =
			g_profile.counters.counters_part1.ps_shader_cycle_count;
		out[VIV_PROF_PART1_PS_INST_COUNTER] =
			g_profile.counters.counters_part1.ps_inst_counter;
		out[VIV_PROF_PART1_PS_RENDERED_PIXEL_COUNTER] =
			g_profile.counters.counters_part1.ps_rendered_pixel_counter;
		out[VIV_PROF_PART1_VS_INST_COUNTER] =
			g_profile.counters.counters_part1.vs_inst_counter;
		out[VIV_PROF_PART1_VS_RENDERED_VERTICE_COUNTER] =
			g_profile.counters.counters_part1.vs_rendered_vertice_counter;
		out[VIV_PROF_PART1_VS_BRANCH_INST_COUNTER] =
			g_profile.counters.counters_part1.vs_branch_inst_counter;
		out[VIV_PROF_PART1_VS_TEXLD_INST_COUNTER] =
			g_profile.counters.counters_part1.vs_texld_inst_counter;
		out[VIV_PROF_PART1_PS_BRANCH_INST_COUNTER] =
			g_profile.counters.counters_part1.ps_branch_inst_counter;
		out[VIV_PROF_PART1_PS_TEXLD_INST_COUNTER] =
			g_profile.counters.counters_part1.ps_texld_inst_counter;
		out[VIV_PROF_PART1_VS_NON_IDLE_STARVE_COUNT] =
			g_profile.counters.counters_part1.vs_non_idle_starve_count;
		out[VIV_PROF_PART1_VS_STARVE_COUNT] =
			g_profile.counters.counters_part1.vs_starve_count;
		out[VIV_PROF_PART1_VS_STALL_COUNT] =
			g_profile.counters.counters_part1.vs_stall_count;
		out[VIV_PROF_PART1_VS_PROCESS_COUNT] =
			g_profile.counters.counters_part1.vs_process_count;
		out[VIV_PROF_PART1_PS_NON_IDLE_STARVE_COUNT] =
			g_profile.counters.counters_part1.ps_non_idle_starve_count;
		out[VIV_PROF_PART1_PS_STARVE_COUNT] =
			g_profile.counters.counters_part1.ps_starve_count;
		out[VIV_PROF_PART1_PS_STALL_COUNT] =
			g_profile.counters.counters_part1.ps_stall_count;
		out[VIV_PROF_PART1_PS_PROCESS_COUNT] =
			g_profile.counters.counters_part1.ps_process_count;

		out[VIV_PROF_PART1_PA_INPUT_VTX_COUNTER] =
			g_profile.counters.counters_part1.pa_input_vtx_counter;
		out[VIV_PROF_PART1_PA_INPUT_PRIM_COUNTER] =
			g_profile.counters.counters_part1.pa_input_prim_counter;
		out[VIV_PROF_PART1_PA_OUTPUT_PRIM_COUNTER] =
			g_profile.counters.counters_part1.pa_output_prim_counter;
		out[VIV_PROF_PART1_PA_DEPTH_CLIPPED_COUNTER] =
			g_profile.counters.counters_part1.pa_depth_clipped_counter;
		out[VIV_PROF_PART1_PA_TRIVIAL_REJECTED_COUNTER] =
			g_profile.counters.counters_part1.pa_trivial_rejected_counter;
		out[VIV_PROF_PART1_PA_CULLED_PRIM_COUNTER] =
			g_profile.counters.counters_part1.pa_culled_prim_counter;
		out[VIV_PROF_PART1_PA_DROPED_PRIM_COUNTER] =
			g_profile.counters.counters_part1.pa_droped_prim_counter;
		out[VIV_PROF_PART1_PA_FRUSTUM_CLIPPED_PRIM_COUNTER] =
			g_profile.counters.counters_part1.pa_frustum_clipped_prim_counter;
		out[VIV_PROF_PART1_PA_FRUSTUM_CLIPDROPED_PRIM_COUNTER] =
			g_profile.counters.counters_part1.pa_frustum_clipdroped_prim_counter;
		out[VIV_PROF_PART1_PA_NON_IDLE_STARVE_COUNT] =
			g_profile.counters.counters_part1.pa_non_idle_starve_count;
		out[VIV_PROF_PART1_PA_STARVE_COUNT] =
			g_profile.counters.counters_part1.pa_starve_count;
		out[VIV_PROF_PART1_PA_STALL_COUNT] =
			g_profile.counters.counters_part1.pa_stall_count;
		out[VIV_PROF_PART1_PA_PROCESS_COUNT] =
			g_profile.counters.counters_part1.pa_process_count;

		out[VIV_PROF_PART1_SE_CULLED_TRIANGLE_COUNT] =
			g_profile.counters.counters_part1.se_culled_triangle_count;
		out[VIV_PROF_PART1_SE_CULLED_LINES_COUNT]  =
			g_profile.counters.counters_part1.se_culled_lines_count;
		out[VIV_PROF_PART1_SE_CLIPPED_TRIANGLE_COUNT] =
			g_profile.counters.counters_part1.se_clipped_triangle_count;
		out[VIV_PROF_PART1_SE_CLIPPED_LINE_COUNT] =
			g_profile.counters.counters_part1.se_clipped_line_count;
		out[VIV_PROF_PART1_SE_STARVE_COUNT] =
			g_profile.counters.counters_part1.se_starve_count;
		out[VIV_PROF_PART1_SE_STALL_COUNT] =
			g_profile.counters.counters_part1.se_stall_count;
		out[VIV_PROF_PART1_SE_RECEIVE_TRIANGLE_COUNT] =
			g_profile.counters.counters_part1.se_receive_triangle_count;
		out[VIV_PROF_PART1_SE_SEND_TRIANGLE_COUNT] =
			g_profile.counters.counters_part1.se_send_triangle_count;
		out[VIV_PROF_PART1_SE_RECEIVE_LINES_COUNT] =
			g_profile.counters.counters_part1.se_receive_lines_count;
		out[VIV_PROF_PART1_SE_SEND_LINES_COUNT] =
			g_profile.counters.counters_part1.se_send_lines_count;
		out[VIV_PROF_PART1_SE_PROCESS_COUNT] =
			g_profile.counters.counters_part1.se_process_count;
		out[VIV_PROF_PART1_SE_TRIVIAL_REJECTED_LINE_COUNT] =
			g_profile.counters.counters_part1.se_trivial_rejected_line_count;
		out[VIV_PROF_PART1_SE_NON_IDLE_STARVE_COUNT] =
			g_profile.counters.counters_part1.se_non_idle_starve_count;

		out[VIV_PROF_PART1_RA_INPUT_PRIM_COUNT] =
			g_profile.counters.counters_part1.ra_input_prim_count;
		out[VIV_PROF_PART1_RA_TOTAL_QUAD_COUNT] =
			g_profile.counters.counters_part1.ra_total_quad_count;
		out[VIV_PROF_PART1_RA_VALID_QUAD_COUNT_AFTER_EARLY_Z]
			= g_profile.counters.counters_part1.ra_valid_quad_count_after_early_z;
		out[VIV_PROF_PART1_RA_VALID_PIXEL_COUNT_TO_RENDER] =
			g_profile.counters.counters_part1.ra_valid_pixel_count_to_render;
		out[VIV_PROF_PART1_RA_OUTPUT_VALID_QUAD_COUNT] =
			g_profile.counters.counters_part1.ra_output_valid_quad_count;
		out[VIV_PROF_PART1_RA_OUTPUT_VALID_PIXEL_COUNT] =
			g_profile.counters.counters_part1.ra_output_valid_pixel_count;
		out[VIV_PROF_PART1_RA_PIPE_CACHE_MISS_COUNTER] =
			g_profile.counters.counters_part1.ra_pipe_cache_miss_counter;
		out[VIV_PROF_PART1_RA_PIPE_HZ_CACHE_MISS_COUNTER] =
			g_profile.counters.counters_part1.ra_pipe_hz_cache_miss_counter;
		out[VIV_PROF_PART1_RA_PREFETCH_CACHE_MISS_COUNTER] =
			g_profile.counters.counters_part1.ra_prefetch_cache_miss_counter;
		out[VIV_PROF_PART1_RA_PREFETCH_HZ_CACHE_MISS_COUNTER] =
			g_profile.counters.counters_part1.ra_prefetch_hz_cache_miss_counter;
		out[VIV_PROF_PART1_RA_EEZ_CULLED_COUNTER] =
			g_profile.counters.counters_part1.ra_eez_culled_counter;
		out[VIV_PROF_PART1_RA_NON_IDLE_STARVE_COUNT] =
			g_profile.counters.counters_part1.ra_non_idle_starve_count;
		out[VIV_PROF_PART1_RA_STARVE_COUNT] =
			g_profile.counters.counters_part1.ra_starve_count;
		out[VIV_PROF_PART1_RA_STALL_COUNT] =
			g_profile.counters.counters_part1.ra_stall_count;
		out[VIV_PROF_PART1_RA_PROCESS_COUNT] =
			g_profile.counters.counters_part1.ra_process_count;

		out[VIV_PROF_PART1_TX_TOTAL_BILINEAR_REQUESTS] =
			g_profile.counters.counters_part1.tx_total_bilinear_requests;
		out[VIV_PROF_PART1_TX_TOTAL_TRILINEAR_REQUESTS] =
			g_profile.counters.counters_part1.tx_total_trilinear_requests;
		out[VIV_PROF_PART1_TX_TOTAL_DISCARDED_TEXTURE_REQUESTS] =
			g_profile.counters.counters_part1.tx_total_discarded_texture_requests;
		out[VIV_PROF_PART1_TX_TOTAL_TEXTURE_REQUESTS] =
			g_profile.counters.counters_part1.tx_total_texture_requests;
		out[VIV_PROF_PART1_TX_MC0_MISS_COUNT] =
			g_profile.counters.counters_part1.tx_mc0_miss_count;
		out[VIV_PROF_PART1_TX_MC0_REQUEST_BYTE_COUNT] =
			g_profile.counters.counters_part1.tx_mc0_request_byte_count;
		out[VIV_PROF_PART1_TX_MC1_MISS_COUNT] =
			g_profile.counters.counters_part1.tx_mc1_miss_count;
		out[VIV_PROF_PART1_TX_MC1_REQUEST_BYTE_COUNT] =
			g_profile.counters.counters_part1.tx_mc1_request_byte_count;
		out[VIV_PROF_PART1_TX_NON_IDLE_STARVE_COUNT] =
			g_profile.counters.counters_part1.tx_non_idle_starve_count;
		out[VIV_PROF_PART1_TX_STARVE_COUNT] =
			g_profile.counters.counters_part1.tx_starve_count;
		out[VIV_PROF_PART1_TX_STALL_COUNT] =
			g_profile.counters.counters_part1.tx_stall_count;
		out[VIV_PROF_PART1_TX_PROCESS_COUNT] =
			g_profile.counters.counters_part1.tx_process_count;
	}

	if (type == VIV_PROF_COUNTER_PART2) {
		out[VIV_PROF_PART2_MCC_TOTAL_READ_REQ_8B_FROM_COLORPIPE] =
			g_profile.counters.counters_part2.mcc_total_read_req_8B_from_colorpipe;
		out[VIV_PROF_PART2_MCC_TOTAL_READ_REQ_8B_SENTOUT_FROM_COLORPIPE] =
			g_profile.counters.counters_part2.mcc_total_read_req_8B_sentout_from_colorpipe;
		out[VIV_PROF_PART2_MCC_TOTAL_WRITE_REQ_8B_FROM_COLORPIPE] =
			g_profile.counters.counters_part2.mcc_total_write_req_8B_from_colorpipe;
		out[VIV_PROF_PART2_MCC_TOTAL_READ_REQ_SENTOUT_FROM_COLORPIPE] =
			g_profile.counters.counters_part2.mcc_total_read_req_sentout_from_colorpipe;
		out[VIV_PROF_PART2_MCC_TOTAL_WRITE_REQ_FROM_COLORPIPE] =
			g_profile.counters.counters_part2.mcc_total_write_req_from_colorpipe;
		out[VIV_PROF_PART2_MCC_TOTAL_READ_REQ_8B_FROM_DEPTHPIPE] =
			g_profile.counters.counters_part2.mcc_total_read_req_8B_from_depthpipe;
		out[VIV_PROF_PART2_MCC_TOTAL_READ_REQ_8B_SENTOUT_FROM_DEPTHPIPE] =
			g_profile.counters.counters_part2.mcc_total_read_req_8B_sentout_from_depthpipe;
		out[VIV_PROF_PART2_MCC_TOTAL_WRITE_REQ_8B_FROM_DEPTHPIPE] =
			g_profile.counters.counters_part2.mcc_total_write_req_8B_from_depthpipe;
		out[VIV_PROF_PART2_MCC_TOTAL_READ_REQ_SENTOUT_FROM_DEPTHPIPE] =
			g_profile.counters.counters_part2.mcc_total_read_req_sentout_from_depthpipe;
		out[VIV_PROF_PART2_MCC_TOTAL_WRITE_REQ_FROM_DEPTHPIPE] =
			g_profile.counters.counters_part2.mcc_total_write_req_from_depthpipe;
		out[VIV_PROF_PART2_MCC_TOTAL_READ_REQ_8B_FROM_OTHERS] =
			g_profile.counters.counters_part2.mcc_total_read_req_8B_from_others;
		out[VIV_PROF_PART2_MCC_TOTAL_WRITE_REQ_8B_FROM_OTHERS] =
			g_profile.counters.counters_part2.mcc_total_write_req_8B_from_others;
		out[VIV_PROF_PART2_MCC_TOTAL_READ_REQ_FROM_OTHERS] =
			g_profile.counters.counters_part2.mcc_total_read_req_from_others;
		out[VIV_PROF_PART2_MCC_TOTAL_WRITE_REQ_FROM_OTHERS] =
			g_profile.counters.counters_part2.mcc_total_write_req_from_others;
		out[VIV_PROF_PART2_MCC_AXI_TOTAL_LATENCY] =
			g_profile.counters.counters_part2.mcc_axi_total_latency;
		out[VIV_PROF_PART2_MCC_AXI_SAMPLE_COUNT] =
			g_profile.counters.counters_part2.mcc_axi_sample_count;
		out[VIV_PROF_PART2_MCC_AXI_MAX_LATENCY] =
			g_profile.counters.counters_part2.mcc_axi_max_latency;
		out[VIV_PROF_PART2_MCC_AXI_MIN_LATENCY] =
			g_profile.counters.counters_part2.mcc_axi_min_latency;

		out[VIV_PROF_PART2_MCZ_TOTAL_READ_REQ_8B_FROM_COLORPIPE] =
			g_profile.counters.counters_part2.mcz_total_read_req_8B_from_colorpipe;
		out[VIV_PROF_PART2_MCZ_TOTAL_READ_REQ_8B_SENTOUT_FROM_COLORPIPE] =
			g_profile.counters.counters_part2.mcz_total_read_req_8B_sentout_from_colorpipe;
		out[VIV_PROF_PART2_MCZ_TOTAL_WRITE_REQ_8B_FROM_COLORPIPE] =
			g_profile.counters.counters_part2.mcz_total_write_req_8B_from_colorpipe;
		out[VIV_PROF_PART2_MCZ_TOTAL_READ_REQ_SENTOUT_FROM_COLORPIPE] =
			g_profile.counters.counters_part2.mcz_total_read_req_sentout_from_colorpipe;
		out[VIV_PROF_PART2_MCZ_TOTAL_WRITE_REQ_FROM_COLORPIPE] =
			g_profile.counters.counters_part2.mcz_total_write_req_from_colorpipe;
		out[VIV_PROF_PART2_MCZ_TOTAL_READ_REQ_8B_FROM_DEPTHPIPE] =
			g_profile.counters.counters_part2.mcz_total_read_req_8B_from_depthpipe;
		out[VIV_PROF_PART2_MCZ_TOTAL_READ_REQ_8B_SENTOUT_FROM_DEPTHPIPE] =
			g_profile.counters.counters_part2.mcz_total_read_req_8B_sentout_from_depthpipe;
		out[VIV_PROF_PART2_MCZ_TOTAL_WRITE_REQ_8B_FROM_DEPTHPIPE] =
			g_profile.counters.counters_part2.mcz_total_write_req_8B_from_depthpipe;
		out[VIV_PROF_PART2_MCZ_TOTAL_READ_REQ_SENTOUT_FROM_DEPTHPIPE] =
			g_profile.counters.counters_part2.mcz_total_read_req_sentout_from_depthpipe;
		out[VIV_PROF_PART2_MCZ_TOTAL_WRITE_REQ_FROM_DEPTHPIPE] =
			g_profile.counters.counters_part2.mcz_total_write_req_from_depthpipe;
		out[VIV_PROF_PART2_MCZ_TOTAL_READ_REQ_8B_FROM_OTHERS] =
			g_profile.counters.counters_part2.mcz_total_read_req_8B_from_others;
		out[VIV_PROF_PART2_MCZ_TOTAL_WRITE_REQ_8B_FROM_OTHERS] =
			g_profile.counters.counters_part2.mcz_total_write_req_8B_from_others;
		out[VIV_PROF_PART2_MCZ_TOTAL_READ_REQ_FROM_OTHERS] =
			g_profile.counters.counters_part2.mcz_total_read_req_from_others;
		out[VIV_PROF_PART2_MCZ_TOTAL_WRITE_REQ_FROM_OTHERS] =
			g_profile.counters.counters_part2.mcz_total_write_req_from_others;

		out[VIV_PROF_PART2_MCZ_AXI_TOTAL_LATENCY] =
			g_profile.counters.counters_part2.mcz_axi_total_latency;
		out[VIV_PROF_PART2_MCZ_AXI_SAMPLE_COUNT] =
			g_profile.counters.counters_part2.mcz_axi_sample_count;
		out[VIV_PROF_PART2_MCZ_AXI_MAX_LATENCY] =
			g_profile.counters.counters_part2.mcz_axi_max_latency;
		out[VIV_PROF_PART2_MCZ_AXI_MIN_LATENCY] =
			g_profile.counters.counters_part2.mcz_axi_min_latency;

		out[VIV_PROF_PART2_HI0_TOTAL_READ_8B_COUNT] =
			g_profile.counters.counters_part2.hi0_total_read_8B_count;
		out[VIV_PROF_PART2_HI0_TOTAL_WRITE_8B_COUNT] =
			g_profile.counters.counters_part2.hi0_total_write_8B_count;
		out[VIV_PROF_PART2_HI0_TOTAL_READ_REQUEST_COUNT] =
			g_profile.counters.counters_part2.hi0_total_read_request_count;
		out[VIV_PROF_PART2_HI0_TOTAL_WRITE_REQUEST_COUNT] =
			g_profile.counters.counters_part2.hi0_total_write_request_count;
		out[VIV_PROF_PART2_HI0_AXI_CYCLES_READ_REQUEST_STALLED] =
			g_profile.counters.counters_part2.hi0_axi_cycles_read_request_stalled;
		out[VIV_PROF_PART2_HI0_AXI_CYCLES_WRITE_REQUEST_STALLED] =
			g_profile.counters.counters_part2.hi0_axi_cycles_write_request_stalled;
		out[VIV_PROF_PART2_HI0_AXI_CYCLES_WRITE_DATA_STALLED] =
			g_profile.counters.counters_part2.hi0_axi_cycles_write_data_stalled;
		out[VIV_PROF_PART2_HI1_TOTAL_READ_8B_COUNT] =
			g_profile.counters.counters_part2.hi1_total_read_8B_count;
		out[VIV_PROF_PART2_HI1_TOTAL_WRITE_8B_COUNT] =
			g_profile.counters.counters_part2.hi1_total_write_8B_count;
		out[VIV_PROF_PART2_HI1_TOTAL_READ_REQUEST_COUNT] =
			g_profile.counters.counters_part2.hi1_total_read_request_count;
		out[VIV_PROF_PART2_HI1_TOTAL_WRITE_REQUEST_COUNT] =
			g_profile.counters.counters_part2.hi1_total_write_request_count;
		out[VIV_PROF_PART2_HI1_AXI_CYCLES_READ_REQUEST_STALLED] =
			g_profile.counters.counters_part2.hi1_axi_cycles_read_request_stalled;
		out[VIV_PROF_PART2_HI1_AXI_CYCLES_WRITE_REQUEST_STALLED] =
			g_profile.counters.counters_part2.hi1_axi_cycles_write_request_stalled;
		out[VIV_PROF_PART2_HI1_AXI_CYCLES_WRITE_DATA_STALLED] =
			g_profile.counters.counters_part2.hi1_axi_cycles_write_data_stalled;
		out[VIV_PROF_PART2_HI_TOTAL_CYCLE_COUNT] =
			g_profile.counters.counters_part2.hi_total_cycle_count;
		out[VIV_PROF_PART2_HI_TOTAL_IDLE_CYCLE_COUNT] =
			g_profile.counters.counters_part2.hi_total_idle_cycle_count;
		out[VIV_PROF_PART2_HI_TOTAL_READ_8B_COUNT] =
			g_profile.counters.counters_part2.hi_total_read_8B_count;
		out[VIV_PROF_PART2_HI_TOTAL_WRITE_8B_COUNT] =
			g_profile.counters.counters_part2.hi_total_write_8B_count;

		out[VIV_PROF_PART2_L2_TOTAL_AXI0_READ_REQUEST_COUNT] =
			g_profile.counters.counters_part2.l2_total_axi0_read_request_count;
		out[VIV_PROF_PART2_L2_TOTAL_AXI1_READ_REQUEST_COUNT] =
			g_profile.counters.counters_part2.l2_total_axi1_read_request_count;
		out[VIV_PROF_PART2_L2_TOTAL_AXI0_WRITE_REQUEST_COUNT] =
			g_profile.counters.counters_part2.l2_total_axi0_write_request_count;
		out[VIV_PROF_PART2_L2_TOTAL_AXI1_WRITE_REQUEST_COUNT] =
			g_profile.counters.counters_part2.l2_total_axi1_write_request_count;
		out[VIV_PROF_PART2_L2_TOTAL_READ_TRANSACTIONS_REQUEST_BY_AXI0] =
			g_profile.counters.counters_part2.l2_total_read_transactions_request_by_axi0;
		out[VIV_PROF_PART2_L2_TOTAL_READ_TRANSACTIONS_REQUEST_BY_AXI1] =
			g_profile.counters.counters_part2.l2_total_read_transactions_request_by_axi1;
		out[VIV_PROF_PART2_L2_TOTAL_WRITE_TRANSACTIONS_REQUEST_BY_AXI0] =
			g_profile.counters.counters_part2.l2_total_write_transactions_request_by_axi0;
		out[VIV_PROF_PART2_L2_TOTAL_WRITE_TRANSACTIONS_REQUEST_BY_AXI1] =
			g_profile.counters.counters_part2.l2_total_write_transactions_request_by_axi1;
		out[VIV_PROF_PART2_L2_AXI0_MINMAX_LATENCY] =
			g_profile.counters.counters_part2.l2_axi0_minmax_latency;
		out[VIV_PROF_PART2_L2_AXI0_MIN_LATENCY] =
			g_profile.counters.counters_part2.l2_axi0_min_latency;
		out[VIV_PROF_PART2_L2_AXI0_MAX_LATENCY] =
			g_profile.counters.counters_part2.l2_axi0_max_latency;
		out[VIV_PROF_PART2_L2_AXI0_TOTAL_LATENCY] =
			g_profile.counters.counters_part2.l2_axi0_total_latency;
		out[VIV_PROF_PART2_L2_AXI0_TOTAL_REQUEST_COUNT] =
			g_profile.counters.counters_part2.l2_axi0_total_request_count;
		out[VIV_PROF_PART2_L2_AXI1_MINMAX_LATENCY] =
			g_profile.counters.counters_part2.l2_axi1_minmax_latency;
		out[VIV_PROF_PART2_L2_AXI1_MIN_LATENCY] =
			g_profile.counters.counters_part2.l2_axi1_min_latency;
		out[VIV_PROF_PART2_L2_AXI1_MAX_LATENCY] =
			g_profile.counters.counters_part2.l2_axi1_max_latency;
		out[VIV_PROF_PART2_L2_AXI1_TOTAL_LATENCY] =
			g_profile.counters.counters_part2.l2_axi1_total_latency;
		out[VIV_PROF_PART2_L2_AXI1_TOTAL_REQUEST_COUNT] =
			g_profile.counters.counters_part2.l2_axi1_total_request_count;

	}

	return 0;
}

int
vivante_profiler_read_counters_3d_new(struct vivante_conn *conn, uint32_t *out_part0, 
				      uint32_t *out_part1, uint32_t *out_part2)
{
	struct vivante_profiler_counter g_profile = {};

	if (__vivante_profiler_read_counters_3d_new(conn, &g_profile) < 0)
		return -1;

	/* part0 */
#if (gcvVERSION_MAJOR==6)&&(gcvVERSION_MINOR<=2)&&(gcvVERSION_PATCH<4)
	out_part0[VIV_PROF_PART0_GPU_CLOCK]
		= g_profile.old_counters.gpuClock;
	out_part0[VIV_PROF_PART0_AXI_CLOCK]
		= g_profile.old_counters.axiClock;
	out_part0[VIV_PROF_PART0_SHADER_CLOCK]
		= g_profile.old_counters.shaderClock;

	out_part0[VIV_PROF_PART0_GPU_CLOCK_START]
		= g_profile.old_counters.gpuClockStart;
	out_part0[VIV_PROF_PART0_GPU_CLOCK_END]
		= g_profile.old_counters.gpuClockEnd;

	out_part0[VIV_PROF_PART0_GPU_CYCLES_COUNTER]
		= g_profile.old_counters.gpuCyclesCounter;
	out_part0[VIV_PROF_PART0_GPU_TOTAL_CYCLES_COUNTER]
		= g_profile.old_counters.gpuTotalCyclesCounter;
	out_part0[VIV_PROF_PART0_GPU_IDLE_CYCLES_COUNTER]
		= g_profile.old_counters.gpuIdleCyclesCounter;
	out_part0[VIV_PROF_PART0_GPU_TOTAL_READ_64_BYTES_PER_FRAME]
		= g_profile.old_counters.gpuTotalRead64BytesPerFrame;
	out_part0[VIV_PROF_PART0_GPU_TOTAL_WRITE_64_BYTES_PER_FRAME]
		= g_profile.old_counters.gpuTotalWrite64BytesPerFrame;

	out_part0[VIV_PROF_PART0_PE_PIXEL_COUNT_KILLED_BY_COLOR_PIPE]
		= g_profile.old_counters.pe_pixel_count_killed_by_color_pipe;
	out_part0[VIV_PROF_PART0_PE_PIXEL_COUNT_KILLED_BY_DEPTH_PIPE]
		= g_profile.old_counters.pe_pixel_count_killed_by_depth_pipe;
	out_part0[VIV_PROF_PART0_PE_PIXEL_COUNT_DRAWN_BY_COLOR_PIPE]
		= g_profile.old_counters.pe_pixel_count_drawn_by_color_pipe;
	out_part0[VIV_PROF_PART0_PE_PIXEL_COUNT_DRAWN_BY_DEPTH_PIPE]
		= g_profile.old_counters.pe_pixel_count_drawn_by_depth_pipe;

	out_part0[VIV_PROF_PART0_PS_INST_COUNTER]
		= g_profile.old_counters.ps_inst_counter;
	out_part0[VIV_PROF_PART0_RENDERED_PIXEL_COUNTER]
		= g_profile.old_counters.rendered_pixel_counter;
	out_part0[VIV_PROF_PART0_VS_INST_COUNTER]
		= g_profile.old_counters.vs_inst_counter;
	out_part0[VIV_PROF_PART0_RENDERED_VERTICE_COUNTER]
		= g_profile.old_counters.rendered_vertice_counter;
	out_part0[VIV_PROF_PART0_VTX_BRANCH_INST_COUNTER]
		= g_profile.old_counters.vtx_branch_inst_counter;
	out_part0[VIV_PROF_PART0_VTX_TEXLD_INST_COUNTER]
		= g_profile.old_counters.vtx_texld_inst_counter;
	out_part0[VIV_PROF_PART0_PXL_BRANCH_INST_COUNTER]
		= g_profile.old_counters.pxl_branch_inst_counter;
	out_part0[VIV_PROF_PART0_PXL_TEXLD_INST_COUNTER]
		= g_profile.old_counters.pxl_texld_inst_counter;
	out_part0[VIV_PROF_PART0_VS_NON_IDLE_STARVE_COUNT]
		= g_profile.old_counters.vs_non_idle_starve_count;
	out_part0[VIV_PROF_PART0_VS_STARVE_COUNT]
		= g_profile.old_counters.vs_starve_count;
	out_part0[VIV_PROF_PART0_VS_STALL_COUNT]
		= g_profile.old_counters.vs_stall_count;
	out_part0[VIV_PROF_PART0_VS_PROCESS_COUNT]
		= g_profile.old_counters.vs_process_count;
	out_part0[VIV_PROF_PART0_PS_NON_IDLE_STARVE_COUNT]
		= g_profile.old_counters.ps_non_idle_starve_count;
	out_part0[VIV_PROF_PART0_PS_STARVE_COUNT]
		= g_profile.old_counters.ps_starve_count;
	out_part0[VIV_PROF_PART0_PS_STALL_COUNT]
		= g_profile.old_counters.ps_stall_count;
	out_part0[VIV_PROF_PART0_PS_PROCESS_COUNT]
		= g_profile.old_counters.ps_process_count;
	out_part0[VIV_PROF_PART0_SHADER_CYCLE_COUNT]
		= g_profile.old_counters.shader_cycle_count;

	out_part0[VIV_PROF_PART0_PA_INPUT_VTX_COUNTER]
		= g_profile.old_counters.pa_input_vtx_counter;
	out_part0[VIV_PROF_PART0_PA_INPUT_PRIM_COUNTER]
		= g_profile.old_counters.pa_input_prim_counter;
	out_part0[VIV_PROF_PART0_PA_OUTPUT_PRIM_COUNTER]
		= g_profile.old_counters.pa_output_prim_counter;
	out_part0[VIV_PROF_PART0_PA_DEPTH_CLIPPED_COUNTER]
		= g_profile.old_counters.pa_depth_clipped_counter;
	out_part0[VIV_PROF_PART0_PA_TRIVIAL_REJECTED_COUNTER]
		= g_profile.old_counters.pa_trivial_rejected_counter;
	out_part0[VIV_PROF_PART0_PA_CULLED_COUNTER]
		= g_profile.old_counters.pa_culled_counter;
	out_part0[VIV_PROF_PART0_PA_NON_IDLE_STARVE_COUNT]
		= g_profile.old_counters.pa_non_idle_starve_count;
	out_part0[VIV_PROF_PART0_PA_STARVE_COUNT]
		= g_profile.old_counters.pa_starve_count; 
	out_part0[VIV_PROF_PART0_PA_STALL_COUNT]
		= g_profile.old_counters.pa_stall_count; 
	out_part0[VIV_PROF_PART0_PA_PROCESS_COUNT]
		= g_profile.old_counters.pa_process_count;

	out_part0[VIV_PROF_PART0_SE_CULLED_TRIANGLE_COUNT]
		= g_profile.old_counters.se_culled_triangle_count;
	out_part0[VIV_PROF_PART0_SE_CULLED_LINES_COUNT]
		= g_profile.old_counters.se_culled_lines_count; 
	out_part0[VIV_PROF_PART0_SE_STARVE_COUNT]
		= g_profile.old_counters.se_starve_count;
	out_part0[VIV_PROF_PART0_SE_STALL_COUNT]
		= g_profile.old_counters.se_stall_count; 
	out_part0[VIV_PROF_PART0_SE_RECEIVE_TRIANGLE_COUNT]
		= g_profile.old_counters.se_receive_triangle_count;
	out_part0[VIV_PROF_PART0_SE_SEND_TRIANGLE_COUNT]
		= g_profile.old_counters.se_send_triangle_count;
	out_part0[VIV_PROF_PART0_SE_RECEIVE_LINES_COUNT]
		= g_profile.old_counters.se_receive_lines_count;
	out_part0[VIV_PROF_PART0_SE_SEND_LINES_COUNT]
		= g_profile.old_counters.se_send_lines_count; 
	out_part0[VIV_PROF_PART0_SE_PROCESS_COUNT]
		= g_profile.old_counters.se_process_count; 
	out_part0[VIV_PROF_PART0_SE_NON_IDLE_STARVE_COUNT]
		= g_profile.old_counters.se_non_idle_starve_count; 

	out_part0[VIV_PROF_PART0_RA_VALID_PIXEL_COUNT]
		= g_profile.old_counters.ra_valid_pixel_count; 
	out_part0[VIV_PROF_PART0_RA_TOTAL_QUAD_COUNT]
		= g_profile.old_counters.ra_total_quad_count; 
	out_part0[VIV_PROF_PART0_RA_VALID_QUAD_COUNT_AFTER_EARLY_Z]
		= g_profile.old_counters.ra_valid_quad_count_after_early_z; 
	out_part0[VIV_PROF_PART0_RA_TOTAL_PRIMITIVE_COUNT]
		= g_profile.old_counters.ra_total_primitive_count; 
	out_part0[VIV_PROF_PART0_RA_PIPE_CACHE_MISS_COUNTER]
		= g_profile.old_counters.ra_pipe_cache_miss_counter; 
	out_part0[VIV_PROF_PART0_RA_PREFETCH_CACHE_MISS_COUNTER]
		= g_profile.old_counters.ra_prefetch_cache_miss_counter; 
	out_part0[VIV_PROF_PART0_RA_EEZ_CULLED_COUNTER]
		= g_profile.old_counters.ra_eez_culled_counter;
	out_part0[VIV_PROF_PART0_RA_NON_IDLE_STARVE_COUNT]
		= g_profile.old_counters.ra_non_idle_starve_count;
	out_part0[VIV_PROF_PART0_RA_STARVE_COUNT]
		= g_profile.old_counters.ra_starve_count;
	out_part0[VIV_PROF_PART0_RA_STALL_COUNT]
		= g_profile.old_counters.ra_stall_count;
	out_part0[VIV_PROF_PART0_RA_PROCESS_COUNT]
		= g_profile.old_counters.ra_process_count;

	out_part0[VIV_PROF_PART0_TX_TOTAL_BILINEAR_REQUESTS]
		= g_profile.old_counters.tx_total_bilinear_requests;
	out_part0[VIV_PROF_PART0_TX_TOTAL_TRILINEAR_REQUESTS]
		= g_profile.old_counters.tx_total_trilinear_requests; 
	out_part0[VIV_PROF_PART0_TX_TOTAL_DISCARDED_TEXTURE_REQUESTS]
		= g_profile.old_counters.tx_total_discarded_texture_requests; 
	out_part0[VIV_PROF_PART0_TX_TOTAL_TEXTURE_REQUESTS]
		= g_profile.old_counters.tx_total_texture_requests;
	out_part0[VIV_PROF_PART0_TX_MEM_READ_COUNT]
		= g_profile.old_counters.tx_mem_read_count;
	out_part0[VIV_PROF_PART0_TX_MEM_READ_IN_8B_COUNT]
		= g_profile.old_counters.tx_mem_read_in_8B_count;
	out_part0[VIV_PROF_PART0_TX_CACHE_MISS_COUNT]
		= g_profile.old_counters.tx_cache_miss_count;
	out_part0[VIV_PROF_PART0_TX_CACHE_HIT_TEXEL_COUNT]
		= g_profile.old_counters.tx_cache_hit_texel_count;
	out_part0[VIV_PROF_PART0_TX_CACHE_MISS_TEXEL_COUNT]
		= g_profile.old_counters.tx_cache_miss_texel_count; 
	out_part0[VIV_PROF_PART0_TX_NON_IDLE_STARVE_COUNT]
		= g_profile.old_counters.tx_non_idle_starve_count; 
	out_part0[VIV_PROF_PART0_TX_STARVE_COUNT]
		= g_profile.old_counters.tx_starve_count;
	out_part0[VIV_PROF_PART0_TX_STALL_COUNT]
		= g_profile.old_counters.tx_stall_count; 
	out_part0[VIV_PROF_PART0_TX_PROCESS_COUNT]
		= g_profile.old_counters.tx_process_count; 

	out_part0[VIV_PROF_PART0_MC_TOTAL_READ_REQ_8B_FROM_PIPELINE]
		= g_profile.old_counters.mc_total_read_req_8B_from_pipeline; 
	out_part0[VIV_PROF_PART0_MC_TOTAL_READ_REQ_8B_FROM_IP]
		= g_profile.old_counters.mc_total_read_req_8B_from_IP; 
	out_part0[VIV_PROF_PART0_MC_TOTAL_WRITE_REQ_8B_FROM_PIPELINE]
		= g_profile.old_counters.mc_total_write_req_8B_from_pipeline; 
	out_part0[VIV_PROF_PART0_MC_AXI_TOTAL_LATENCY]
		= g_profile.old_counters.mc_axi_total_latency; 
	out_part0[VIV_PROF_PART0_MC_AXI_SAMPLE_COUNT]
		= g_profile.old_counters.mc_axi_sample_count; 
	out_part0[VIV_PROF_PART0_MC_AXI_MAX_LATENCY]
		= g_profile.old_counters.mc_axi_max_latency; 
	out_part0[VIV_PROF_PART0_MC_AXI_MIN_LATENCY]
		= g_profile.old_counters.mc_axi_min_latency; 

	out_part0[VIV_PROF_PART0_HI_AXI_CYCLES_READ_REQUEST_STALLED]
		= g_profile.old_counters.hi_axi_cycles_read_request_stalled; 
	out_part0[VIV_PROF_PART0_HI_AXI_CYCLES_WRITE_REQUEST_STALLED]
		= g_profile.old_counters.hi_axi_cycles_write_request_stalled; 
	out_part0[VIV_PROF_PART0_HI_AXI_CYCLES_WRITE_DATA_STALLED]
		= g_profile.old_counters.hi_axi_cycles_write_data_stalled; 

	out_part0[VIV_PROF_PART0_FE_DRAW_COUNT]
		= g_profile.old_counters.fe_draw_count; 
	out_part0[VIV_PROF_PART0_FE_OUT_VERTEX_COUNT]
		= g_profile.old_counters.fe_out_vertex_count; 
	out_part0[VIV_PROF_PART0_FE_STALL_COUNT]
		= g_profile.old_counters.fe_stall_count; 
	out_part0[VIV_PROF_PART0_FE_STARVE_COUNT]
		= g_profile.old_counters.fe_starve_count; 
#else
	(void) out_part0;
#endif
	/* part1 */
	out_part1[VIV_PROF_PART1_GPU_TOTAL_READ_64_BYTES_PER_FRAME] = 
		g_profile.counters.counters_part1.gpuTotalRead64BytesPerFrame;
	out_part1[VIV_PROF_PART1_GPU_TOTAL_WRITE_64_BYTES_PER_FRAME] = 
		g_profile.counters.counters_part1.gpuTotalWrite64BytesPerFrame;

	out_part1[VIV_PROF_PART1_FE_DRAW_COUNT] = 
		g_profile.counters.counters_part1.fe_draw_count;
	out_part1[VIV_PROF_PART1_FE_OUT_VERTEX_COUNT] = 
		g_profile.counters.counters_part1.fe_out_vertex_count;
	out_part1[VIV_PROF_PART1_FE_CACHE_MISS_COUNT] = 
		g_profile.counters.counters_part1.fe_cache_miss_count;
	out_part1[VIV_PROF_PART1_FE_CACHE_LK_COUNT] = 
		g_profile.counters.counters_part1.fe_cache_lk_count;
	out_part1[VIV_PROF_PART1_FE_STALL_COUNT] = 
		g_profile.counters.counters_part1.fe_stall_count;
	out_part1[VIV_PROF_PART1_FE_STARVE_COUNT] = 
		g_profile.counters.counters_part1.fe_starve_count;
	out_part1[VIV_PROF_PART1_FE_PROCESS_COUNT] = 
		g_profile.counters.counters_part1.fe_process_count;

	out_part1[VIV_PROF_PART1_PE_0_PIXEL_COUNT_KILLED_BY_COLOR_PIPE] = 
		g_profile.counters.counters_part1.pe0_pixel_count_killed_by_color_pipe;
	out_part1[VIV_PROF_PART1_PE_0_PIXEL_COUNT_KILLED_BY_DEPTH_PIPE] = 
		g_profile.counters.counters_part1.pe0_pixel_count_killed_by_depth_pipe;
	out_part1[VIV_PROF_PART1_PE_0_PIXEL_COUNT_DRAWN_BY_COLOR_PIPE] = 
		g_profile.counters.counters_part1.pe0_pixel_count_drawn_by_color_pipe;
	out_part1[VIV_PROF_PART1_PE_0_PIXEL_COUNT_DRAWN_BY_DEPTH_PIPE]  = 
		g_profile.counters.counters_part1.pe0_pixel_count_drawn_by_depth_pipe;
	out_part1[VIV_PROF_PART1_PE_1_PIXEL_COUNT_KILLED_BY_COLOR_PIPE] = 
		g_profile.counters.counters_part1.pe1_pixel_count_killed_by_color_pipe;
	out_part1[VIV_PROF_PART1_PE_1_PIXEL_COUNT_KILLED_BY_DEPTH_PIPE] = 
		g_profile.counters.counters_part1.pe1_pixel_count_killed_by_depth_pipe;
	out_part1[VIV_PROF_PART1_PE_1_PIXEL_COUNT_DRAWN_BY_COLOR_PIPE] = 
		g_profile.counters.counters_part1.pe1_pixel_count_drawn_by_color_pipe;
	out_part1[VIV_PROF_PART1_PE_1_PIXEL_COUNT_DRAWN_BY_DEPTH_PIPE] = 
		g_profile.counters.counters_part1.pe1_pixel_count_drawn_by_depth_pipe;

	out_part1[VIV_PROF_PART1_SHADER_CYCLE_COUNT] = 
		g_profile.counters.counters_part1.shader_cycle_count;
	out_part1[VIV_PROF_PART1_VS_SHADER_CYCLE_COUNT] = 
		g_profile.counters.counters_part1.vs_shader_cycle_count;
	out_part1[VIV_PROF_PART1_PS_SHADER_CYCLE_COUNT] = 
		g_profile.counters.counters_part1.ps_shader_cycle_count;
	out_part1[VIV_PROF_PART1_PS_INST_COUNTER] = 
		g_profile.counters.counters_part1.ps_inst_counter;
	out_part1[VIV_PROF_PART1_PS_RENDERED_PIXEL_COUNTER] = 
		g_profile.counters.counters_part1.ps_rendered_pixel_counter;
	out_part1[VIV_PROF_PART1_VS_INST_COUNTER] = 
		g_profile.counters.counters_part1.vs_inst_counter;
	out_part1[VIV_PROF_PART1_VS_RENDERED_VERTICE_COUNTER] = 
		g_profile.counters.counters_part1.vs_rendered_vertice_counter;
	out_part1[VIV_PROF_PART1_VS_BRANCH_INST_COUNTER] = 
		g_profile.counters.counters_part1.vs_branch_inst_counter;
	out_part1[VIV_PROF_PART1_VS_TEXLD_INST_COUNTER] = 
		g_profile.counters.counters_part1.vs_texld_inst_counter;
	out_part1[VIV_PROF_PART1_PS_BRANCH_INST_COUNTER] = 
		g_profile.counters.counters_part1.ps_branch_inst_counter;
	out_part1[VIV_PROF_PART1_PS_TEXLD_INST_COUNTER] = 
		g_profile.counters.counters_part1.ps_texld_inst_counter;
	out_part1[VIV_PROF_PART1_VS_NON_IDLE_STARVE_COUNT] = 
		g_profile.counters.counters_part1.vs_non_idle_starve_count;
	out_part1[VIV_PROF_PART1_VS_STARVE_COUNT] = 
		g_profile.counters.counters_part1.vs_starve_count;
	out_part1[VIV_PROF_PART1_VS_STALL_COUNT] = 
		g_profile.counters.counters_part1.vs_stall_count;
	out_part1[VIV_PROF_PART1_VS_PROCESS_COUNT] = 
		g_profile.counters.counters_part1.vs_process_count;
	out_part1[VIV_PROF_PART1_PS_NON_IDLE_STARVE_COUNT] = 
		g_profile.counters.counters_part1.ps_non_idle_starve_count;
	out_part1[VIV_PROF_PART1_PS_STARVE_COUNT] = 
		g_profile.counters.counters_part1.ps_starve_count;
	out_part1[VIV_PROF_PART1_PS_STALL_COUNT] = 
		g_profile.counters.counters_part1.ps_stall_count;
	out_part1[VIV_PROF_PART1_PS_PROCESS_COUNT] = 
		g_profile.counters.counters_part1.ps_process_count;

	out_part1[VIV_PROF_PART1_PA_INPUT_VTX_COUNTER] = 
		g_profile.counters.counters_part1.pa_input_vtx_counter;
	out_part1[VIV_PROF_PART1_PA_INPUT_PRIM_COUNTER] = 
		g_profile.counters.counters_part1.pa_input_prim_counter;
	out_part1[VIV_PROF_PART1_PA_OUTPUT_PRIM_COUNTER] = 
		g_profile.counters.counters_part1.pa_output_prim_counter;
	out_part1[VIV_PROF_PART1_PA_DEPTH_CLIPPED_COUNTER] = 
		g_profile.counters.counters_part1.pa_depth_clipped_counter;
	out_part1[VIV_PROF_PART1_PA_TRIVIAL_REJECTED_COUNTER] = 
		g_profile.counters.counters_part1.pa_trivial_rejected_counter;
	out_part1[VIV_PROF_PART1_PA_CULLED_PRIM_COUNTER] = 
		g_profile.counters.counters_part1.pa_culled_prim_counter;
	out_part1[VIV_PROF_PART1_PA_DROPED_PRIM_COUNTER] = 
		g_profile.counters.counters_part1.pa_droped_prim_counter;
	out_part1[VIV_PROF_PART1_PA_FRUSTUM_CLIPPED_PRIM_COUNTER] = 
		g_profile.counters.counters_part1.pa_frustum_clipped_prim_counter;
	out_part1[VIV_PROF_PART1_PA_FRUSTUM_CLIPDROPED_PRIM_COUNTER] = 
		g_profile.counters.counters_part1.pa_frustum_clipdroped_prim_counter;
	out_part1[VIV_PROF_PART1_PA_NON_IDLE_STARVE_COUNT] = 
		g_profile.counters.counters_part1.pa_non_idle_starve_count;
	out_part1[VIV_PROF_PART1_PA_STARVE_COUNT] = 
		g_profile.counters.counters_part1.pa_starve_count;
	out_part1[VIV_PROF_PART1_PA_STALL_COUNT] = 
		g_profile.counters.counters_part1.pa_stall_count;
	out_part1[VIV_PROF_PART1_PA_PROCESS_COUNT] = 
		g_profile.counters.counters_part1.pa_process_count;

	out_part1[VIV_PROF_PART1_SE_CULLED_TRIANGLE_COUNT] = 
		g_profile.counters.counters_part1.se_culled_triangle_count;
	out_part1[VIV_PROF_PART1_SE_CULLED_LINES_COUNT]  = 
		g_profile.counters.counters_part1.se_culled_lines_count;
	out_part1[VIV_PROF_PART1_SE_CLIPPED_TRIANGLE_COUNT] = 
		g_profile.counters.counters_part1.se_clipped_triangle_count;
	out_part1[VIV_PROF_PART1_SE_CLIPPED_LINE_COUNT] = 
		g_profile.counters.counters_part1.se_clipped_line_count;
	out_part1[VIV_PROF_PART1_SE_STARVE_COUNT] = 
		g_profile.counters.counters_part1.se_starve_count;
	out_part1[VIV_PROF_PART1_SE_STALL_COUNT] = 
		g_profile.counters.counters_part1.se_stall_count;
	out_part1[VIV_PROF_PART1_SE_RECEIVE_TRIANGLE_COUNT] = 
		g_profile.counters.counters_part1.se_receive_triangle_count;
	out_part1[VIV_PROF_PART1_SE_SEND_TRIANGLE_COUNT] = 
		g_profile.counters.counters_part1.se_send_triangle_count;
	out_part1[VIV_PROF_PART1_SE_RECEIVE_LINES_COUNT] = 
		g_profile.counters.counters_part1.se_receive_lines_count;
	out_part1[VIV_PROF_PART1_SE_SEND_LINES_COUNT] = 
		g_profile.counters.counters_part1.se_send_lines_count;
	out_part1[VIV_PROF_PART1_SE_PROCESS_COUNT] = 
		g_profile.counters.counters_part1.se_process_count;
	out_part1[VIV_PROF_PART1_SE_TRIVIAL_REJECTED_LINE_COUNT] = 
		g_profile.counters.counters_part1.se_trivial_rejected_line_count;
	out_part1[VIV_PROF_PART1_SE_NON_IDLE_STARVE_COUNT] = 
		g_profile.counters.counters_part1.se_non_idle_starve_count;

	out_part1[VIV_PROF_PART1_RA_INPUT_PRIM_COUNT] = 
		g_profile.counters.counters_part1.ra_input_prim_count;
	out_part1[VIV_PROF_PART1_RA_TOTAL_QUAD_COUNT] = 
		g_profile.counters.counters_part1.ra_total_quad_count;
	out_part1[VIV_PROF_PART1_RA_VALID_QUAD_COUNT_AFTER_EARLY_Z] 
		= g_profile.counters.counters_part1.ra_valid_quad_count_after_early_z;
	out_part1[VIV_PROF_PART1_RA_VALID_PIXEL_COUNT_TO_RENDER] = 
		g_profile.counters.counters_part1.ra_valid_pixel_count_to_render;
	out_part1[VIV_PROF_PART1_RA_OUTPUT_VALID_QUAD_COUNT] = 
		g_profile.counters.counters_part1.ra_output_valid_quad_count;
	out_part1[VIV_PROF_PART1_RA_OUTPUT_VALID_PIXEL_COUNT] = 
		g_profile.counters.counters_part1.ra_output_valid_pixel_count;
	out_part1[VIV_PROF_PART1_RA_PIPE_CACHE_MISS_COUNTER] = 
		g_profile.counters.counters_part1.ra_pipe_cache_miss_counter;
	out_part1[VIV_PROF_PART1_RA_PIPE_HZ_CACHE_MISS_COUNTER] = 
		g_profile.counters.counters_part1.ra_pipe_hz_cache_miss_counter;
	out_part1[VIV_PROF_PART1_RA_PREFETCH_CACHE_MISS_COUNTER] = 
		g_profile.counters.counters_part1.ra_prefetch_cache_miss_counter;
	out_part1[VIV_PROF_PART1_RA_PREFETCH_HZ_CACHE_MISS_COUNTER] = 
		g_profile.counters.counters_part1.ra_prefetch_hz_cache_miss_counter;
	out_part1[VIV_PROF_PART1_RA_EEZ_CULLED_COUNTER] = 
		g_profile.counters.counters_part1.ra_eez_culled_counter;
	out_part1[VIV_PROF_PART1_RA_NON_IDLE_STARVE_COUNT] = 
		g_profile.counters.counters_part1.ra_non_idle_starve_count;
	out_part1[VIV_PROF_PART1_RA_STARVE_COUNT] = 
		g_profile.counters.counters_part1.ra_starve_count;
	out_part1[VIV_PROF_PART1_RA_STALL_COUNT] = 
		g_profile.counters.counters_part1.ra_stall_count;
	out_part1[VIV_PROF_PART1_RA_PROCESS_COUNT] = 
		g_profile.counters.counters_part1.ra_process_count;

	out_part1[VIV_PROF_PART1_TX_TOTAL_BILINEAR_REQUESTS] = 
		g_profile.counters.counters_part1.tx_total_bilinear_requests;
	out_part1[VIV_PROF_PART1_TX_TOTAL_TRILINEAR_REQUESTS] = 
		g_profile.counters.counters_part1.tx_total_trilinear_requests;
	out_part1[VIV_PROF_PART1_TX_TOTAL_DISCARDED_TEXTURE_REQUESTS] = 
		g_profile.counters.counters_part1.tx_total_discarded_texture_requests;
	out_part1[VIV_PROF_PART1_TX_TOTAL_TEXTURE_REQUESTS] = 
		g_profile.counters.counters_part1.tx_total_texture_requests;
	out_part1[VIV_PROF_PART1_TX_MC0_MISS_COUNT] = 
		g_profile.counters.counters_part1.tx_mc0_miss_count;
	out_part1[VIV_PROF_PART1_TX_MC0_REQUEST_BYTE_COUNT] = 
		g_profile.counters.counters_part1.tx_mc0_request_byte_count;
	out_part1[VIV_PROF_PART1_TX_MC1_MISS_COUNT] = 
		g_profile.counters.counters_part1.tx_mc1_miss_count;
	out_part1[VIV_PROF_PART1_TX_MC1_REQUEST_BYTE_COUNT] = 
		g_profile.counters.counters_part1.tx_mc1_request_byte_count;
	out_part1[VIV_PROF_PART1_TX_NON_IDLE_STARVE_COUNT] = 
		g_profile.counters.counters_part1.tx_non_idle_starve_count;
	out_part1[VIV_PROF_PART1_TX_STARVE_COUNT] = 
		g_profile.counters.counters_part1.tx_starve_count;
	out_part1[VIV_PROF_PART1_TX_STALL_COUNT] = 
		g_profile.counters.counters_part1.tx_stall_count;
	out_part1[VIV_PROF_PART1_TX_PROCESS_COUNT] = 
		g_profile.counters.counters_part1.tx_process_count;

	/* part2 */
	out_part2[VIV_PROF_PART2_MCC_TOTAL_READ_REQ_8B_FROM_COLORPIPE] = 
		g_profile.counters.counters_part2.mcc_total_read_req_8B_from_colorpipe;
	out_part2[VIV_PROF_PART2_MCC_TOTAL_READ_REQ_8B_SENTOUT_FROM_COLORPIPE] = 
		g_profile.counters.counters_part2.mcc_total_read_req_8B_sentout_from_colorpipe;
	out_part2[VIV_PROF_PART2_MCC_TOTAL_WRITE_REQ_8B_FROM_COLORPIPE] = 
		g_profile.counters.counters_part2.mcc_total_write_req_8B_from_colorpipe;
	out_part2[VIV_PROF_PART2_MCC_TOTAL_READ_REQ_SENTOUT_FROM_COLORPIPE] = 
		g_profile.counters.counters_part2.mcc_total_read_req_sentout_from_colorpipe;
	out_part2[VIV_PROF_PART2_MCC_TOTAL_WRITE_REQ_FROM_COLORPIPE] = 
		g_profile.counters.counters_part2.mcc_total_write_req_from_colorpipe;
	out_part2[VIV_PROF_PART2_MCC_TOTAL_READ_REQ_8B_FROM_DEPTHPIPE] = 
		g_profile.counters.counters_part2.mcc_total_read_req_8B_from_depthpipe;
	out_part2[VIV_PROF_PART2_MCC_TOTAL_READ_REQ_8B_SENTOUT_FROM_DEPTHPIPE] = 
		g_profile.counters.counters_part2.mcc_total_read_req_8B_sentout_from_depthpipe;
	out_part2[VIV_PROF_PART2_MCC_TOTAL_WRITE_REQ_8B_FROM_DEPTHPIPE] = 
		g_profile.counters.counters_part2.mcc_total_write_req_8B_from_depthpipe;
	out_part2[VIV_PROF_PART2_MCC_TOTAL_READ_REQ_SENTOUT_FROM_DEPTHPIPE] = 
		g_profile.counters.counters_part2.mcc_total_read_req_sentout_from_depthpipe;
	out_part2[VIV_PROF_PART2_MCC_TOTAL_WRITE_REQ_FROM_DEPTHPIPE] = 
		g_profile.counters.counters_part2.mcc_total_write_req_from_depthpipe;
	out_part2[VIV_PROF_PART2_MCC_TOTAL_READ_REQ_8B_FROM_OTHERS] = 
		g_profile.counters.counters_part2.mcc_total_read_req_8B_from_others;
	out_part2[VIV_PROF_PART2_MCC_TOTAL_WRITE_REQ_8B_FROM_OTHERS] = 
		g_profile.counters.counters_part2.mcc_total_write_req_8B_from_others;
	out_part2[VIV_PROF_PART2_MCC_TOTAL_READ_REQ_FROM_OTHERS] = 
		g_profile.counters.counters_part2.mcc_total_read_req_from_others;
	out_part2[VIV_PROF_PART2_MCC_TOTAL_WRITE_REQ_FROM_OTHERS] = 
		g_profile.counters.counters_part2.mcc_total_write_req_from_others;
	out_part2[VIV_PROF_PART2_MCC_AXI_TOTAL_LATENCY] = 
		g_profile.counters.counters_part2.mcc_axi_total_latency;
	out_part2[VIV_PROF_PART2_MCC_AXI_SAMPLE_COUNT] = 
		g_profile.counters.counters_part2.mcc_axi_sample_count;
	out_part2[VIV_PROF_PART2_MCC_AXI_MAX_LATENCY] = 
		g_profile.counters.counters_part2.mcc_axi_max_latency;
	out_part2[VIV_PROF_PART2_MCC_AXI_MIN_LATENCY] = 
		g_profile.counters.counters_part2.mcc_axi_min_latency;

	out_part2[VIV_PROF_PART2_MCZ_TOTAL_READ_REQ_8B_FROM_COLORPIPE] = 
		g_profile.counters.counters_part2.mcz_total_read_req_8B_from_colorpipe;
	out_part2[VIV_PROF_PART2_MCZ_TOTAL_READ_REQ_8B_SENTOUT_FROM_COLORPIPE] = 
		g_profile.counters.counters_part2.mcz_total_read_req_8B_sentout_from_colorpipe;
	out_part2[VIV_PROF_PART2_MCZ_TOTAL_WRITE_REQ_8B_FROM_COLORPIPE] = 
		g_profile.counters.counters_part2.mcz_total_write_req_8B_from_colorpipe;
	out_part2[VIV_PROF_PART2_MCZ_TOTAL_READ_REQ_SENTOUT_FROM_COLORPIPE] = 
		g_profile.counters.counters_part2.mcz_total_read_req_sentout_from_colorpipe;
	out_part2[VIV_PROF_PART2_MCZ_TOTAL_WRITE_REQ_FROM_COLORPIPE] = 
		g_profile.counters.counters_part2.mcz_total_write_req_from_colorpipe;
	out_part2[VIV_PROF_PART2_MCZ_TOTAL_READ_REQ_8B_FROM_DEPTHPIPE] = 
		g_profile.counters.counters_part2.mcz_total_read_req_8B_from_depthpipe;
	out_part2[VIV_PROF_PART2_MCZ_TOTAL_READ_REQ_8B_SENTOUT_FROM_DEPTHPIPE] = 
		g_profile.counters.counters_part2.mcz_total_read_req_8B_sentout_from_depthpipe;
	out_part2[VIV_PROF_PART2_MCZ_TOTAL_WRITE_REQ_8B_FROM_DEPTHPIPE] = 
		g_profile.counters.counters_part2.mcz_total_write_req_8B_from_depthpipe;
	out_part2[VIV_PROF_PART2_MCZ_TOTAL_READ_REQ_SENTOUT_FROM_DEPTHPIPE] = 
		g_profile.counters.counters_part2.mcz_total_read_req_sentout_from_depthpipe;
	out_part2[VIV_PROF_PART2_MCZ_TOTAL_WRITE_REQ_FROM_DEPTHPIPE] = 
		g_profile.counters.counters_part2.mcz_total_write_req_from_depthpipe;
	out_part2[VIV_PROF_PART2_MCZ_TOTAL_READ_REQ_8B_FROM_OTHERS] = 
		g_profile.counters.counters_part2.mcz_total_read_req_8B_from_others;
	out_part2[VIV_PROF_PART2_MCZ_TOTAL_WRITE_REQ_8B_FROM_OTHERS] = 
		g_profile.counters.counters_part2.mcz_total_write_req_8B_from_others;
	out_part2[VIV_PROF_PART2_MCZ_TOTAL_READ_REQ_FROM_OTHERS] = 
		g_profile.counters.counters_part2.mcz_total_read_req_from_others;
	out_part2[VIV_PROF_PART2_MCZ_TOTAL_WRITE_REQ_FROM_OTHERS] = 
		g_profile.counters.counters_part2.mcz_total_write_req_from_others;

	out_part2[VIV_PROF_PART2_MCZ_AXI_TOTAL_LATENCY] = 
		g_profile.counters.counters_part2.mcz_axi_total_latency;
	out_part2[VIV_PROF_PART2_MCZ_AXI_SAMPLE_COUNT] = 
		g_profile.counters.counters_part2.mcz_axi_sample_count;
	out_part2[VIV_PROF_PART2_MCZ_AXI_MAX_LATENCY] = 
		g_profile.counters.counters_part2.mcz_axi_max_latency;
	out_part2[VIV_PROF_PART2_MCZ_AXI_MIN_LATENCY] = 
		g_profile.counters.counters_part2.mcz_axi_min_latency;

	out_part2[VIV_PROF_PART2_HI0_TOTAL_READ_8B_COUNT] =
		g_profile.counters.counters_part2.hi0_total_read_8B_count;
	out_part2[VIV_PROF_PART2_HI0_TOTAL_WRITE_8B_COUNT] =
		g_profile.counters.counters_part2.hi0_total_write_8B_count;
	out_part2[VIV_PROF_PART2_HI0_TOTAL_READ_REQUEST_COUNT] =
		g_profile.counters.counters_part2.hi0_total_read_request_count;
	out_part2[VIV_PROF_PART2_HI0_TOTAL_WRITE_REQUEST_COUNT] =
		g_profile.counters.counters_part2.hi0_total_write_request_count;
	out_part2[VIV_PROF_PART2_HI0_AXI_CYCLES_READ_REQUEST_STALLED] =
		g_profile.counters.counters_part2.hi0_axi_cycles_read_request_stalled;
	out_part2[VIV_PROF_PART2_HI0_AXI_CYCLES_WRITE_REQUEST_STALLED] =
		g_profile.counters.counters_part2.hi0_axi_cycles_write_request_stalled;
	out_part2[VIV_PROF_PART2_HI0_AXI_CYCLES_WRITE_DATA_STALLED] =
		g_profile.counters.counters_part2.hi0_axi_cycles_write_data_stalled;
	out_part2[VIV_PROF_PART2_HI1_TOTAL_READ_8B_COUNT] =
		g_profile.counters.counters_part2.hi1_total_read_8B_count;
	out_part2[VIV_PROF_PART2_HI1_TOTAL_WRITE_8B_COUNT] =
		g_profile.counters.counters_part2.hi1_total_write_8B_count;
	out_part2[VIV_PROF_PART2_HI1_TOTAL_READ_REQUEST_COUNT] =
		g_profile.counters.counters_part2.hi1_total_read_request_count;
	out_part2[VIV_PROF_PART2_HI1_TOTAL_WRITE_REQUEST_COUNT] =
		g_profile.counters.counters_part2.hi1_total_write_request_count;
	out_part2[VIV_PROF_PART2_HI1_AXI_CYCLES_READ_REQUEST_STALLED] = 
		g_profile.counters.counters_part2.hi1_axi_cycles_read_request_stalled;
	out_part2[VIV_PROF_PART2_HI1_AXI_CYCLES_WRITE_REQUEST_STALLED] = 
		g_profile.counters.counters_part2.hi1_axi_cycles_write_request_stalled;
	out_part2[VIV_PROF_PART2_HI1_AXI_CYCLES_WRITE_DATA_STALLED] = 
		g_profile.counters.counters_part2.hi1_axi_cycles_write_data_stalled;
	out_part2[VIV_PROF_PART2_HI_TOTAL_CYCLE_COUNT] = 
		g_profile.counters.counters_part2.hi_total_cycle_count;
	out_part2[VIV_PROF_PART2_HI_TOTAL_IDLE_CYCLE_COUNT] = 
		g_profile.counters.counters_part2.hi_total_idle_cycle_count;
	out_part2[VIV_PROF_PART2_HI_TOTAL_READ_8B_COUNT] = 
		g_profile.counters.counters_part2.hi_total_read_8B_count;
	out_part2[VIV_PROF_PART2_HI_TOTAL_WRITE_8B_COUNT] = 
		g_profile.counters.counters_part2.hi_total_write_8B_count;

	out_part2[VIV_PROF_PART2_L2_TOTAL_AXI0_READ_REQUEST_COUNT] =
		g_profile.counters.counters_part2.l2_total_axi0_read_request_count;
	out_part2[VIV_PROF_PART2_L2_TOTAL_AXI1_READ_REQUEST_COUNT] =
		g_profile.counters.counters_part2.l2_total_axi1_read_request_count;
	out_part2[VIV_PROF_PART2_L2_TOTAL_AXI0_WRITE_REQUEST_COUNT] =
		g_profile.counters.counters_part2.l2_total_axi0_write_request_count;
	out_part2[VIV_PROF_PART2_L2_TOTAL_AXI1_WRITE_REQUEST_COUNT] =
		g_profile.counters.counters_part2.l2_total_axi1_write_request_count;
	out_part2[VIV_PROF_PART2_L2_TOTAL_READ_TRANSACTIONS_REQUEST_BY_AXI0] =
		g_profile.counters.counters_part2.l2_total_read_transactions_request_by_axi0;
	out_part2[VIV_PROF_PART2_L2_TOTAL_READ_TRANSACTIONS_REQUEST_BY_AXI1] =
		g_profile.counters.counters_part2.l2_total_read_transactions_request_by_axi1;
	out_part2[VIV_PROF_PART2_L2_TOTAL_WRITE_TRANSACTIONS_REQUEST_BY_AXI0] =
		g_profile.counters.counters_part2.l2_total_write_transactions_request_by_axi0;
	out_part2[VIV_PROF_PART2_L2_TOTAL_WRITE_TRANSACTIONS_REQUEST_BY_AXI1] =
		g_profile.counters.counters_part2.l2_total_write_transactions_request_by_axi1;
	out_part2[VIV_PROF_PART2_L2_AXI0_MINMAX_LATENCY] =
		g_profile.counters.counters_part2.l2_axi0_minmax_latency;
	out_part2[VIV_PROF_PART2_L2_AXI0_MIN_LATENCY] =
		g_profile.counters.counters_part2.l2_axi0_min_latency;
	out_part2[VIV_PROF_PART2_L2_AXI0_MAX_LATENCY] =
		g_profile.counters.counters_part2.l2_axi0_max_latency;
	out_part2[VIV_PROF_PART2_L2_AXI0_TOTAL_LATENCY] =
		g_profile.counters.counters_part2.l2_axi0_total_latency;
	out_part2[VIV_PROF_PART2_L2_AXI0_TOTAL_REQUEST_COUNT] =
		g_profile.counters.counters_part2.l2_axi0_total_request_count;
	out_part2[VIV_PROF_PART2_L2_AXI1_MINMAX_LATENCY] =
		g_profile.counters.counters_part2.l2_axi1_minmax_latency;
	out_part2[VIV_PROF_PART2_L2_AXI1_MIN_LATENCY] =
		g_profile.counters.counters_part2.l2_axi1_min_latency;
	out_part2[VIV_PROF_PART2_L2_AXI1_MAX_LATENCY] =
		g_profile.counters.counters_part2.l2_axi1_max_latency;
	out_part2[VIV_PROF_PART2_L2_AXI1_TOTAL_LATENCY] =
		g_profile.counters.counters_part2.l2_axi1_total_latency;
	out_part2[VIV_PROF_PART2_L2_AXI1_TOTAL_REQUEST_COUNT] =
		g_profile.counters.counters_part2.l2_axi1_total_request_count;

	return 0;
}

int
vivante_profiler_read_counters_2d(struct vivante_conn *conn, uint32_t *out)
{
	int err;
#if (gcvVERSION_MAJOR==6)&&(gcvVERSION_MINOR>=4)
  struct _gcsHAL_PROFILER_INTERFACE  id = {};
#else
  struct _gcsHAL_INTERFACE id = {};
#endif
	struct _gcs2D_PROFILE *counters;

	id.command = gcvHAL_PROFILE_REGISTERS_2D;
#if (gcvVERSION_MAJOR==6)&&(gcvVERSION_MINOR>=4)
  err = vivante_profile_ioctl(conn, &id);
#else
	err = vivante_ioctl(conn, &id);
#endif
	if (err < 0)
		return err;

	counters =
		(struct _gcs2D_PROFILE *) &id.u.RegisterProfileData2D.hwProfile2D;

	out[VIV_PROF_GPU_CYCLES_COUNTER] = counters->cycleCount;
	out[VIV_PROF_PE_PIXELS_RENDERED_2D] = counters->pixelsRendered;

	return 0;
}

void
vivante_profiler_dump_3d_counters(FILE *fp, 
				  enum vivante_profiler_type_counter type, 
				  uint32_t *counters, bool dump_empty)
{
	uint32_t i;

	for (i = 0; i < vivante_profiler_get_num_counters(type); i++) {

		struct vivante_profiler_counter_info *info = 
			vivante_profiler_get_counter_info(type, i);

		/* only dump if theres something recorded */
		if (dump_empty) {
			dfprintf(fp, "%s=%u\n", info->description, counters[i]);
		} else {
			if (counters[i]) {
				dfprintf(fp, "%s=%u\n", info->description, counters[i]);
			}
		}
	}
}

int
vivante_profiler_reset_counters(struct vivante_conn *conn, bool val)
{
#if (gcvVERSION_MAJOR==6)&&(gcvVERSION_MINOR>=4)
  struct _gcsHAL_PROFILER_INTERFACE  id = {};
#else
  struct _gcsHAL_INTERFACE id = {};
#endif
	int err;

#if (gcvVERSION_MAJOR==6)&&(gcvVERSION_MINOR<=2)&&(gcvVERSION_PATCH<4)
	id.command = gcvHAL_READ_PROFILER_NEW_REGISTER_SETTING;
#else
	id.command = gcvHAL_READ_PROFILER_REGISTER_SETTING;
#endif

	if (val) {
		id.u.SetProfilerRegisterClear.bclear = gcvTRUE;
	} else {
		id.u.SetProfilerRegisterClear.bclear = gcvFALSE;
	}

#if (gcvVERSION_MAJOR==6)&&(gcvVERSION_MINOR>=4)
if ((err = vivante_profile_ioctl(conn, &id)) != gcvSTATUS_OK) {
 return -1;
}
#else
	if ((err = vivante_ioctl(conn, &id)) != gcvSTATUS_OK) {
		return -1;
	}

#endif
	return 0;
}

static int
__vivante_profiler_set(struct vivante_conn *conn, bool val)
{
#if (gcvVERSION_MAJOR==6)&&(gcvVERSION_MINOR>=4)
  struct _gcsHAL_PROFILER_INTERFACE  id = {};
#else
  struct _gcsHAL_INTERFACE id = {};
#endif
	int err;

	id.command = gcvHAL_SET_PROFILE_SETTING;
	if (val) {
		id.u.SetProfileSetting.enable = gcvTRUE;
	} else {
		id.u.SetProfileSetting.enable = gcvFALSE;
	}

#if (gcvVERSION_MAJOR==6)&&(gcvVERSION_MINOR>=4)
	#if((gcvVERSION_MINOR>4) || (gcvVERSION_MINOR ==4 && gcvVERSION_PATCH>=11))
		id.ignoreTLS = gcvFALSE;
		id.u.SetProfileSetting.profileMode = gcvPROFILER_PROBE_MODE;
		id.u.SetProfileSetting.probeMode = gcvPROFILER_GPU_PROBE;
	#endif
 if ((err = vivante_profile_ioctl(conn, &id)) != gcvSTATUS_OK) {
    return -1;
}

#else
	if ((err = vivante_ioctl(conn, &id)) != gcvSTATUS_OK) {
		return -1;
	}
#endif

	return 0;
}


static int
__vivante_profiler_set_sync_mode(struct vivante_conn *conn, bool val)
{
#if (gcvVERSION_MAJOR==6)&&(gcvVERSION_MINOR>=4)
  struct _gcsHAL_PROFILER_INTERFACE  id = {};
#else
  struct _gcsHAL_INTERFACE id = {};
#endif
	int err;

	id.command = gcvHAL_SET_PROFILE_SETTING;
	id.u.SetProfileSetting.enable = gcvTRUE;
#if (gcvVERSION_MAJOR==6)&&(gcvVERSION_MINOR<=2)&&(gcvVERSION_PATCH<4)
	if (val) {
		id.u.SetProfileSetting.syncMode = gcvTRUE;
	} else {
		id.u.SetProfileSetting.syncMode = gcvFALSE;
	}
#else
	if (val) {
		id.u.SetProfileSetting.enable = gcvTRUE;
	} else {
		id.u.SetProfileSetting.enable = gcvFALSE;
	}
#endif

#if (gcvVERSION_MAJOR==6)&&(gcvVERSION_MINOR>=4)
	#if((gcvVERSION_MINOR>4) || (gcvVERSION_MINOR ==4 && gcvVERSION_PATCH>=11))
		id.ignoreTLS = gcvFALSE;
		id.u.SetProfileSetting.profileMode = gcvPROFILER_PROBE_MODE;
		id.u.SetProfileSetting.probeMode = gcvPROFILER_GPU_PROBE;
	#endif
 if ((err = vivante_profile_ioctl(conn, &id)) != gcvSTATUS_OK) {
     return -1;
}
#else
	if ((err = vivante_ioctl(conn, &id)) != gcvSTATUS_OK) {
		return -1;
	}
#endif

	return 0;
}

int
vivante_profiler_set_sync_mode_disable(struct vivante_conn *conn)
{
	return __vivante_profiler_set_sync_mode(conn, gcvFALSE);
}

int
vivante_profiler_set_sync_mode_enable(struct vivante_conn *conn)
{
	return __vivante_profiler_set_sync_mode(conn, gcvTRUE);
}


int
vivante_profiler_stop(struct vivante_conn *conn)
{

	return vivante_profiler_set_sync_mode_disable(conn);
}

int
vivante_profiler_start(struct vivante_conn *conn)
{
	return vivante_profiler_set_sync_mode_enable(conn);
}

int
vivante_profiler_enable(struct vivante_conn *conn)
{
	int err;

#if !defined __QNXTO__ && !defined __QNX__
	err = vivante_power_management_disable(conn);
	if (err < 0)
		return -1;
#endif

	err = __vivante_profiler_set(conn, gcvTRUE);
	if (err < 0)
		return -1;

	return 0;
}

int
vivante_profiler_enable_with_ctx(uint32_t ctx, struct vivante_conn *conn)
{

	int err;

#if !defined __QNXTO__ && !defined __QNX__
	err = vivante_power_management_disable(conn);
	if (err < 0)
		return -1;

#endif
	err = __vivante_profiler_set(conn, gcvTRUE);
	if (err < 0)
		return -1;

	/* this is the program we are tracking/tracing */
	err = vivante_context_set(conn, ctx);
	if (err < 0)
		return -1;

	return 0;
}

int
vivante_profiler_disable(struct vivante_conn *conn)
{
#if !defined __QNXTO__ && !defined __QNX__
	int err;

	err = vivante_power_management_enable(conn);
	if (err < 0)
		return -1;
#endif
	return __vivante_profiler_set(conn, gcvFALSE);
}

int
vivante_profiler_trace_start(struct vivante_conn *conn, uint32_t ctx)
{
	int err;

#if defined __QNXTO__ || defined __QNX__
	err = vivante_power_management_disable(conn);
	if (err < 0)
		return -1;
#endif
	err = vivante_profiler_enable(conn);
	if (err < 0)
		return -1;

	/* this is the program we are tracking/tracing */
	err = vivante_context_set(conn, ctx);
	if (err < 0)
		return -1;

	return 0;
}

int
vivante_profiler_trace_stop(struct vivante_conn *conn)
{
	int err = vivante_profiler_disable(conn);
	if (err < 0)
		return -1;

	return 0;
}

#ifdef __linux__
int
vivante_profiler_check_profiler_is_enabled(int *profiler_state)
{
#if (gcvVERSION_MAJOR>6) || ( (gcvVERSION_MAJOR==6)&&(gcvVERSION_MINOR>=4)&&(gcvVERSION_PATCH>=3) &&(gcvVERSION_BUILD >= 305572) )
	*profiler_state = 0;
	return 0;
#else
	FILE *fp = NULL;
	int val = 0;

	static const char gpu_profiler_path[] =
		"/sys/module/galcore/parameters/gpuProfiler";

	static const char gpu_power_path[] =
		"/sys/module/galcore/parameters/powerManagement";

	fp = fopen(gpu_profiler_path, "r");
	int r = fscanf(fp, "%d", &val);
	(void) r;

	if (val == 0) {
		fclose(fp);
		*profiler_state = -1;
		return -1;
	}

	fclose(fp);

	fp = fopen(gpu_power_path, "r");
	r = fscanf(fp, "%d", &val);
	(void) r;
	if (val == 1) {
		fclose(fp);
		*profiler_state = -2;
		return -1;
	}

	fclose(fp);
	*profiler_state = 0;
	return 0;

#endif
}
#else
int
vivante_profiler_check_profiler_is_enabled(int *profiler_state) 
{
	/* FIXME: 
	 * please implement under __QNXTO__
	 */
	*profiler_state = 0;
	return 0;
}
#endif

int
vivante_profiler_get_frame_info(struct vivante_conn *conn, void *frame_info)
{
	struct _gcsHAL_INTERFACE id = {};
	int err;

	id.command = gcvHAL_GET_FRAME_INFO;
	id.ignoreTLS = gcvFALSE;
	id.u.GetFrameInfo.frameInfo = (uint64_t) (uintptr_t) frame_info;

	if ((err = vivante_ioctl(conn, &id)) != gcvSTATUS_OK) {
		return -1;
	}

	return 0;
}

#endif
