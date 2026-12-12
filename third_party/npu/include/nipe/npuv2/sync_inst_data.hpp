#pragma once
// clang-format off
#include "nipe/npuv2/npuv2_inst_data.hpp"

namespace cps {
namespace nipe {
namespace npuv2 {

class SyncInstData final : public Npuv2InstData {
public:
  static unique_ptr<SyncInstData> create();
  unique_ptr<SyncInstData> clone() const;

public:
  SyncInstData();
  ~SyncInstData() = default;

public:
  int64_t getOpcode() const;
  int64_t getOptype() const;
  int64_t getWait() const override;
  bool isWaitLoad() const;
  bool isWaitSave() const;
  bool isWaitConv() const;
  bool isWaitMisc() const;
  pair<int64_t, int64_t> getWaitRange() const;
  SyncInstData *setWait(const string &str_val);
  SyncInstData *setWait(int64_t val) override;
  SyncInstData *setWaitLoad();
  SyncInstData *setWaitSave();
  SyncInstData *setWaitConv();
  SyncInstData *setWaitMisc();
  int getWaitFieldLen() const;
  int64_t getRelease() const override;
  bool isReleaseLoad() const;
  bool isReleaseSave() const;
  bool isReleaseConv() const;
  bool isReleaseMisc() const;
  pair<int64_t, int64_t> getReleaseRange() const;
  SyncInstData *setRelease(const string &str_val);
  SyncInstData *setRelease(int64_t val) override;
  SyncInstData *setReleaseLoad();
  SyncInstData *setReleaseSave();
  SyncInstData *setReleaseConv();
  SyncInstData *setReleaseMisc();
  int getReleaseFieldLen() const;
  int64_t getFunct() const;
  int64_t getExtWait() const;
  pair<int64_t, int64_t> getExtWaitRange() const;
  SyncInstData *setExtWait(int64_t val);
  int getExtWaitFieldLen() const;
  int64_t getHskSet() const;
  pair<int64_t, int64_t> getHskSetRange() const;
  SyncInstData *setHskSet(int64_t val);
  int getHskSetFieldLen() const;
  int64_t getIrqCode() const;
  pair<int64_t, int64_t> getIrqCodeRange() const;
  SyncInstData *setIrqCode(int64_t val);
  int getIrqCodeFieldLen() const;

}; // class SyncInstData


} // namespace npuv2
} // namespace nipe
} // namespace cps
// clang-format on
