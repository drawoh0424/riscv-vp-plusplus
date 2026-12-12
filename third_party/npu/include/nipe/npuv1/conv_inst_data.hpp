#pragma once
// clang-format off
#include "nipe/npuv1/npuv1_inst_data.hpp"

namespace cps {
namespace nipe {
namespace npuv1 {

class ConvInstData final : public Npuv1InstData {
public:
  static unique_ptr<ConvInstData> create();
  unique_ptr<ConvInstData> clone() const;

public:
  ConvInstData();
  ~ConvInstData() = default;

public:
  int64_t getOpcode() const;
  int64_t getWait() const override;
  bool isWaitMisc() const;
  bool isWaitSave() const;
  bool isWaitLoad() const;
  bool isWaitSystem() const;
  pair<int64_t, int64_t> getWaitRange() const;
  ConvInstData *setWait(const string &str_val);
  ConvInstData *setWait(int64_t val) override;
  ConvInstData *setWaitMisc();
  ConvInstData *setWaitSave();
  ConvInstData *setWaitLoad();
  ConvInstData *setWaitSystem();
  int getWaitFieldLen() const;
  int64_t getRelease() const override;
  bool isReleaseMisc() const;
  bool isReleaseSave() const;
  bool isReleaseLoad() const;
  bool isReleaseSystem() const;
  pair<int64_t, int64_t> getReleaseRange() const;
  ConvInstData *setRelease(const string &str_val);
  ConvInstData *setRelease(int64_t val) override;
  ConvInstData *setReleaseMisc();
  ConvInstData *setReleaseSave();
  ConvInstData *setReleaseLoad();
  ConvInstData *setReleaseSystem();
  int getReleaseFieldLen() const;
  int64_t getBankAddrIn() const;
  pair<int64_t, int64_t> getBankAddrInRange() const;
  ConvInstData *setBankAddrIn(int64_t val);
  int getBankAddrInFieldLen() const;
  int64_t getPadLeft() const;
  pair<int64_t, int64_t> getPadLeftRange() const;
  ConvInstData *setPadLeft(int64_t val);
  int getPadLeftFieldLen() const;
  int64_t getPadTop() const;
  pair<int64_t, int64_t> getPadTopRange() const;
  ConvInstData *setPadTop(int64_t val);
  int getPadTopFieldLen() const;
  int64_t getPadRight() const;
  pair<int64_t, int64_t> getPadRightRange() const;
  ConvInstData *setPadRight(int64_t val);
  int getPadRightFieldLen() const;
  int64_t getPadBottom() const;
  pair<int64_t, int64_t> getPadBottomRange() const;
  ConvInstData *setPadBottom(int64_t val);
  int getPadBottomFieldLen() const;
  int64_t getBankIdOut() const;
  pair<int64_t, int64_t> getBankIdOutRange() const;
  ConvInstData *setBankIdOut(int64_t val);
  int getBankIdOutFieldLen() const;
  int64_t getRowOffset() const;
  pair<int64_t, int64_t> getRowOffsetRange() const;
  ConvInstData *setRowOffset(int64_t val);
  int getRowOffsetFieldLen() const;
  int64_t getBankAddrWeight() const;
  pair<int64_t, int64_t> getBankAddrWeightRange() const;
  ConvInstData *setBankAddrWeight(int64_t val);
  int getBankAddrWeightFieldLen() const;
  int64_t getBankAddrOut() const;
  pair<int64_t, int64_t> getBankAddrOutRange() const;
  ConvInstData *setBankAddrOut(int64_t val);
  int getBankAddrOutFieldLen() const;
  int64_t getBankAddrOffset() const;
  pair<int64_t, int64_t> getBankAddrOffsetRange() const;
  ConvInstData *setBankAddrOffset(int64_t val);
  int getBankAddrOffsetFieldLen() const;

}; // class ConvInstData


} // namespace npuv1
} // namespace nipe
} // namespace cps
// clang-format on
