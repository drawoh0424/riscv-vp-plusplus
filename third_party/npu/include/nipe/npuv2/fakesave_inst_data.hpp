#pragma once
// clang-format off
#include "nipe/npuv2/npuv2_inst_data.hpp"

namespace cps {
namespace nipe {
namespace npuv2 {

class FakeSaveInstData final : public Npuv2InstData {
public:
  static unique_ptr<FakeSaveInstData> create();
  unique_ptr<FakeSaveInstData> clone() const;

public:
  FakeSaveInstData();
  ~FakeSaveInstData() = default;

public:
  int64_t getOpcode() const;
  int64_t getOptype() const;
  int64_t getWait() const override;
  bool isWaitSystem() const;
  bool isWaitLoad() const;
  bool isWaitConv() const;
  bool isWaitMisc() const;
  pair<int64_t, int64_t> getWaitRange() const;
  FakeSaveInstData *setWait(const string &str_val);
  FakeSaveInstData *setWait(int64_t val) override;
  FakeSaveInstData *setWaitSystem();
  FakeSaveInstData *setWaitLoad();
  FakeSaveInstData *setWaitConv();
  FakeSaveInstData *setWaitMisc();
  int getWaitFieldLen() const;
  int64_t getRelease() const override;
  bool isReleaseSystem() const;
  bool isReleaseLoad() const;
  bool isReleaseConv() const;
  bool isReleaseMisc() const;
  pair<int64_t, int64_t> getReleaseRange() const;
  FakeSaveInstData *setRelease(const string &str_val);
  FakeSaveInstData *setRelease(int64_t val) override;
  FakeSaveInstData *setReleaseSystem();
  FakeSaveInstData *setReleaseLoad();
  FakeSaveInstData *setReleaseConv();
  FakeSaveInstData *setReleaseMisc();
  int getReleaseFieldLen() const;

}; // class FakeSaveInstData


} // namespace npuv2
} // namespace nipe
} // namespace cps
// clang-format on
