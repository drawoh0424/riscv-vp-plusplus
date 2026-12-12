#pragma once
// clang-format off
#include "nipe/npuv2/npuv2_inst_data.hpp"

namespace cps {
namespace nipe {
namespace npuv2 {

class FakeLoadInstData final : public Npuv2InstData {
public:
  static unique_ptr<FakeLoadInstData> create();
  unique_ptr<FakeLoadInstData> clone() const;

public:
  FakeLoadInstData();
  ~FakeLoadInstData() = default;

public:
  int64_t getOpcode() const;
  int64_t getOptype() const;
  int64_t getWait() const override;
  bool isWaitSystem() const;
  bool isWaitSave() const;
  bool isWaitConv() const;
  bool isWaitMisc() const;
  pair<int64_t, int64_t> getWaitRange() const;
  FakeLoadInstData *setWait(const string &str_val);
  FakeLoadInstData *setWait(int64_t val) override;
  FakeLoadInstData *setWaitSystem();
  FakeLoadInstData *setWaitSave();
  FakeLoadInstData *setWaitConv();
  FakeLoadInstData *setWaitMisc();
  int getWaitFieldLen() const;
  int64_t getRelease() const override;
  bool isReleaseSystem() const;
  bool isReleaseSave() const;
  bool isReleaseConv() const;
  bool isReleaseMisc() const;
  pair<int64_t, int64_t> getReleaseRange() const;
  FakeLoadInstData *setRelease(const string &str_val);
  FakeLoadInstData *setRelease(int64_t val) override;
  FakeLoadInstData *setReleaseSystem();
  FakeLoadInstData *setReleaseSave();
  FakeLoadInstData *setReleaseConv();
  FakeLoadInstData *setReleaseMisc();
  int getReleaseFieldLen() const;

}; // class FakeLoadInstData


} // namespace npuv2
} // namespace nipe
} // namespace cps
// clang-format on
