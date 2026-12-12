#pragma once
// clang-format off

#include "nipe/inst_table.hpp"

namespace cps {
namespace nipe {
namespace npuv2 {

class Npuv2InstTable final : public InstTable {
public:
  // instruction category enum
  enum InstCategoryEnum {
    INST_CATEGORY_MIN = 0,
    INST_CATEGORY_SYSTEM = INST_CATEGORY_MIN,
    INST_CATEGORY_LOAD,
    INST_CATEGORY_SAVE,
    INST_CATEGORY_CONV,
    INST_CATEGORY_MISC,
    INST_CATEGORY_MAX,
  }; // enum InstCategoryEnum

  // instruction type enum
  enum InstTypeEnum {
    INST_TYPE_MIN = 0,
    INST_TYPE_FINISH = INST_TYPE_MIN, // 0
    INST_TYPE_SYNC, // 1
    INST_TYPE_SYNCCFG0, // 2
    INST_TYPE_DUMPGLBMEM, // 3
    INST_TYPE_DUMPLOCMEM, // 4
    INST_TYPE_LOAD, // 5
    INST_TYPE_LOADCFG0, // 6
    INST_TYPE_LOADCFG1, // 7
    INST_TYPE_SAVE, // 8
    INST_TYPE_SAVECFG0, // 9
    INST_TYPE_CONV, // 10
    INST_TYPE_CONVCFG0, // 11
    INST_TYPE_CONVCFG1, // 12
    INST_TYPE_CONVCFG2, // 13
    INST_TYPE_CONVCFG3, // 14
    INST_TYPE_CONVCFG4, // 15
    INST_TYPE_DWPOOL, // 16
    INST_TYPE_ELEACT, // 17
    INST_TYPE_DWPOOLCFG0, // 18
    INST_TYPE_DWPOOLCFG1, // 19
    INST_TYPE_DWPOOLCFG2, // 20
    INST_TYPE_ELEACTCFG0, // 21
    INST_TYPE_ELEACTCFG1, // 22
    INST_TYPE_ELEACTCFG2, // 23
    INST_TYPE_FAKESYS, // 24
    INST_TYPE_FAKELOAD, // 25
    INST_TYPE_FAKESAVE, // 26
    INST_TYPE_FAKECONV, // 27
    INST_TYPE_FAKEMISC, // 28
    INST_TYPE_MAX, // 29
  };// enum InstTypeEnum

  // instruction word numbers
  enum InstWordNumberEnum {
    FINISH_INST_WORD_NUM = 1, // 0
    SYNC_INST_WORD_NUM = 1, // 1
    SYNCCFG0_INST_WORD_NUM = 1, // 2
    DUMPGLBMEM_INST_WORD_NUM = 1, // 3
    DUMPLOCMEM_INST_WORD_NUM = 1, // 4
    LOAD_INST_WORD_NUM = 1, // 5
    LOADCFG0_INST_WORD_NUM = 1, // 6
    LOADCFG1_INST_WORD_NUM = 1, // 7
    SAVE_INST_WORD_NUM = 1, // 8
    SAVECFG0_INST_WORD_NUM = 1, // 9
    CONV_INST_WORD_NUM = 1, // 10
    CONVCFG0_INST_WORD_NUM = 1, // 11
    CONVCFG1_INST_WORD_NUM = 1, // 12
    CONVCFG2_INST_WORD_NUM = 1, // 13
    CONVCFG3_INST_WORD_NUM = 1, // 14
    CONVCFG4_INST_WORD_NUM = 1, // 15
    DWPOOL_INST_WORD_NUM = 1, // 16
    ELEACT_INST_WORD_NUM = 1, // 17
    DWPOOLCFG0_INST_WORD_NUM = 1, // 18
    DWPOOLCFG1_INST_WORD_NUM = 1, // 19
    DWPOOLCFG2_INST_WORD_NUM = 1, // 20
    ELEACTCFG0_INST_WORD_NUM = 1, // 21
    ELEACTCFG1_INST_WORD_NUM = 1, // 22
    ELEACTCFG2_INST_WORD_NUM = 1, // 23
    FAKESYS_INST_WORD_NUM = 1, // 24
    FAKELOAD_INST_WORD_NUM = 1, // 25
    FAKESAVE_INST_WORD_NUM = 1, // 26
    FAKECONV_INST_WORD_NUM = 1, // 27
    FAKEMISC_INST_WORD_NUM = 1, // 28
  }; // enum InstWordNumberEnum

  // is debug instruction
  enum IsDebugInstEnum {
    FINISH_IS_DEBUG_INST = 0, // 0
    SYNC_IS_DEBUG_INST = 0, // 1
    SYNCCFG0_IS_DEBUG_INST = 0, // 2
    DUMPGLBMEM_IS_DEBUG_INST = 0, // 3
    DUMPLOCMEM_IS_DEBUG_INST = 0, // 4
    LOAD_IS_DEBUG_INST = 0, // 5
    LOADCFG0_IS_DEBUG_INST = 0, // 6
    LOADCFG1_IS_DEBUG_INST = 0, // 7
    SAVE_IS_DEBUG_INST = 0, // 8
    SAVECFG0_IS_DEBUG_INST = 0, // 9
    CONV_IS_DEBUG_INST = 0, // 10
    CONVCFG0_IS_DEBUG_INST = 0, // 11
    CONVCFG1_IS_DEBUG_INST = 0, // 12
    CONVCFG2_IS_DEBUG_INST = 0, // 13
    CONVCFG3_IS_DEBUG_INST = 0, // 14
    CONVCFG4_IS_DEBUG_INST = 0, // 15
    DWPOOL_IS_DEBUG_INST = 0, // 16
    ELEACT_IS_DEBUG_INST = 0, // 17
    DWPOOLCFG0_IS_DEBUG_INST = 0, // 18
    DWPOOLCFG1_IS_DEBUG_INST = 0, // 19
    DWPOOLCFG2_IS_DEBUG_INST = 0, // 20
    ELEACTCFG0_IS_DEBUG_INST = 0, // 21
    ELEACTCFG1_IS_DEBUG_INST = 0, // 22
    ELEACTCFG2_IS_DEBUG_INST = 0, // 23
    FAKESYS_IS_DEBUG_INST = 0, // 24
    FAKELOAD_IS_DEBUG_INST = 0, // 25
    FAKESAVE_IS_DEBUG_INST = 0, // 26
    FAKECONV_IS_DEBUG_INST = 0, // 27
    FAKEMISC_IS_DEBUG_INST = 0, // 28
  }; // enum IsDebugInstEnum

  // FINISH field enum
  enum FinishFieldEnum {
    FINISH_FIELD_OPCODE, // 0
    FINISH_FIELD_OPTYPE, // 1
    FINISH_FIELD_WAIT, // 2
    FINISH_FIELD_RELEASE, // 3
    FINISH_FIELD_FUNCT, // 4
    FINISH_FIELD_MAX, // 5
  };// enum FinishFieldEnum

  // SYNC field enum
  enum SyncFieldEnum {
    SYNC_FIELD_OPCODE, // 0
    SYNC_FIELD_OPTYPE, // 1
    SYNC_FIELD_WAIT, // 2
    SYNC_FIELD_RELEASE, // 3
    SYNC_FIELD_FUNCT, // 4
    SYNC_FIELD_EXT_WAIT, // 5
    SYNC_FIELD_HSK_SET, // 6
    SYNC_FIELD_IRQ_CODE, // 7
    SYNC_FIELD_MAX, // 8
  };// enum SyncFieldEnum

  // SYNCCFG0 field enum
  enum SyncCfg0FieldEnum {
    SYNCCFG0_FIELD_OPCODE, // 0
    SYNCCFG0_FIELD_OPTYPE, // 1
    SYNCCFG0_FIELD_CFG_TYPE, // 2
    SYNCCFG0_FIELD_INFO_ID, // 3
    SYNCCFG0_FIELD_INFO, // 4
    SYNCCFG0_FIELD_MAX, // 5
  };// enum SyncCfg0FieldEnum

  // DUMPGLBMEM field enum
  enum DumpGlbMemFieldEnum {
    DUMPGLBMEM_FIELD_OPCODE, // 0
    DUMPGLBMEM_FIELD_OPTYPE, // 1
    DUMPGLBMEM_FIELD_WAIT, // 2
    DUMPGLBMEM_FIELD_RELEASE, // 3
    DUMPGLBMEM_FIELD_FUNCT, // 4
    DUMPGLBMEM_FIELD_GLB_SIZE, // 5
    DUMPGLBMEM_FIELD_GLB_ADDR, // 6
    DUMPGLBMEM_FIELD_MAX, // 7
  };// enum DumpGlbMemFieldEnum

  // DUMPLOCMEM field enum
  enum DumpLocMemFieldEnum {
    DUMPLOCMEM_FIELD_OPCODE, // 0
    DUMPLOCMEM_FIELD_OPTYPE, // 1
    DUMPLOCMEM_FIELD_WAIT, // 2
    DUMPLOCMEM_FIELD_RELEASE, // 3
    DUMPLOCMEM_FIELD_FUNCT, // 4
    DUMPLOCMEM_FIELD_LOC_GID, // 5
    DUMPLOCMEM_FIELD_MAX, // 6
  };// enum DumpLocMemFieldEnum

  // LOAD field enum
  enum LoadFieldEnum {
    LOAD_FIELD_OPCODE, // 0
    LOAD_FIELD_OPTYPE, // 1
    LOAD_FIELD_WAIT, // 2
    LOAD_FIELD_RELEASE, // 3
    LOAD_FIELD_LOC_GID, // 4
    LOAD_FIELD_LOC_BID, // 5
    LOAD_FIELD_LOC_BADDR, // 6
    LOAD_FIELD_GLB_ADDR, // 7
    LOAD_FIELD_MAX, // 8
  };// enum LoadFieldEnum

  // LOADCFG0 field enum
  enum LoadCfg0FieldEnum {
    LOADCFG0_FIELD_OPCODE, // 0
    LOADCFG0_FIELD_OPTYPE, // 1
    LOADCFG0_FIELD_CFG_TYPE, // 2
    LOADCFG0_FIELD_LINE_NUM, // 3
    LOADCFG0_FIELD_LINE_SIZE, // 4
    LOADCFG0_FIELD_LOC_STEP, // 5
    LOADCFG0_FIELD_GLB_STEP, // 6
    LOADCFG0_FIELD_MAX, // 7
  };// enum LoadCfg0FieldEnum

  // LOADCFG1 field enum
  enum LoadCfg1FieldEnum {
    LOADCFG1_FIELD_OPCODE, // 0
    LOADCFG1_FIELD_OPTYPE, // 1
    LOADCFG1_FIELD_CFG_TYPE, // 2
    LOADCFG1_FIELD_SCALE, // 3
    LOADCFG1_FIELD_OFFSET, // 4
    LOADCFG1_FIELD_UINT8_GLB, // 5
    LOADCFG1_FIELD_UINT8_LOC, // 6
    LOADCFG1_FIELD_LOAD_TYPE, // 7
    LOADCFG1_FIELD_RATIO_W, // 8
    LOADCFG1_FIELD_RATIO_H, // 9
    LOADCFG1_FIELD_KERNEL_W, // 10
    LOADCFG1_FIELD_STRIDE_W, // 11
    LOADCFG1_FIELD_PAD_LEFT, // 12
    LOADCFG1_FIELD_PAD_RIGHT, // 13
    LOADCFG1_FIELD_MAX, // 14
  };// enum LoadCfg1FieldEnum

  // SAVE field enum
  enum SaveFieldEnum {
    SAVE_FIELD_OPCODE, // 0
    SAVE_FIELD_OPTYPE, // 1
    SAVE_FIELD_WAIT, // 2
    SAVE_FIELD_RELEASE, // 3
    SAVE_FIELD_LOC_GID, // 4
    SAVE_FIELD_LOC_BID, // 5
    SAVE_FIELD_LOC_BADDR, // 6
    SAVE_FIELD_GLB_ADDR, // 7
    SAVE_FIELD_MAX, // 8
  };// enum SaveFieldEnum

  // SAVECFG0 field enum
  enum SaveCfg0FieldEnum {
    SAVECFG0_FIELD_OPCODE, // 0
    SAVECFG0_FIELD_OPTYPE, // 1
    SAVECFG0_FIELD_CFG_TYPE, // 2
    SAVECFG0_FIELD_LINE_NUM, // 3
    SAVECFG0_FIELD_LINE_SIZE, // 4
    SAVECFG0_FIELD_LOC_STEP, // 5
    SAVECFG0_FIELD_GLB_STEP, // 6
    SAVECFG0_FIELD_MAX, // 7
  };// enum SaveCfg0FieldEnum

  // CONV field enum
  enum ConvFieldEnum {
    CONV_FIELD_OPCODE, // 0
    CONV_FIELD_OPTYPE, // 1
    CONV_FIELD_WAIT, // 2
    CONV_FIELD_RELEASE, // 3
    CONV_FIELD_LEFT_BORDER, // 4
    CONV_FIELD_RIGHT_REM, // 5
    CONV_FIELD_TOP_BORDER, // 6
    CONV_FIELD_BOTTOM_BORDER, // 7
    CONV_FIELD_FMP_I_ADDR, // 8
    CONV_FIELD_FMP_O_ADDR, // 9
    CONV_FIELD_MAX, // 10
  };// enum ConvFieldEnum

  // CONVCFG0 field enum
  enum ConvCfg0FieldEnum {
    CONVCFG0_FIELD_OPCODE, // 0
    CONVCFG0_FIELD_OPTYPE, // 1
    CONVCFG0_FIELD_CFG_TYPE, // 2
    CONVCFG0_FIELD_WGT_W_ADDR_JUMP, // 3
    CONVCFG0_FIELD_STRIDE_H_NEXT, // 4
    CONVCFG0_FIELD_BID_OUT, // 5
    CONVCFG0_FIELD_ROW_OUT, // 6
    CONVCFG0_FIELD_FUSION, // 7
    CONVCFG0_FIELD_BIAS_ADDR, // 8
    CONVCFG0_FIELD_ROW_IN, // 9
    CONVCFG0_FIELD_TBD_DIV_SH, // 10
    CONVCFG0_FIELD_TBD_BANK_OFFSET, // 11
    CONVCFG0_FIELD_WGT_ADDR, // 12
    CONVCFG0_FIELD_MAX, // 13
  };// enum ConvCfg0FieldEnum

  // CONVCFG1 field enum
  enum ConvCfg1FieldEnum {
    CONVCFG1_FIELD_OPCODE, // 0
    CONVCFG1_FIELD_OPTYPE, // 1
    CONVCFG1_FIELD_CFG_TYPE, // 2
    CONVCFG1_FIELD_WIN_CUB_LEN, // 3
    CONVCFG1_FIELD_GID_WGT1, // 4
    CONVCFG1_FIELD_GID_WGT0, // 5
    CONVCFG1_FIELD_GID_OUT, // 6
    CONVCFG1_FIELD_GID_IN, // 7
    CONVCFG1_FIELD_DILATION_W, // 8
    CONVCFG1_FIELD_DILATION_H, // 9
    CONVCFG1_FIELD_STRIDE_W, // 10
    CONVCFG1_FIELD_STRIDE_H, // 11
    CONVCFG1_FIELD_KERNEL_W, // 12
    CONVCFG1_FIELD_KERNEL_H, // 13
    CONVCFG1_FIELD_UINT8_IN, // 14
    CONVCFG1_FIELD_UINT8_OUT, // 15
    CONVCFG1_FIELD_GROUP_CONV_TYPE, // 16
    CONVCFG1_FIELD_MAX, // 17
  };// enum ConvCfg1FieldEnum

  // CONVCFG2 field enum
  enum ConvCfg2FieldEnum {
    CONVCFG2_FIELD_OPCODE, // 0
    CONVCFG2_FIELD_OPTYPE, // 1
    CONVCFG2_FIELD_CFG_TYPE, // 2
    CONVCFG2_FIELD_IC, // 3
    CONVCFG2_FIELD_OC, // 4
    CONVCFG2_FIELD_FMP_W, // 5
    CONVCFG2_FIELD_IN_ADDR_JUMP, // 6
    CONVCFG2_FIELD_OUT_ADDR_JUMP, // 7
    CONVCFG2_FIELD_MAX, // 8
  };// enum ConvCfg2FieldEnum

  // CONVCFG3 field enum
  enum ConvCfg3FieldEnum {
    CONVCFG3_FIELD_OPCODE, // 0
    CONVCFG3_FIELD_OPTYPE, // 1
    CONVCFG3_FIELD_CFG_TYPE, // 2
    CONVCFG3_FIELD_REUSE_OPT_EN, // 3
    CONVCFG3_FIELD_DIL_ADDR_JUMP, // 4
    CONVCFG3_FIELD_IC_RSH, // 5
    CONVCFG3_FIELD_OC_RSH, // 6
    CONVCFG3_FIELD_BIAS_OFFSET, // 7
    CONVCFG3_FIELD_ADD_BIAS, // 8
    CONVCFG3_FIELD_OFFSET, // 9
    CONVCFG3_FIELD_OFFSET_PER_CHANNEL, // 10
    CONVCFG3_FIELD_ACT_TYPE, // 11
    CONVCFG3_FIELD_PAD_VALUE, // 12
    CONVCFG3_FIELD_MAX, // 13
  };// enum ConvCfg3FieldEnum

  // CONVCFG4 field enum
  enum ConvCfg4FieldEnum {
    CONVCFG4_FIELD_OPCODE, // 0
    CONVCFG4_FIELD_OPTYPE, // 1
    CONVCFG4_FIELD_CFG_TYPE, // 2
    CONVCFG4_FIELD_PERM_CODE_15, // 3
    CONVCFG4_FIELD_PERM_CODE_14, // 4
    CONVCFG4_FIELD_PERM_CODE_13, // 5
    CONVCFG4_FIELD_PERM_CODE_12, // 6
    CONVCFG4_FIELD_PERM_CODE_11, // 7
    CONVCFG4_FIELD_PERM_CODE_10, // 8
    CONVCFG4_FIELD_PERM_CODE_9, // 9
    CONVCFG4_FIELD_PERM_CODE_8, // 10
    CONVCFG4_FIELD_PERM_CODE_7, // 11
    CONVCFG4_FIELD_PERM_CODE_6, // 12
    CONVCFG4_FIELD_PERM_CODE_5, // 13
    CONVCFG4_FIELD_PERM_CODE_4, // 14
    CONVCFG4_FIELD_PERM_CODE_3, // 15
    CONVCFG4_FIELD_PERM_CODE_2, // 16
    CONVCFG4_FIELD_PERM_CODE_1, // 17
    CONVCFG4_FIELD_PERM_CODE_0, // 18
    CONVCFG4_FIELD_MAX, // 19
  };// enum ConvCfg4FieldEnum

  // DWPOOL field enum
  enum DwPoolFieldEnum {
    DWPOOL_FIELD_OPCODE, // 0
    DWPOOL_FIELD_OPTYPE, // 1
    DWPOOL_FIELD_WAIT, // 2
    DWPOOL_FIELD_RELEASE, // 3
    DWPOOL_FIELD_FMP_I_ADDR, // 4
    DWPOOL_FIELD_FMP_O_ADDR, // 5
    DWPOOL_FIELD_OFFSET, // 6
    DWPOOL_FIELD_BOTTOM_BORDER, // 7
    DWPOOL_FIELD_TOP_BORDER, // 8
    DWPOOL_FIELD_LEFT_BORDER, // 9
    DWPOOL_FIELD_RIGHT_REM, // 10
    DWPOOL_FIELD_MAX, // 11
  };// enum DwPoolFieldEnum

  // ELEACT field enum
  enum EleActFieldEnum {
    ELEACT_FIELD_OPCODE, // 0
    ELEACT_FIELD_OPTYPE, // 1
    ELEACT_FIELD_WAIT, // 2
    ELEACT_FIELD_RELEASE, // 3
    ELEACT_FIELD_FMP_I_ADDR, // 4
    ELEACT_FIELD_FMP_O_ADDR, // 5
    ELEACT_FIELD_OFFSET, // 6
    ELEACT_FIELD_BOTTOM_BORDER, // 7
    ELEACT_FIELD_FMP_I_ADDR_B, // 8
    ELEACT_FIELD_MAX, // 9
  };// enum EleActFieldEnum

  // DWPOOLCFG0 field enum
  enum DwPoolCfg0FieldEnum {
    DWPOOLCFG0_FIELD_OPCODE, // 0
    DWPOOLCFG0_FIELD_OPTYPE, // 1
    DWPOOLCFG0_FIELD_CFG_TYPE, // 2
    DWPOOLCFG0_FIELD_GID_OUT, // 3
    DWPOOLCFG0_FIELD_GID_IN, // 4
    DWPOOLCFG0_FIELD_IC, // 5
    DWPOOLCFG0_FIELD_FMP_W, // 6
    DWPOOLCFG0_FIELD_IN_ADDR_JUMP, // 7
    DWPOOLCFG0_FIELD_FUSION, // 8
    DWPOOLCFG0_FIELD_KERNEL_W, // 9
    DWPOOLCFG0_FIELD_KERNEL_H, // 10
    DWPOOLCFG0_FIELD_STRIDE_W, // 11
    DWPOOLCFG0_FIELD_STRIDE_H, // 12
    DWPOOLCFG0_FIELD_UINT8_OUT, // 13
    DWPOOLCFG0_FIELD_MAX, // 14
  };// enum DwPoolCfg0FieldEnum

  // DWPOOLCFG1 field enum
  enum DwPoolCfg1FieldEnum {
    DWPOOLCFG1_FIELD_OPCODE, // 0
    DWPOOLCFG1_FIELD_OPTYPE, // 1
    DWPOOLCFG1_FIELD_CFG_TYPE, // 2
    DWPOOLCFG1_FIELD_IC_RSH, // 3
    DWPOOLCFG1_FIELD_ACT_TYPE, // 4
    DWPOOLCFG1_FIELD_BID_IN, // 5
    DWPOOLCFG1_FIELD_TBD_DIV_SH, // 6
    DWPOOLCFG1_FIELD_ROW_IN, // 7
    DWPOOLCFG1_FIELD_UINT8_IN, // 8
    DWPOOLCFG1_FIELD_MAC_TYPE, // 9
    DWPOOLCFG1_FIELD_PAD_VALUE, // 10
    DWPOOLCFG1_FIELD_ADD_BIAS, // 11
    DWPOOLCFG1_FIELD_BIAS_OFFSET, // 12
    DWPOOLCFG1_FIELD_OFFSET_PER_CHANNEL, // 13
    DWPOOLCFG1_FIELD_WGT_ADDR, // 14
    DWPOOLCFG1_FIELD_BIAS_ADDR, // 15
    DWPOOLCFG1_FIELD_MAX, // 16
  };// enum DwPoolCfg1FieldEnum

  // DWPOOLCFG2 field enum
  enum DwPoolCfg2FieldEnum {
    DWPOOLCFG2_FIELD_OPCODE, // 0
    DWPOOLCFG2_FIELD_OPTYPE, // 1
    DWPOOLCFG2_FIELD_CFG_TYPE, // 2
    DWPOOLCFG2_FIELD_OUT_ADDR_JUMP, // 3
    DWPOOLCFG2_FIELD_BID_OUT, // 4
    DWPOOLCFG2_FIELD_ROW_OUT, // 5
    DWPOOLCFG2_FIELD_STRIDE_H_NEXT, // 6
    DWPOOLCFG2_FIELD_MAX, // 7
  };// enum DwPoolCfg2FieldEnum

  // ELEACTCFG0 field enum
  enum EleActCfg0FieldEnum {
    ELEACTCFG0_FIELD_OPCODE, // 0
    ELEACTCFG0_FIELD_OPTYPE, // 1
    ELEACTCFG0_FIELD_CFG_TYPE, // 2
    ELEACTCFG0_FIELD_GID_OUT, // 3
    ELEACTCFG0_FIELD_GID_IN, // 4
    ELEACTCFG0_FIELD_IC, // 5
    ELEACTCFG0_FIELD_FMP_W, // 6
    ELEACTCFG0_FIELD_IN_ADDR_JUMP, // 7
    ELEACTCFG0_FIELD_FUSION, // 8
    ELEACTCFG0_FIELD_KERNEL_W, // 9
    ELEACTCFG0_FIELD_KERNEL_H, // 10
    ELEACTCFG0_FIELD_STRIDE_W, // 11
    ELEACTCFG0_FIELD_STRIDE_H, // 12
    ELEACTCFG0_FIELD_UINT8_OUT, // 13
    ELEACTCFG0_FIELD_MAX, // 14
  };// enum EleActCfg0FieldEnum

  // ELEACTCFG1 field enum
  enum EleActCfg1FieldEnum {
    ELEACTCFG1_FIELD_OPCODE, // 0
    ELEACTCFG1_FIELD_OPTYPE, // 1
    ELEACTCFG1_FIELD_CFG_TYPE, // 2
    ELEACTCFG1_FIELD_IC_RSH, // 3
    ELEACTCFG1_FIELD_ACT_TYPE, // 4
    ELEACTCFG1_FIELD_BID_IN, // 5
    ELEACTCFG1_FIELD_TBD_DIV_SH, // 6
    ELEACTCFG1_FIELD_ROW_IN, // 7
    ELEACTCFG1_FIELD_UINT8_IN, // 8
    ELEACTCFG1_FIELD_ELE_TYPE, // 9
    ELEACTCFG1_FIELD_UINT8_IN_B, // 10
    ELEACTCFG1_FIELD_SCALE_A, // 11
    ELEACTCFG1_FIELD_SCALE_B, // 12
    ELEACTCFG1_FIELD_MAX, // 13
  };// enum EleActCfg1FieldEnum

  // ELEACTCFG2 field enum
  enum EleActCfg2FieldEnum {
    ELEACTCFG2_FIELD_OPCODE, // 0
    ELEACTCFG2_FIELD_OPTYPE, // 1
    ELEACTCFG2_FIELD_CFG_TYPE, // 2
    ELEACTCFG2_FIELD_OUT_ADDR_JUMP, // 3
    ELEACTCFG2_FIELD_BID_OUT, // 4
    ELEACTCFG2_FIELD_ROW_OUT, // 5
    ELEACTCFG2_FIELD_STRIDE_H_NEXT, // 6
    ELEACTCFG2_FIELD_MAX, // 7
  };// enum EleActCfg2FieldEnum

  // FAKESYS field enum
  enum FakeSysFieldEnum {
    FAKESYS_FIELD_OPCODE, // 0
    FAKESYS_FIELD_OPTYPE, // 1
    FAKESYS_FIELD_WAIT, // 2
    FAKESYS_FIELD_RELEASE, // 3
    FAKESYS_FIELD_FUNCT, // 4
    FAKESYS_FIELD_MAX, // 5
  };// enum FakeSysFieldEnum

  // FAKELOAD field enum
  enum FakeLoadFieldEnum {
    FAKELOAD_FIELD_OPCODE, // 0
    FAKELOAD_FIELD_OPTYPE, // 1
    FAKELOAD_FIELD_WAIT, // 2
    FAKELOAD_FIELD_RELEASE, // 3
    FAKELOAD_FIELD_MAX, // 4
  };// enum FakeLoadFieldEnum

  // FAKESAVE field enum
  enum FakeSaveFieldEnum {
    FAKESAVE_FIELD_OPCODE, // 0
    FAKESAVE_FIELD_OPTYPE, // 1
    FAKESAVE_FIELD_WAIT, // 2
    FAKESAVE_FIELD_RELEASE, // 3
    FAKESAVE_FIELD_MAX, // 4
  };// enum FakeSaveFieldEnum

  // FAKECONV field enum
  enum FakeConvFieldEnum {
    FAKECONV_FIELD_OPCODE, // 0
    FAKECONV_FIELD_OPTYPE, // 1
    FAKECONV_FIELD_WAIT, // 2
    FAKECONV_FIELD_RELEASE, // 3
    FAKECONV_FIELD_MAX, // 4
  };// enum FakeConvFieldEnum

  // FAKEMISC field enum
  enum FakeMiscFieldEnum {
    FAKEMISC_FIELD_OPCODE, // 0
    FAKEMISC_FIELD_OPTYPE, // 1
    FAKEMISC_FIELD_WAIT, // 2
    FAKEMISC_FIELD_RELEASE, // 3
    FAKEMISC_FIELD_MAX, // 4
  };// enum FakeMiscFieldEnum

  // instruction field data type enum
  enum InstFieldDataTypeEnum {
    INST_FIELD_DATA_TYPE_MIN = 0,
    INST_FIELD_DATA_TYPE_STRING = INST_FIELD_DATA_TYPE_MIN,
    INST_FIELD_DATA_TYPE_UINT,
    INST_FIELD_DATA_TYPE_INT,
    INST_FIELD_DATA_TYPE_MAX,
  }; // enum InstFieldDataTypeEnum

  static const int SYSTEM_DEPEND_LOAD_BIT_INDEX;
  static const int SYSTEM_DEPEND_SAVE_BIT_INDEX;
  static const int SYSTEM_DEPEND_CONV_BIT_INDEX;
  static const int SYSTEM_DEPEND_MISC_BIT_INDEX;

  static const uint64_t SYSTEM_DEPEND_LOAD_MASK;
  static const uint64_t SYSTEM_DEPEND_SAVE_MASK;
  static const uint64_t SYSTEM_DEPEND_CONV_MASK;
  static const uint64_t SYSTEM_DEPEND_MISC_MASK;

  static const int LOAD_DEPEND_SYSTEM_BIT_INDEX;
  static const int LOAD_DEPEND_SAVE_BIT_INDEX;
  static const int LOAD_DEPEND_CONV_BIT_INDEX;
  static const int LOAD_DEPEND_MISC_BIT_INDEX;

  static const uint64_t LOAD_DEPEND_SYSTEM_MASK;
  static const uint64_t LOAD_DEPEND_SAVE_MASK;
  static const uint64_t LOAD_DEPEND_CONV_MASK;
  static const uint64_t LOAD_DEPEND_MISC_MASK;

  static const int SAVE_DEPEND_SYSTEM_BIT_INDEX;
  static const int SAVE_DEPEND_LOAD_BIT_INDEX;
  static const int SAVE_DEPEND_CONV_BIT_INDEX;
  static const int SAVE_DEPEND_MISC_BIT_INDEX;

  static const uint64_t SAVE_DEPEND_SYSTEM_MASK;
  static const uint64_t SAVE_DEPEND_LOAD_MASK;
  static const uint64_t SAVE_DEPEND_CONV_MASK;
  static const uint64_t SAVE_DEPEND_MISC_MASK;

  static const int CONV_DEPEND_SYSTEM_BIT_INDEX;
  static const int CONV_DEPEND_LOAD_BIT_INDEX;
  static const int CONV_DEPEND_SAVE_BIT_INDEX;
  static const int CONV_DEPEND_MISC_BIT_INDEX;

  static const uint64_t CONV_DEPEND_SYSTEM_MASK;
  static const uint64_t CONV_DEPEND_LOAD_MASK;
  static const uint64_t CONV_DEPEND_SAVE_MASK;
  static const uint64_t CONV_DEPEND_MISC_MASK;

  static const int MISC_DEPEND_SYSTEM_BIT_INDEX;
  static const int MISC_DEPEND_LOAD_BIT_INDEX;
  static const int MISC_DEPEND_SAVE_BIT_INDEX;
  static const int MISC_DEPEND_CONV_BIT_INDEX;

  static const uint64_t MISC_DEPEND_SYSTEM_MASK;
  static const uint64_t MISC_DEPEND_LOAD_MASK;
  static const uint64_t MISC_DEPEND_SAVE_MASK;
  static const uint64_t MISC_DEPEND_CONV_MASK;


public:
  ~Npuv2InstTable() = default;

public:
  static const Npuv2InstTable *getInstance();

public:
  // global information
  const string &getTargetName() const override;
  const string &getInstVersion() const override;
  int getInstCategoryNum() const override;
  int getInstTypeNum() const override;
  int getInstWordBitNum() const override;
  int getInstWordBytes() const override;

  const vector<string> &getInstCategoryNameVec() const override;
  const vector<string> &getInstCategoryAbbrevVec() const override;
  const string &getInstCategoryName(int category_type) const override;
  const string &getInstTypeName(int inst_type) const override;
  const string &getInstTypeNameLower(int inst_type) const override;
  int getInstCategory(int inst_type) const override;
  int getInstCategory(const string &inst_name) const override;
  int getInstWordNum(int inst_type) const override;
  bool getIsDebugInst(int inst_type) const override;
  int getInstFieldNum(int inst_type) const override;
  int getInstType(const string &inst_name) const override;

  const vector<string> & getInstFieldNameVec(int inst_type) const override;
  const string &getInstFieldName(int inst_type, int field_id) const override;
  const vector<int> & getInstFieldDataTypeVec(int inst_type) const override;
  int getInstFieldDataType(int inst_type, int field_id) const override;
  const vector<int> & getInstFieldMinusVec(int inst_type) const override;
  int getInstFieldMinus(int inst_type, int field_id) const override;
  const vector<int> & getInstFieldWordIdVec(int inst_type) const override;
  int getInstFieldWordId(int inst_type, int field_id) const override;
  const vector<int> & getInstFieldPosVec(int inst_type) const override;
  int getInstFieldPos(int inst_type, int field_id) const override;
  const vector<int> & getInstFieldLenVec(int inst_type) const override;
  int getInstFieldLen(int inst_type, int field_id) const override;
  const vector<int> & getInstFieldFixedValueFlagVec(int inst_type) const override;
  int getInstFieldFixedValueFlag(int inst_type, int field_id) const override;
  const vector<int> & getInstFieldFixedValueVec(int inst_type) const override;
  int getInstFieldFixedValue(int inst_type, int field_id) const override;
  const unordered_map<string, int> &getInstFieldName2IdMap(int inst_type) const override;
  int getInstFieldId(int inst_type, const string &field_name) const override;

public:
  using InstTable::getInstType;

protected:
  const InstTable::inst_key_tree_node_t &getInstKeyTree() const override;


private:
  Npuv2InstTable() = default;

}; // class Npuv2InstTable


} // namespace npuv2
} // namespace nipe
} // namespace cps
// clang-format on
