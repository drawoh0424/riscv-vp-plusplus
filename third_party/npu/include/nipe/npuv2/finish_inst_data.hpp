#pragma once
// clang-format off
#include "nipe/npuv2/npuv2_inst_data.hpp"

namespace cps {
namespace nipe {
namespace npuv2 {

class FinishInstData final : public Npuv2InstData {
public:
  static unique_ptr<FinishInstData> create();
  unique_ptr<FinishInstData> clone() const;

public:
  FinishInstData();
  ~FinishInstData() = default;

public:
  int64_t getOpcode() const;
  int64_t getOptype() const;
  int64_t getWait() const override;
  bool isWaitLoad() const;
  bool isWaitSave() const;
  bool isWaitConv() const;
  bool isWaitMisc() const;
  pair<int64_t, int64_t> getWaitRange() const;
  FinishInstData *setWait(const string &str_val);
  FinishInstData *setWait(int64_t val) override;
  FinishInstData *setWaitLoad();
  FinishInstData *setWaitSave();
  FinishInstData *setWaitConv();
  FinishInstData *setWaitMisc();
  int getWaitFieldLen() const;
  int64_t getRelease() const override;
  bool isReleaseLoad() const;
  bool isReleaseSave() const;
  bool isReleaseConv() const;
  bool isReleaseMisc() const;
  pair<int64_t, int64_t> getReleaseRange() const;
  FinishInstData *setRelease(const string &str_val);
  FinishInstData *setRelease(int64_t val) override;
  FinishInstData *setReleaseLoad();
  FinishInstData *setReleaseSave();
  FinishInstData *setReleaseConv();
  FinishInstData *setReleaseMisc();
  int getReleaseFieldLen() const;
  int64_t getFunct() const;

}; // class FinishInstData


} // namespace npuv2
} // namespace nipe
} // namespace cps
// clang-format on
