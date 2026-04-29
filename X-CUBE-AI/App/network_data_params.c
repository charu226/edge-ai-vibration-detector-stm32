/**
  ******************************************************************************
  * @file    network_data_params.c
  * @author  AST Embedded Analytics Research Platform
  * @date    2026-03-11T22:57:37+0530
  * @brief   AI Tool Automatic Code Generator for Embedded NN computing
  ******************************************************************************
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  ******************************************************************************
  */

#include "network_data_params.h"


/**  Activations Section  ****************************************************/
ai_handle g_network_activations_table[1 + 2] = {
  AI_HANDLE_PTR(AI_MAGIC_MARKER),
  AI_HANDLE_PTR(NULL),
  AI_HANDLE_PTR(AI_MAGIC_MARKER),
};




/**  Weights Section  ********************************************************/
AI_ALIGNED(32)
const ai_u64 s_network_weights_array_u64[25] = {
  0x3f92c14d3f8a35b8U, 0xbefde7bd3d9163f7U, 0x3ed28168be62c00dU, 0xbe4212bebe152cb9U,
  0x3e3b01143f866ac4U, 0xbfa94ed73c01869fU, 0x3f865c893fcad5c2U, 0xbecf36873f2a3d8fU,
  0xbeac1d97be1df359U, 0xbd8f28c23edcdb57U, 0xbfb7fabebfc40ccdU, 0x3f0b23e7bf6974b2U,
  0xbfbf05a4bf8ebc75U, 0x3f547d15bf7d0899U, 0xbe88107d3d00a1ebU, 0xbe1fafa53e7e7fb2U,
  0xbebc22dd3f8771e7U, 0x3fe235723e9c3ba7U, 0x3de036ebbeb7736fU, 0xbe6d717a3db637a4U,
  0xbde0b3b84024bbfcU, 0x3febe0333f4b0d44U, 0xbfc7ed1c3e612fa7U, 0xbe2ce346c03352d4U,
  0x3eca7730U,
};


ai_handle g_network_weights_table[1 + 2] = {
  AI_HANDLE_PTR(AI_MAGIC_MARKER),
  AI_HANDLE_PTR(s_network_weights_array_u64),
  AI_HANDLE_PTR(AI_MAGIC_MARKER),
};

