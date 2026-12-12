#pragma once
// clang-format off
#include "nipe/npuv2/npuv2_inst_data.hpp"

namespace cps {
namespace nipe {
namespace npuv2 {

class FakeConvInstData final : public Npuv2InstData {
public:
  static unique_ptr<FakeConvInstData> create();
  unique_ptr<FakeConvInstData> clone() const;

public:
  FakeConvInstData();
  ~FakeConvInstData() = default;

public:
  int64_t getOpcode() const;
  int64_t getOptype() const;
  int64_t getWait() const override;
  bool isWaitSystem() const;
  bool isWaitLoad() const;
  bool isWaitSave() const;
  bool isWaitMisc() const;
  pair<int64_t, int64_t> getWaitRange() const;
  FakeConvInstData *setWait(const string &str_val);
  FakeConvInstData *setWait(int64_t val) override;
  FakeConvInstData *setWaitSystem();
  FakeConvInstData *setWaitLoad();
  FakeConvInstData *setWaitSave();
  FakeConvInstData *setWaitMisc();
  int getWaitFieldLen() const;
  int64_t getRelease() const override;
  bool isReleaseSystem() const;
  bool isReleaseLoad() const;
  bool isReleaseSave() const;
  bool isReleaseMisc() const;
  pair<int64_t, int64_t> getReleaseRange() const;
  FakeConvInstData *setRelease(const string &str_val);
  FakeConvInstData *setRelease(int64_t val) override;
  FakeConvInstData *setReleaseSystem();
  FakeConvInstData *setReleaseLoad();
  FakeConvInstData *setReleaseSave();
  FakeConvInstData *setReleaseMisc();
  int getReleaseFieldLen() const;

}; // class FakeConvInstData


} // namespace npuv2
} // namespace nipe
} // namespace cps
// clang-format on
