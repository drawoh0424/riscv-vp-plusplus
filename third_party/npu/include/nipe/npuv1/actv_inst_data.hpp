#pragma once
// clang-format off
#include "nipe/npuv1/npuv1_inst_data.hpp"

namespace cps {
namespace nipe {
namespace npuv1 {

class ActvInstData final : public Npuv1InstData {
public:
  static unique_ptr<ActvInstData> create();
  unique_ptr<ActvInstData> clone() const;

public:
  ActvInstData();
  ~ActvInstData() = default;

public:
  int64_t getOpcode() const;
  int64_t getWait() const override;
  bool isWaitConv() const;
  bool isWaitSave() const;
  bool isWaitLoad() const;
  bool isWaitSystem() const;
  pair<int64_t, int64_t> getWaitRange() const;
  ActvInstData *setWait(const string &str_val);
  ActvInstData *setWait(int64_t val) override;
  ActvInstData *setWaitConv();
  ActvInstData *setWaitSave();
  ActvInstData *setWaitLoad();
  ActvInstData *setWaitSystem();
  int getWaitFieldLen() const;
  int64_t getRelease() const override;
  bool isReleaseConv() const;
  bool isReleaseSave() const;
  bool isReleaseLoad() const;
  bool isReleaseSystem() const;
  pair<int64_t, int64_t> getReleaseRange() const;
  ActvInstData *setRelease(const string &str_val);
  ActvInstData *setRelease(int64_t val) override;
  ActvInstData *setReleaseConv();
  ActvInstData *setReleaseSave();
  ActvInstData *setReleaseLoad();
  ActvInstData *setReleaseSystem();
  int getReleaseFieldLen() const;
  int64_t getBankAddrIn() const;
  pair<int64_t, int64_t> getBankAddrInRange() const;
  ActvInstData *setBankAddrIn(int64_t val);
  int getBankAddrInFieldLen() const;
  int64_t getBankAddrOut() const;
  pair<int64_t, int64_t> getBankAddrOutRange() const;
  ActvInstData *setBankAddrOut(int64_t val);
  int getBankAddrOutFieldLen() const;

}; // class ActvInstData


} // namespace npuv1
} // namespace nipe
} // namespace cps
// clang-format on
