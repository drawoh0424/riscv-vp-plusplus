#pragma once
// clang-format off
#include "nipe/npuv2/npuv2_inst_data.hpp"

namespace cps {
namespace nipe {
namespace npuv2 {

class FakeMiscInstData final : public Npuv2InstData {
public:
  static unique_ptr<FakeMiscInstData> create();
  unique_ptr<FakeMiscInstData> clone() const;

public:
  FakeMiscInstData();
  ~FakeMiscInstData() = default;

public:
  int64_t getOpcode() const;
  int64_t getOptype() const;
  int64_t getWait() const override;
  bool isWaitSystem() const;
  bool isWaitLoad() const;
  bool isWaitSave() const;
  bool isWaitConv() const;
  pair<int64_t, int64_t> getWaitRange() const;
  FakeMiscInstData *setWait(const string &str_val);
  FakeMiscInstData *setWait(int64_t val) override;
  FakeMiscInstData *setWaitSystem();
  FakeMiscInstData *setWaitLoad();
  FakeMiscInstData *setWaitSave();
  FakeMiscInstData *setWaitConv();
  int getWaitFieldLen() const;
  int64_t getRelease() const override;
  bool isReleaseSystem() const;
  bool isReleaseLoad() const;
  bool isReleaseSave() const;
  bool isReleaseConv() const;
  pair<int64_t, int64_t> getReleaseRange() const;
  FakeMiscInstData *setRelease(const string &str_val);
  FakeMiscInstData *setRelease(int64_t val) override;
  FakeMiscInstData *setReleaseSystem();
  FakeMiscInstData *setReleaseLoad();
  FakeMiscInstData *setReleaseSave();
  FakeMiscInstData *setReleaseConv();
  int getReleaseFieldLen() const;

}; // class FakeMiscInstData


} // namespace npuv2
} // namespace nipe
} // namespace cps
// clang-format on
