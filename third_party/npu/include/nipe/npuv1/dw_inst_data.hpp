#pragma once
// clang-format off
#include "nipe/npuv1/npuv1_inst_data.hpp"

namespace cps {
namespace nipe {
namespace npuv1 {

class DwInstData final : public Npuv1InstData {
public:
  static unique_ptr<DwInstData> create();
  unique_ptr<DwInstData> clone() const;

public:
  DwInstData();
  ~DwInstData() = default;

public:
  int64_t getOpcode() const;
  int64_t getWait() const override;
  bool isWaitConv() const;
  bool isWaitSave() const;
  bool isWaitLoad() const;
  bool isWaitSystem() const;
  pair<int64_t, int64_t> getWaitRange() const;
  DwInstData *setWait(const string &str_val);
  DwInstData *setWait(int64_t val) override;
  DwInstData *setWaitConv();
  DwInstData *setWaitSave();
  DwInstData *setWaitLoad();
  DwInstData *setWaitSystem();
  int getWaitFieldLen() const;
  int64_t getRelease() const override;
  bool isReleaseConv() const;
  bool isReleaseSave() const;
  bool isReleaseLoad() const;
  bool isReleaseSystem() const;
  pair<int64_t, int64_t> getReleaseRange() const;
  DwInstData *setRelease(const string &str_val);
  DwInstData *setRelease(int64_t val) override;
  DwInstData *setReleaseConv();
  DwInstData *setReleaseSave();
  DwInstData *setReleaseLoad();
  DwInstData *setReleaseSystem();
  int getReleaseFieldLen() const;
  int64_t getBankAddrIn() const;
  pair<int64_t, int64_t> getBankAddrInRange() const;
  DwInstData *setBankAddrIn(int64_t val);
  int getBankAddrInFieldLen() const;
  int64_t getPadLeft() const;
  pair<int64_t, int64_t> getPadLeftRange() const;
  DwInstData *setPadLeft(int64_t val);
  int getPadLeftFieldLen() const;
  int64_t getPadTop() const;
  pair<int64_t, int64_t> getPadTopRange() const;
  DwInstData *setPadTop(int64_t val);
  int getPadTopFieldLen() const;
  int64_t getPadRight() const;
  pair<int64_t, int64_t> getPadRightRange() const;
  DwInstData *setPadRight(int64_t val);
  int getPadRightFieldLen() const;
  int64_t getPadBottom() const;
  pair<int64_t, int64_t> getPadBottomRange() const;
  DwInstData *setPadBottom(int64_t val);
  int getPadBottomFieldLen() const;
  int64_t getBankAddrWeight() const;
  pair<int64_t, int64_t> getBankAddrWeightRange() const;
  DwInstData *setBankAddrWeight(int64_t val);
  int getBankAddrWeightFieldLen() const;
  int64_t getBankAddrOut() const;
  pair<int64_t, int64_t> getBankAddrOutRange() const;
  DwInstData *setBankAddrOut(int64_t val);
  int getBankAddrOutFieldLen() const;
  int64_t getBankAddrOffset() const;
  pair<int64_t, int64_t> getBankAddrOffsetRange() const;
  DwInstData *setBankAddrOffset(int64_t val);
  int getBankAddrOffsetFieldLen() const;

}; // class DwInstData


} // namespace npuv1
} // namespace nipe
} // namespace cps
// clang-format on
