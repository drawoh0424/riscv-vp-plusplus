#pragma once

#include "inst_basis.hpp"
#include "inst_table.hpp"

namespace cps {
namespace nipe {

class InstData {
 public:
  virtual ~InstData() = default;

 public:
  int getInstType() const { return inst_type_; };

 public:
  // Peek the inst tag instruction line
  // Input:
  //     inst_asm
  // Output:
  //     # - inst comment, it means the inst_asm is a purge comment line
  //     other string - inst name
  static string getInstTagFromAsm(const string &inst_asm);
  static const string &getCommentTag();

  // parse instruction's fields by two ways
  // 1. parse inst string into asm fields
  // 2. parse asm fields into field vals
  // 3. parse binary vals into field vals
  virtual void parse(const string &inst_str, int line_no = 0);
  virtual void parse(const vector<string> &fields);
  virtual void parse(const vector<uint8_t> &binary);
  virtual void parse(const void *inst_bin, size_t inst_bin_size);

  // common interface to set/get field value
  virtual InstData *setFieldVal(int field_id, int64_t field_val,
                                int line_no = 0);
  virtual int64_t getFieldVal(int field_id) const;
  virtual pair<int64_t, int64_t> getFieldRange(int field_id) const;
  int getFieldLen(int field_id) const;

  // get whole inst intermation by two ways
  // 1. assembly
  // 2. binary
  // 3. hex string
  virtual string getAssembly() const;
  virtual vector<uint8_t> getBinary() const;
  virtual int getBinarySize() const;
  virtual string getHexStr() const;

  // add comments to current inst
  const vector<string> &getComment() const;
  void addComment(const string &comment);

  const vector<string> &getDescription() const;
  void addDescription(const string &desc);
  void clearDescription();

  // basic interfaces to get basic information
  int getCategory() const {
    return getInstTable()->getInstCategory(getInstType());
  }
  const string &getCategoryName() const {
    auto itable = getInstTable();
    auto inst_category = itable->getInstCategory(getInstType());
    return itable->getInstCategoryName(inst_category);
  }
  const string &getInstTypeName() const {
    return getInstTable()->getInstTypeName(getInstType());
  }
  int getWordNum() const {
    return getInstTable()->getInstWordNum(getInstType());
  }
  int isDebugInst() const {
    return getInstTable()->getIsDebugInst(getInstType());
  }
  int getFieldNum() const {
    return getInstTable()->getInstFieldNum(getInstType());
  }

  int getMutableFieldNum() const;
  int getFixedFieldNum() const;

  virtual int64_t getWait() const { return 0; }
  virtual InstData *setWait(int64_t) { return this; };
  virtual InstData *setWaitCategory(int inst_category);
  virtual int64_t getRelease() const { return 0; }
  virtual InstData *setRelease(int64_t) { return this; };
  virtual InstData *setReleaseCategory(int inst_category);

 protected:
  const InstTable *getInstTable() const { return inst_table_; };
  virtual bool isFieldDataTypeString(int field_id) const = 0;
  virtual bool isFieldDataTypeInt(int field_id) const = 0;

 protected:
  explicit InstData(const InstTable *inst_table, int inst_type);
  virtual uint64_t dpdStr2Uint(const string &dpd_str) const;
  virtual string dpdUint2Str(uint64_t dpd_uint) const;

 private:
  bool IsNumberStr(const string &dpd_str) const;

 private:
  const InstTable *inst_table_;
  int inst_type_;

 protected:
  // basic data holder data structure
  // data in it must be ordered by inst_table's FIELD enum
  // field_vals_ holds the logic value (means ignore the minus)
  vector<int64_t> field_vals_;

  // comments of current instruction
  vector<string> inst_description_;
  vector<string> inst_comment_;
};  // class InstData

}  // namespace nipe
}  // namespace cps
