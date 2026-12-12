#pragma once

#include "ncl/ncl.hpp"

namespace cps {
namespace nipe {

class InstTable {
 public:
  virtual ~InstTable() = default;

 public:
  // global information
  virtual const string &getTargetName() const = 0;
  virtual const string &getInstVersion() const = 0;
  virtual int getInstCategoryNum() const = 0;
  virtual int getInstTypeNum() const = 0;
  virtual int getInstWordBitNum() const = 0;
  virtual int getInstWordBytes() const = 0;

  virtual const vector<string> &getInstCategoryNameVec() const = 0;
  virtual const vector<string> &getInstCategoryAbbrevVec() const = 0;
  virtual const string &getInstCategoryName(int category_type) const = 0;
  virtual const string &getInstTypeName(int inst_type) const = 0;
  virtual const string &getInstTypeNameLower(int inst_type) const = 0;
  virtual int getInstCategory(int inst_type) const = 0;
  virtual int getInstCategory(const string &inst_name) const = 0;
  virtual int getInstWordNum(int inst_type) const = 0;
  virtual bool getIsDebugInst(int inst_type) const = 0;
  virtual int getInstFieldNum(int inst_type) const = 0;
  virtual int getInstType(const string &inst_name) const = 0;

  virtual const vector<string> &getInstFieldNameVec(int inst_type) const = 0;
  virtual const string &getInstFieldName(int inst_type, int field_id) const = 0;
  virtual const vector<int> &getInstFieldDataTypeVec(int inst_type) const = 0;
  virtual int getInstFieldDataType(int inst_type, int field_id) const = 0;
  virtual const vector<int> &getInstFieldMinusVec(int inst_type) const = 0;
  virtual int getInstFieldMinus(int inst_type, int field_id) const = 0;
  virtual const vector<int> &getInstFieldWordIdVec(int inst_type) const = 0;
  virtual int getInstFieldWordId(int inst_type, int field_id) const = 0;
  virtual const vector<int> &getInstFieldPosVec(int inst_type) const = 0;
  virtual int getInstFieldPos(int inst_type, int field_id) const = 0;
  virtual const vector<int> &getInstFieldLenVec(int inst_type) const = 0;
  virtual int getInstFieldLen(int inst_type, int field_id) const = 0;
  virtual const vector<int> &getInstFieldFixedValueFlagVec(
      int inst_type) const = 0;
  virtual int getInstFieldFixedValueFlag(int inst_type, int field_id) const = 0;
  virtual const vector<int> &getInstFieldFixedValueVec(int inst_type) const = 0;
  virtual int getInstFieldFixedValue(int inst_type, int field_id) const = 0;
  virtual const unordered_map<string, int> &getInstFieldName2IdMap(
      int inst_type) const = 0;
  virtual int getInstFieldId(int inst_type, const string &field_name) const = 0;

  virtual uint64_t getInstCategoryDependencyMask(
      int inst_category, int depend_inst_category) const;

 public:
  // Peek the inst type in the binary data
  // Input:
  //    inst_bin - point to the binary data
  //    bin_sze - the size of the binary data,
  //        it is best to provide at least one inst word
  // Output:
  //    zero or greater than zero - the function has get the inst type
  //    less than zero - the function need larger binary data,
  //        and the suggest binary size is the absolute of the return value
  virtual int getInstType(const void *inst_bin, size_t bin_size) const;

 public:
  struct inst_key_tree_node_t {
    int inst_type;
    string key_field_name;
    int key_field_word_id;
    int key_field_pos_in_word;
    int key_field_len;
    map<uint64_t, shared_ptr<inst_key_tree_node_t>> key_field_value_map;
  };

 protected:
  virtual const inst_key_tree_node_t &getInstKeyTree() const = 0;
};  // class InstTable

/*
Get bitfield's value from an abstract word. which is:
    the word's bytes are stored in little-endian order
    the word may have unusual bit numbers, e.g. 40 bits
Input:
    word_addr - address of the word
    word_bit_num - bit number of the word
    field_pos - first bit of bitfield in the word
    field_len - bit number of bitfield
Return: value bitfield
*/
uint64_t get_field_value_in_superword_little_endian(const void *word_addr,
                                                    size_t word_bit_num,
                                                    int field_pos,
                                                    int field_len);
/*
Set bitfield's value from an abstract word. which is
    the word's bytes are stored in little-endian order
    the word may have unusual bit numbers, e.g. 40 bits
Input:
    word_addr - address of the word
    word_bit_num - bit number of the word
    field_pos - first bit of bitfield in the word
    field_len - bit number of bitfield
    field_val - value of bitfield
Return: none
*/
void set_field_value_in_superword_little_endian(const void *word_addr,
                                                size_t word_bit_num,
                                                int field_pos, int field_len,
                                                int64_t field_val);

}  // namespace nipe
}  // namespace cps
