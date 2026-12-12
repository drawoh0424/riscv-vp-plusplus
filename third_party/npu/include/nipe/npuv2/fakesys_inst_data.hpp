#pragma once
// clang-format off
#include "nipe/npuv2/npuv2_inst_data.hpp"

namespace cps {
namespace nipe {
namespace npuv2 {

class FakeSysInstData final : public Npuv2InstData {
public:
  static unique_ptr<FakeSysInstData> create();
  unique_ptr<FakeSysInstData> clone() const;

public:
  FakeSysInstData();
  ~FakeSysInstData() = default;

public:
  int64_t getOpcode() const;
  int64_t getOptype() const;
  int64_t getWait() const override;
  bool isWaitLoad() const;
  bool isWaitSave() const;
  bool isWaitConv() const;
  bool isWaitMisc() const;
  pair<int64_t, int64_t> getWaitRange() const;
  FakeSysInstData *setWait(const string &str_val);
  FakeSysInstData *setWait(int64_t val) override;
  FakeSysInstData *setWaitLoad();
  FakeSysInstData *setWaitSave();
  FakeSysInstData *setWaitConv();
  FakeSysInstData *setWaitMisc();
  int getWaitFieldLen() const;
  int64_t getRelease() const override;
  bool isReleaseLoad() const;
  bool isReleaseSave() const;
  bool isReleaseConv() const;
  bool isReleaseMisc() const;
  pair<int64_t, int64_t> getReleaseRange() const;
  FakeSysInstData *setRelease(const string &str_val);
  FakeSysInstData *setRelease(int64_t val) override;
  FakeSysInstData *setReleaseLoad();
  FakeSysInstData *setReleaseSave();
  FakeSysInstData *setReleaseConv();
  FakeSysInstData *setReleaseMisc();
  int getReleaseFieldLen() const;
  int64_t getFunct() const;

}; // class FakeSysInstData


} // namespace npuv2
} // namespace nipe
} // namespace cps
// clang-format on
