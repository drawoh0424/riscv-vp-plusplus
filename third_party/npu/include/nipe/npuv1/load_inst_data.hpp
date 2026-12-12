#pragma once
// clang-format off
#include "nipe/npuv1/npuv1_inst_data.hpp"

namespace cps {
namespace nipe {
namespace npuv1 {

class LoadInstData final : public Npuv1InstData {
public:
  static unique_ptr<LoadInstData> create();
  unique_ptr<LoadInstData> clone() const;

public:
  LoadInstData();
  ~LoadInstData() = default;

public:
  int64_t getOpcode() const;
  int64_t getWait() const override;
  bool isWaitMisc() const;
  bool isWaitConv() const;
  bool isWaitSave() const;
  bool isWaitSystem() const;
  pair<int64_t, int64_t> getWaitRange() const;
  LoadInstData *setWait(const string &str_val);
  LoadInstData *setWait(int64_t val) override;
  LoadInstData *setWaitMisc();
  LoadInstData *setWaitConv();
  LoadInstData *setWaitSave();
  LoadInstData *setWaitSystem();
  int getWaitFieldLen() const;
  int64_t getRelease() const override;
  bool isReleaseMisc() const;
  bool isReleaseConv() const;
  bool isReleaseSave() const;
  bool isReleaseSystem() const;
  pair<int64_t, int64_t> getReleaseRange() const;
  LoadInstData *setRelease(const string &str_val);
  LoadInstData *setRelease(int64_t val) override;
  LoadInstData *setReleaseMisc();
  LoadInstData *setReleaseConv();
  LoadInstData *setReleaseSave();
  LoadInstData *setReleaseSystem();
  int getReleaseFieldLen() const;
  int64_t getIwbId() const;
  pair<int64_t, int64_t> getIwbIdRange() const;
  LoadInstData *setIwbId(int64_t val);
  int getIwbIdFieldLen() const;
  int64_t getBankId() const;
  pair<int64_t, int64_t> getBankIdRange() const;
  LoadInstData *setBankId(int64_t val);
  int getBankIdFieldLen() const;
  int64_t getBankAddr() const;
  pair<int64_t, int64_t> getBankAddrRange() const;
  LoadInstData *setBankAddr(int64_t val);
  int getBankAddrFieldLen() const;
  int64_t getLineSize() const;
  pair<int64_t, int64_t> getLineSizeRange() const;
  LoadInstData *setLineSize(int64_t val);
  int getLineSizeFieldLen() const;
  int64_t getTotalSize() const;
  pair<int64_t, int64_t> getTotalSizeRange() const;
  LoadInstData *setTotalSize(int64_t val);
  int getTotalSizeFieldLen() const;
  int64_t getZeroFill() const;
  pair<int64_t, int64_t> getZeroFillRange() const;
  LoadInstData *setZeroFill(int64_t val);
  int getZeroFillFieldLen() const;
  int64_t getDdrAddr() const;
  pair<int64_t, int64_t> getDdrAddrRange() const;
  LoadInstData *setDdrAddr(int64_t val);
  int getDdrAddrFieldLen() const;

}; // class LoadInstData


} // namespace npuv1
} // namespace nipe
} // namespace cps
// clang-format on
