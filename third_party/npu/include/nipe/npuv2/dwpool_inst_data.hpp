#pragma once
// clang-format off
#include "nipe/npuv2/npuv2_inst_data.hpp"

namespace cps {
namespace nipe {
namespace npuv2 {

class DwPoolInstData final : public Npuv2InstData {
public:
  static unique_ptr<DwPoolInstData> create();
  unique_ptr<DwPoolInstData> clone() const;

public:
  DwPoolInstData();
  ~DwPoolInstData() = default;

public:
  int64_t getOpcode() const;
  int64_t getOptype() const;
  int64_t getWait() const override;
  bool isWaitSystem() const;
  bool isWaitLoad() const;
  bool isWaitSave() const;
  bool isWaitConv() const;
  pair<int64_t, int64_t> getWaitRange() const;
  DwPoolInstData *setWait(const string &str_val);
  DwPoolInstData *setWait(int64_t val) override;
  DwPoolInstData *setWaitSystem();
  DwPoolInstData *setWaitLoad();
  DwPoolInstData *setWaitSave();
  DwPoolInstData *setWaitConv();
  int getWaitFieldLen() const;
  int64_t getRelease() const override;
  bool isReleaseSystem() const;
  bool isReleaseLoad() const;
  bool isReleaseSave() const;
  bool isReleaseConv() const;
  pair<int64_t, int64_t> getReleaseRange() const;
  DwPoolInstData *setRelease(const string &str_val);
  DwPoolInstData *setRelease(int64_t val) override;
  DwPoolInstData *setReleaseSystem();
  DwPoolInstData *setReleaseLoad();
  DwPoolInstData *setReleaseSave();
  DwPoolInstData *setReleaseConv();
  int getReleaseFieldLen() const;
  int64_t getFmpIAddr() const;
  pair<int64_t, int64_t> getFmpIAddrRange() const;
  DwPoolInstData *setFmpIAddr(int64_t val);
  int getFmpIAddrFieldLen() const;
  int64_t getFmpOAddr() const;
  pair<int64_t, int64_t> getFmpOAddrRange() const;
  DwPoolInstData *setFmpOAddr(int64_t val);
  int getFmpOAddrFieldLen() const;
  int64_t getOffset() const;
  pair<int64_t, int64_t> getOffsetRange() const;
  DwPoolInstData *setOffset(int64_t val);
  int getOffsetFieldLen() const;
  int64_t getBottomBorder() const;
  pair<int64_t, int64_t> getBottomBorderRange() const;
  DwPoolInstData *setBottomBorder(int64_t val);
  int getBottomBorderFieldLen() const;
  int64_t getTopBorder() const;
  pair<int64_t, int64_t> getTopBorderRange() const;
  DwPoolInstData *setTopBorder(int64_t val);
  int getTopBorderFieldLen() const;
  int64_t getLeftBorder() const;
  pair<int64_t, int64_t> getLeftBorderRange() const;
  DwPoolInstData *setLeftBorder(int64_t val);
  int getLeftBorderFieldLen() const;
  int64_t getRightRem() const;
  pair<int64_t, int64_t> getRightRemRange() const;
  DwPoolInstData *setRightRem(int64_t val);
  int getRightRemFieldLen() const;

}; // class DwPoolInstData


} // namespace npuv2
} // namespace nipe
} // namespace cps
// clang-format on
