#pragma once
// clang-format off
#include "nipe/npuv1/npuv1_inst_data.hpp"

namespace cps {
namespace nipe {
namespace npuv1 {

class PoolInstData final : public Npuv1InstData {
public:
  static unique_ptr<PoolInstData> create();
  unique_ptr<PoolInstData> clone() const;

public:
  PoolInstData();
  ~PoolInstData() = default;

public:
  int64_t getOpcode() const;
  int64_t getWait() const override;
  bool isWaitConv() const;
  bool isWaitSave() const;
  bool isWaitLoad() const;
  bool isWaitSystem() const;
  pair<int64_t, int64_t> getWaitRange() const;
  PoolInstData *setWait(const string &str_val);
  PoolInstData *setWait(int64_t val) override;
  PoolInstData *setWaitConv();
  PoolInstData *setWaitSave();
  PoolInstData *setWaitLoad();
  PoolInstData *setWaitSystem();
  int getWaitFieldLen() const;
  int64_t getRelease() const override;
  bool isReleaseConv() const;
  bool isReleaseSave() const;
  bool isReleaseLoad() const;
  bool isReleaseSystem() const;
  pair<int64_t, int64_t> getReleaseRange() const;
  PoolInstData *setRelease(const string &str_val);
  PoolInstData *setRelease(int64_t val) override;
  PoolInstData *setReleaseConv();
  PoolInstData *setReleaseSave();
  PoolInstData *setReleaseLoad();
  PoolInstData *setReleaseSystem();
  int getReleaseFieldLen() const;
  int64_t getBankIdIn() const;
  pair<int64_t, int64_t> getBankIdInRange() const;
  PoolInstData *setBankIdIn(int64_t val);
  int getBankIdInFieldLen() const;
  int64_t getBankIdOut() const;
  pair<int64_t, int64_t> getBankIdOutRange() const;
  PoolInstData *setBankIdOut(int64_t val);
  int getBankIdOutFieldLen() const;
  int64_t getPadLeft() const;
  pair<int64_t, int64_t> getPadLeftRange() const;
  PoolInstData *setPadLeft(int64_t val);
  int getPadLeftFieldLen() const;
  int64_t getPadTop() const;
  pair<int64_t, int64_t> getPadTopRange() const;
  PoolInstData *setPadTop(int64_t val);
  int getPadTopFieldLen() const;
  int64_t getPadRight() const;
  pair<int64_t, int64_t> getPadRightRange() const;
  PoolInstData *setPadRight(int64_t val);
  int getPadRightFieldLen() const;
  int64_t getPadBottom() const;
  pair<int64_t, int64_t> getPadBottomRange() const;
  PoolInstData *setPadBottom(int64_t val);
  int getPadBottomFieldLen() const;
  int64_t getBankAddrIn() const;
  pair<int64_t, int64_t> getBankAddrInRange() const;
  PoolInstData *setBankAddrIn(int64_t val);
  int getBankAddrInFieldLen() const;
  int64_t getBankAddrOut() const;
  pair<int64_t, int64_t> getBankAddrOutRange() const;
  PoolInstData *setBankAddrOut(int64_t val);
  int getBankAddrOutFieldLen() const;

}; // class PoolInstData


} // namespace npuv1
} // namespace nipe
} // namespace cps
// clang-format on
