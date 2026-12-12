#pragma once
// clang-format off

#include "nipe/inst_table.hpp"

namespace cps {
namespace nipe {
namespace npuv1 {

class Npuv1InstTable final : public InstTable {
public:
  // instruction category enum
  enum InstCategoryEnum {
    INST_CATEGORY_MIN = 0,
    INST_CATEGORY_MISC = INST_CATEGORY_MIN,
    INST_CATEGORY_CONV,
    INST_CATEGORY_SAVE,
    INST_CATEGORY_LOAD,
    INST_CATEGORY_SYSTEM,
    INST_CATEGORY_MAX,
  }; // enum InstCategoryEnum

  // instruction type enum
  enum InstTypeEnum {
    INST_TYPE_MIN = 0,
    INST_TYPE_SYSTEM = INST_TYPE_MIN, // 0
    INST_TYPE_LOAD, // 1
    INST_TYPE_SAVE, // 2
    INST_TYPE_CONVINIT, // 3
    INST_TYPE_CONV, // 4
    INST_TYPE_POOLINIT, // 5
    INST_TYPE_POOL, // 6
    INST_TYPE_ELEINIT, // 7
    INST_TYPE_ELE, // 8
    INST_TYPE_ACTVINIT, // 9
    INST_TYPE_ACTV, // 10
    INST_TYPE_DWINIT, // 11
    INST_TYPE_DW, // 12
    INST_TYPE_DUMPDDR, // 13
    INST_TYPE_DUMPBANK, // 14
    INST_TYPE_MAX, // 15
  };// enum InstTypeEnum

  // instruction word numbers
  enum InstWordNumberEnum {
    SYSTEM_INST_WORD_NUM = 1, // 0
    LOAD_INST_WORD_NUM = 3, // 1
    SAVE_INST_WORD_NUM = 5, // 2
    CONVINIT_INST_WORD_NUM = 4, // 3
    CONV_INST_WORD_NUM = 3, // 4
    POOLINIT_INST_WORD_NUM = 2, // 5
    POOL_INST_WORD_NUM = 2, // 6
    ELEINIT_INST_WORD_NUM = 2, // 7
    ELE_INST_WORD_NUM = 2, // 8
    ACTVINIT_INST_WORD_NUM = 1, // 9
    ACTV_INST_WORD_NUM = 2, // 10
    DWINIT_INST_WORD_NUM = 3, // 11
    DW_INST_WORD_NUM = 3, // 12
    DUMPDDR_INST_WORD_NUM = 6, // 13
    DUMPBANK_INST_WORD_NUM = 3, // 14
  }; // enum InstWordNumberEnum

  // is debug instruction
  enum IsDebugInstEnum {
    SYSTEM_IS_DEBUG_INST = 0, // 0
    LOAD_IS_DEBUG_INST = 0, // 1
    SAVE_IS_DEBUG_INST = 0, // 2
    CONVINIT_IS_DEBUG_INST = 0, // 3
    CONV_IS_DEBUG_INST = 0, // 4
    POOLINIT_IS_DEBUG_INST = 0, // 5
    POOL_IS_DEBUG_INST = 0, // 6
    ELEINIT_IS_DEBUG_INST = 0, // 7
    ELE_IS_DEBUG_INST = 0, // 8
    ACTVINIT_IS_DEBUG_INST = 0, // 9
    ACTV_IS_DEBUG_INST = 0, // 10
    DWINIT_IS_DEBUG_INST = 0, // 11
    DW_IS_DEBUG_INST = 0, // 12
    DUMPDDR_IS_DEBUG_INST = 1, // 13
    DUMPBANK_IS_DEBUG_INST = 1, // 14
  }; // enum IsDebugInstEnum

  // SYSTEM field enum
  enum SystemFieldEnum {
    SYSTEM_FIELD_OPCODE, // 0
    SYSTEM_FIELD_WAIT, // 1
    SYSTEM_FIELD_RELEASE, // 2
    SYSTEM_FIELD_FUNC, // 3
    SYSTEM_FIELD_MAX, // 4
  };// enum SystemFieldEnum

  // LOAD field enum
  enum LoadFieldEnum {
    LOAD_FIELD_OPCODE, // 0
    LOAD_FIELD_WAIT, // 1
    LOAD_FIELD_RELEASE, // 2
    LOAD_FIELD_IWB_ID, // 3
    LOAD_FIELD_BANK_ID, // 4
    LOAD_FIELD_BANK_ADDR, // 5
    LOAD_FIELD_LINE_SIZE, // 6
    LOAD_FIELD_TOTAL_SIZE, // 7
    LOAD_FIELD_ZERO_FILL, // 8
    LOAD_FIELD_DDR_ADDR, // 9
    LOAD_FIELD_MAX, // 10
  };// enum LoadFieldEnum

  // SAVE field enum
  enum SaveFieldEnum {
    SAVE_FIELD_OPCODE, // 0
    SAVE_FIELD_WAIT, // 1
    SAVE_FIELD_RELEASE, // 2
    SAVE_FIELD_IWB_ID, // 3
    SAVE_FIELD_BANK_ID, // 4
    SAVE_FIELD_BANK_ADDR, // 5
    SAVE_FIELD_TOTAL_SIZE, // 6
    SAVE_FIELD_BANK_STEP, // 7
    SAVE_FIELD_BANK_OFFSET, // 8
    SAVE_FIELD_LINE_SIZE, // 9
    SAVE_FIELD_SCALE, // 10
    SAVE_FIELD_SHIFT_CUT, // 11
    SAVE_FIELD_IS_IN_UINT8, // 12
    SAVE_FIELD_IS_OUT_UINT8, // 13
    SAVE_FIELD_DDR_STEP, // 14
    SAVE_FIELD_DDR_ADDR, // 15
    SAVE_FIELD_MAX, // 16
  };// enum SaveFieldEnum

  // CONVINIT field enum
  enum ConvInitFieldEnum {
    CONVINIT_FIELD_OPCODE, // 0
    CONVINIT_FIELD_KERNEL_W, // 1
    CONVINIT_FIELD_KERNEL_H, // 2
    CONVINIT_FIELD_STRIDE_W, // 3
    CONVINIT_FIELD_STRIDE_H, // 4
    CONVINIT_FIELD_ADD_BIAS, // 5
    CONVINIT_FIELD_BIAS_RIGHT_SHIFT, // 6
    CONVINIT_FIELD_SHIFT_BIAS, // 7
    CONVINIT_FIELD_SHIFT_CUT, // 8
    CONVINIT_FIELD_STRIDE_H_NEXT, // 9
    CONVINIT_FIELD_INPUT_CHANNEL, // 10
    CONVINIT_FIELD_OUTPUT_CHANNEL, // 11
    CONVINIT_FIELD_IMG_ADDR_JUMP, // 12
    CONVINIT_FIELD_OUT_ADDR_JUMP, // 13
    CONVINIT_FIELD_IMG_WIDTH, // 14
    CONVINIT_FIELD_RATIO_W, // 15
    CONVINIT_FIELD_OUT_OFFSET_DIFF, // 16
    CONVINIT_FIELD_BIAS_OFFSET_DIFF, // 17
    CONVINIT_FIELD_RATIO_H, // 18
    CONVINIT_FIELD_NONLINEAR, // 19
    CONVINIT_FIELD_DECONV_NEXT, // 20
    CONVINIT_FIELD_IS_IN_UINT8, // 21
    CONVINIT_FIELD_IS_OUT_UINT8, // 22
    CONVINIT_FIELD_MAX, // 23
  };// enum ConvInitFieldEnum

  // CONV field enum
  enum ConvFieldEnum {
    CONV_FIELD_OPCODE, // 0
    CONV_FIELD_WAIT, // 1
    CONV_FIELD_RELEASE, // 2
    CONV_FIELD_BANK_ADDR_IN, // 3
    CONV_FIELD_PAD_LEFT, // 4
    CONV_FIELD_PAD_TOP, // 5
    CONV_FIELD_PAD_RIGHT, // 6
    CONV_FIELD_PAD_BOTTOM, // 7
    CONV_FIELD_BANK_ID_OUT, // 8
    CONV_FIELD_ROW_OFFSET, // 9
    CONV_FIELD_BANK_ADDR_WEIGHT, // 10
    CONV_FIELD_BANK_ADDR_OUT, // 11
    CONV_FIELD_BANK_ADDR_OFFSET, // 12
    CONV_FIELD_MAX, // 13
  };// enum ConvFieldEnum

  // POOLINIT field enum
  enum PoolInitFieldEnum {
    POOLINIT_FIELD_OPCODE, // 0
    POOLINIT_FIELD_INPUT_CHANNEL, // 1
    POOLINIT_FIELD_KERNEL_W, // 2
    POOLINIT_FIELD_KERNEL_H, // 3
    POOLINIT_FIELD_STRIDE_W, // 4
    POOLINIT_FIELD_IMG_WIDTH, // 5
    POOLINIT_FIELD_TYPE, // 6
    POOLINIT_FIELD_SHIFT_CUT, // 7
    POOLINIT_FIELD_IMG_ADDR_JUMP, // 8
    POOLINIT_FIELD_IS_IN_UINT8, // 9
    POOLINIT_FIELD_IS_OUT_UINT8, // 10
    POOLINIT_FIELD_MAX, // 11
  };// enum PoolInitFieldEnum

  // POOL field enum
  enum PoolFieldEnum {
    POOL_FIELD_OPCODE, // 0
    POOL_FIELD_WAIT, // 1
    POOL_FIELD_RELEASE, // 2
    POOL_FIELD_BANK_ID_IN, // 3
    POOL_FIELD_BANK_ID_OUT, // 4
    POOL_FIELD_PAD_LEFT, // 5
    POOL_FIELD_PAD_TOP, // 6
    POOL_FIELD_PAD_RIGHT, // 7
    POOL_FIELD_PAD_BOTTOM, // 8
    POOL_FIELD_BANK_ADDR_IN, // 9
    POOL_FIELD_BANK_ADDR_OUT, // 10
    POOL_FIELD_MAX, // 11
  };// enum PoolFieldEnum

  // ELEINIT field enum
  enum EleInitFieldEnum {
    ELEINIT_FIELD_OPCODE, // 0
    ELEINIT_FIELD_INPUT_CHANNEL, // 1
    ELEINIT_FIELD_SCALE_A, // 2
    ELEINIT_FIELD_SCALE_B, // 3
    ELEINIT_FIELD_SHIFT_CUT, // 4
    ELEINIT_FIELD_IMG_WIDTH, // 5
    ELEINIT_FIELD_IS_IN_UINT8_A, // 6
    ELEINIT_FIELD_IS_IN_UINT8_B, // 7
    ELEINIT_FIELD_IS_OUT_UINT8, // 8
    ELEINIT_FIELD_TYPE, // 9
    ELEINIT_FIELD_MAX, // 10
  };// enum EleInitFieldEnum

  // ELE field enum
  enum EleFieldEnum {
    ELE_FIELD_OPCODE, // 0
    ELE_FIELD_WAIT, // 1
    ELE_FIELD_RELEASE, // 2
    ELE_FIELD_BANK_ADDR_IN_A, // 3
    ELE_FIELD_BANK_ADDR_IN_B, // 4
    ELE_FIELD_BANK_ADDR_OUT, // 5
    ELE_FIELD_MAX, // 6
  };// enum EleFieldEnum

  // ACTVINIT field enum
  enum ActvInitFieldEnum {
    ACTVINIT_FIELD_OPCODE, // 0
    ACTVINIT_FIELD_INPUT_CHANNEL, // 1
    ACTVINIT_FIELD_NONLINEAR, // 2
    ACTVINIT_FIELD_IMG_WIDTH, // 3
    ACTVINIT_FIELD_MAX, // 4
  };// enum ActvInitFieldEnum

  // ACTV field enum
  enum ActvFieldEnum {
    ACTV_FIELD_OPCODE, // 0
    ACTV_FIELD_WAIT, // 1
    ACTV_FIELD_RELEASE, // 2
    ACTV_FIELD_BANK_ADDR_IN, // 3
    ACTV_FIELD_BANK_ADDR_OUT, // 4
    ACTV_FIELD_MAX, // 5
  };// enum ActvFieldEnum

  // DWINIT field enum
  enum DwInitFieldEnum {
    DWINIT_FIELD_OPCODE, // 0
    DWINIT_FIELD_KERNEL_W, // 1
    DWINIT_FIELD_KERNEL_H, // 2
    DWINIT_FIELD_STRIDE_W, // 3
    DWINIT_FIELD_STRIDE_H, // 4
    DWINIT_FIELD_ADD_BIAS, // 5
    DWINIT_FIELD_BIAS_RIGHT_SHIFT, // 6
    DWINIT_FIELD_SHIFT_BIAS, // 7
    DWINIT_FIELD_SHIFT_CUT, // 8
    DWINIT_FIELD_INPUT_CHANNEL, // 9
    DWINIT_FIELD_IMG_ADDR_JUMP, // 10
    DWINIT_FIELD_IMG_WIDTH, // 11
    DWINIT_FIELD_IS_IN_UINT8, // 12
    DWINIT_FIELD_IS_OUT_UINT8, // 13
    DWINIT_FIELD_NONLINEAR, // 14
    DWINIT_FIELD_OUT_OFFSET_DIFF, // 15
    DWINIT_FIELD_BIAS_OFFSET_DIFF, // 16
    DWINIT_FIELD_MAX, // 17
  };// enum DwInitFieldEnum

  // DW field enum
  enum DwFieldEnum {
    DW_FIELD_OPCODE, // 0
    DW_FIELD_WAIT, // 1
    DW_FIELD_RELEASE, // 2
    DW_FIELD_BANK_ADDR_IN, // 3
    DW_FIELD_PAD_LEFT, // 4
    DW_FIELD_PAD_TOP, // 5
    DW_FIELD_PAD_RIGHT, // 6
    DW_FIELD_PAD_BOTTOM, // 7
    DW_FIELD_BANK_ADDR_WEIGHT, // 8
    DW_FIELD_BANK_ADDR_OUT, // 9
    DW_FIELD_BANK_ADDR_OFFSET, // 10
    DW_FIELD_MAX, // 11
  };// enum DwFieldEnum

  // DUMPDDR field enum
  enum DumpDdrFieldEnum {
    DUMPDDR_FIELD_OPCODE, // 0
    DUMPDDR_FIELD_WAIT, // 1
    DUMPDDR_FIELD_RELEASE, // 2
    DUMPDDR_FIELD_OPTYPE, // 3
    DUMPDDR_FIELD_FILE_TYPE, // 4
    DUMPDDR_FIELD_SAVE_MODE, // 5
    DUMPDDR_FIELD_HEX_ADDR_WIDTH, // 6
    DUMPDDR_FIELD_HEX_LINE_SIZE, // 7
    DUMPDDR_FIELD_NAME_SIZE, // 8
    DUMPDDR_FIELD_NAME_ADDR, // 9
    DUMPDDR_FIELD_GLB_ADDR, // 10
    DUMPDDR_FIELD_TOTAL_SIZE, // 11
    DUMPDDR_FIELD_LINE_SIZE, // 12
    DUMPDDR_FIELD_GLB_ADDR_BASE, // 13
    DUMPDDR_FIELD_GLB_STEP, // 14
    DUMPDDR_FIELD_MAX, // 15
  };// enum DumpDdrFieldEnum

  // DUMPBANK field enum
  enum DumpBankFieldEnum {
    DUMPBANK_FIELD_OPCODE, // 0
    DUMPBANK_FIELD_WAIT, // 1
    DUMPBANK_FIELD_RELEASE, // 2
    DUMPBANK_FIELD_OPTYPE, // 3
    DUMPBANK_FIELD_FILE_TYPE, // 4
    DUMPBANK_FIELD_SAVE_MODE, // 5
    DUMPBANK_FIELD_HEX_ADDR_WIDTH, // 6
    DUMPBANK_FIELD_HEX_BANK_ID_WIDTH, // 7
    DUMPBANK_FIELD_BANK_TYPE, // 8
    DUMPBANK_FIELD_SELECT_BANK, // 9
    DUMPBANK_FIELD_NAME_SIZE, // 10
    DUMPBANK_FIELD_NAME_ADDR, // 11
    DUMPBANK_FIELD_BANK_ID, // 12
    DUMPBANK_FIELD_BANK_NUM, // 13
    DUMPBANK_FIELD_MAX, // 14
  };// enum DumpBankFieldEnum

  // instruction field data type enum
  enum InstFieldDataTypeEnum {
    INST_FIELD_DATA_TYPE_MIN = 0,
    INST_FIELD_DATA_TYPE_STRING = INST_FIELD_DATA_TYPE_MIN,
    INST_FIELD_DATA_TYPE_UINT,
    INST_FIELD_DATA_TYPE_INT,
    INST_FIELD_DATA_TYPE_MAX,
  }; // enum InstFieldDataTypeEnum

  static const int MISC_DEPEND_CONV_BIT_INDEX;
  static const int MISC_DEPEND_SAVE_BIT_INDEX;
  static const int MISC_DEPEND_LOAD_BIT_INDEX;
  static const int MISC_DEPEND_SYSTEM_BIT_INDEX;

  static const uint64_t MISC_DEPEND_CONV_MASK;
  static const uint64_t MISC_DEPEND_SAVE_MASK;
  static const uint64_t MISC_DEPEND_LOAD_MASK;
  static const uint64_t MISC_DEPEND_SYSTEM_MASK;

  static const int CONV_DEPEND_MISC_BIT_INDEX;
  static const int CONV_DEPEND_SAVE_BIT_INDEX;
  static const int CONV_DEPEND_LOAD_BIT_INDEX;
  static const int CONV_DEPEND_SYSTEM_BIT_INDEX;

  static const uint64_t CONV_DEPEND_MISC_MASK;
  static const uint64_t CONV_DEPEND_SAVE_MASK;
  static const uint64_t CONV_DEPEND_LOAD_MASK;
  static const uint64_t CONV_DEPEND_SYSTEM_MASK;

  static const int SAVE_DEPEND_MISC_BIT_INDEX;
  static const int SAVE_DEPEND_CONV_BIT_INDEX;
  static const int SAVE_DEPEND_LOAD_BIT_INDEX;
  static const int SAVE_DEPEND_SYSTEM_BIT_INDEX;

  static const uint64_t SAVE_DEPEND_MISC_MASK;
  static const uint64_t SAVE_DEPEND_CONV_MASK;
  static const uint64_t SAVE_DEPEND_LOAD_MASK;
  static const uint64_t SAVE_DEPEND_SYSTEM_MASK;

  static const int LOAD_DEPEND_MISC_BIT_INDEX;
  static const int LOAD_DEPEND_CONV_BIT_INDEX;
  static const int LOAD_DEPEND_SAVE_BIT_INDEX;
  static const int LOAD_DEPEND_SYSTEM_BIT_INDEX;

  static const uint64_t LOAD_DEPEND_MISC_MASK;
  static const uint64_t LOAD_DEPEND_CONV_MASK;
  static const uint64_t LOAD_DEPEND_SAVE_MASK;
  static const uint64_t LOAD_DEPEND_SYSTEM_MASK;

  static const int SYSTEM_DEPEND_MISC_BIT_INDEX;
  static const int SYSTEM_DEPEND_CONV_BIT_INDEX;
  static const int SYSTEM_DEPEND_SAVE_BIT_INDEX;
  static const int SYSTEM_DEPEND_LOAD_BIT_INDEX;

  static const uint64_t SYSTEM_DEPEND_MISC_MASK;
  static const uint64_t SYSTEM_DEPEND_CONV_MASK;
  static const uint64_t SYSTEM_DEPEND_SAVE_MASK;
  static const uint64_t SYSTEM_DEPEND_LOAD_MASK;


public:
  ~Npuv1InstTable() = default;

public:
  static const Npuv1InstTable *getInstance();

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
  Npuv1InstTable() = default;

}; // class Npuv1InstTable


} // namespace npuv1
} // namespace nipe
} // namespace cps
// clang-format on
