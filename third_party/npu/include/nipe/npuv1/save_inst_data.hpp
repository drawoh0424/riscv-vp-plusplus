#pragma once
// clang-format off
#include "nipe/npuv1/npuv1_inst_data.hpp"

namespace cps {
namespace nipe {
namespace npuv1 {

class SaveInstData final : public Npuv1InstData {
public:
  static unique_ptr<SaveInstData> create();
  unique_ptr<SaveInstData> clone() const;

public:
  SaveInstData();
  ~SaveInstData() = default;

public:
  int64_t getOpcode() const;
  int64_t getWait() const override;
  bool isWaitMisc() const;
  bool isWaitConv() const;
  bool isWaitLoad() const;
  bool isWaitSystem() const;
  pair<int64_t, int64_t> getWaitRange() const;
  SaveInstData *setWait(const string &str_val);
  SaveInstData *setWait(int64_t val) override;
  SaveInstData *setWaitMisc();
  SaveInstData *setWaitConv();
  SaveInstData *setWaitLoad();
  SaveInstData *setWaitSystem();
  int getWaitFieldLen() const;
  int64_t getRelease() const override;
  bool isReleaseMisc() const;
  bool isReleaseConv() const;
  bool isReleaseLoad() const;
  bool isReleaseSystem() const;
  pair<int64_t, int64_t> getReleaseRange() const;
  SaveInstData *setRelease(const string &str_val);
  SaveInstData *setRelease(int64_t val) override;
  SaveInstData *setReleaseMisc();
  SaveInstData *setReleaseConv();
  SaveInstData *setReleaseLoad();
  SaveInstData *setReleaseSystem();
  int getReleaseFieldLen() const;
  int64_t getIwbId() const;
  pair<int64_t, int64_t> getIwbIdRange() const;
  SaveInstData *setIwbId(int64_t val);
  int getIwbIdFieldLen() const;
  int64_t getBankId() const;
  pair<int64_t, int64_t> getBankIdRange() const;
  SaveInstData *setBankId(int64_t val);
  int getBankIdFieldLen() const;
  int64_t getBankAddr() const;
  pair<int64_t, int64_t> getBankAddrRange() const;
  SaveInstData *setBankAddr(int64_t val);
  int getBankAddrFieldLen() const;
  int64_t getTotalSize() const;
  pair<int64_t, int64_t> getTotalSizeRange() const;
  SaveInstData *setTotalSize(int64_t val);
  int getTotalSizeFieldLen() const;
  int64_t getBankStep() const;
  pair<int64_t, int64_t> getBankStepRange() const;
  SaveInstData *setBankStep(int64_t val);
  int getBankStepFieldLen() const;
  int64_t getBankOffset() const;
  pair<int64_t, int64_t> getBankOffsetRange() const;
  SaveInstData *setBankOffset(int64_t val);
  int getBankOffsetFieldLen() const;
  int64_t getLineSize() const;
  pair<int64_t, int64_t> getLineSizeRange() const;
  SaveInstData *setLineSize(int64_t val);
  int getLineSizeFieldLen() const;
  int64_t getScale() const;
  pair<int64_t, int64_t> getScaleRange() const;
  SaveInstData *setScale(int64_t val);
  int getScaleFieldLen() const;
  int64_t getShiftCut() const;
  pair<int64_t, int64_t> getShiftCutRange() const;
  SaveInstData *setShiftCut(int64_t val);
  int getShiftCutFieldLen() const;
  int64_t getIsInUint8() const;
  pair<int64_t, int64_t> getIsInUint8Range() const;
  SaveInstData *setIsInUint8(int64_t val);
  int getIsInUint8FieldLen() const;
  int64_t getIsOutUint8() const;
  pair<int64_t, int64_t> getIsOutUint8Range() const;
  SaveInstData *setIsOutUint8(int64_t val);
  int getIsOutUint8FieldLen() const;
  int64_t getDdrStep() const;
  pair<int64_t, int64_t> getDdrStepRange() const;
  SaveInstData *setDdrStep(int64_t val);
  int getDdrStepFieldLen() const;
  int64_t getDdrAddr() const;
  pair<int64_t, int64_t> getDdrAddrRange() const;
  SaveInstData *setDdrAddr(int64_t val);
  int getDdrAddrFieldLen() const;

}; // class SaveInstData


} // namespace npuv1
} // namespace nipe
} // namespace cps
// clang-format on
