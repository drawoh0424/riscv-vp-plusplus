#pragma once
// clang-format off
#include "nipe/npuv1/npuv1_inst_data.hpp"

namespace cps {
namespace nipe {
namespace npuv1 {

class DumpBankInstData final : public Npuv1InstData {
public:
  static unique_ptr<DumpBankInstData> create();
  unique_ptr<DumpBankInstData> clone() const;

public:
  DumpBankInstData();
  ~DumpBankInstData() = default;

public:
  int64_t getOpcode() const;
  int64_t getWait() const override;
  bool isWaitMisc() const;
  bool isWaitConv() const;
  bool isWaitSave() const;
  bool isWaitLoad() const;
  pair<int64_t, int64_t> getWaitRange() const;
  DumpBankInstData *setWait(const string &str_val);
  DumpBankInstData *setWait(int64_t val) override;
  DumpBankInstData *setWaitMisc();
  DumpBankInstData *setWaitConv();
  DumpBankInstData *setWaitSave();
  DumpBankInstData *setWaitLoad();
  int getWaitFieldLen() const;
  int64_t getRelease() const override;
  bool isReleaseMisc() const;
  bool isReleaseConv() const;
  bool isReleaseSave() const;
  bool isReleaseLoad() const;
  pair<int64_t, int64_t> getReleaseRange() const;
  DumpBankInstData *setRelease(const string &str_val);
  DumpBankInstData *setRelease(int64_t val) override;
  DumpBankInstData *setReleaseMisc();
  DumpBankInstData *setReleaseConv();
  DumpBankInstData *setReleaseSave();
  DumpBankInstData *setReleaseLoad();
  int getReleaseFieldLen() const;
  int64_t getOptype() const;
  int64_t getFileType() const;
  pair<int64_t, int64_t> getFileTypeRange() const;
  DumpBankInstData *setFileType(int64_t val);
  int getFileTypeFieldLen() const;
  int64_t getSaveMode() const;
  pair<int64_t, int64_t> getSaveModeRange() const;
  DumpBankInstData *setSaveMode(int64_t val);
  int getSaveModeFieldLen() const;
  int64_t getHexAddrWidth() const;
  pair<int64_t, int64_t> getHexAddrWidthRange() const;
  DumpBankInstData *setHexAddrWidth(int64_t val);
  int getHexAddrWidthFieldLen() const;
  int64_t getHexBankIdWidth() const;
  pair<int64_t, int64_t> getHexBankIdWidthRange() const;
  DumpBankInstData *setHexBankIdWidth(int64_t val);
  int getHexBankIdWidthFieldLen() const;
  int64_t getBankType() const;
  pair<int64_t, int64_t> getBankTypeRange() const;
  DumpBankInstData *setBankType(int64_t val);
  int getBankTypeFieldLen() const;
  int64_t getSelectBank() const;
  pair<int64_t, int64_t> getSelectBankRange() const;
  DumpBankInstData *setSelectBank(int64_t val);
  int getSelectBankFieldLen() const;
  int64_t getNameSize() const;
  pair<int64_t, int64_t> getNameSizeRange() const;
  DumpBankInstData *setNameSize(int64_t val);
  int getNameSizeFieldLen() const;
  int64_t getNameAddr() const;
  pair<int64_t, int64_t> getNameAddrRange() const;
  DumpBankInstData *setNameAddr(int64_t val);
  int getNameAddrFieldLen() const;
  int64_t getBankId() const;
  pair<int64_t, int64_t> getBankIdRange() const;
  DumpBankInstData *setBankId(int64_t val);
  int getBankIdFieldLen() const;
  int64_t getBankNum() const;
  pair<int64_t, int64_t> getBankNumRange() const;
  DumpBankInstData *setBankNum(int64_t val);
  int getBankNumFieldLen() const;

}; // class DumpBankInstData


} // namespace npuv1
} // namespace nipe
} // namespace cps
// clang-format on
