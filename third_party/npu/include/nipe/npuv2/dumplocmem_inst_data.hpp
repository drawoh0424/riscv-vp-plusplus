#pragma once
// clang-format off
#include "nipe/npuv2/npuv2_inst_data.hpp"

namespace cps {
namespace nipe {
namespace npuv2 {

class DumpLocMemInstData final : public Npuv2InstData {
public:
  static unique_ptr<DumpLocMemInstData> create();
  unique_ptr<DumpLocMemInstData> clone() const;

public:
  DumpLocMemInstData();
  ~DumpLocMemInstData() = default;

public:
  int64_t getOpcode() const;
  int64_t getOptype() const;
  int64_t getWait() const override;
  bool isWaitLoad() const;
  bool isWaitSave() const;
  bool isWaitConv() const;
  bool isWaitMisc() const;
  pair<int64_t, int64_t> getWaitRange() const;
  DumpLocMemInstData *setWait(const string &str_val);
  DumpLocMemInstData *setWait(int64_t val) override;
  DumpLocMemInstData *setWaitLoad();
  DumpLocMemInstData *setWaitSave();
  DumpLocMemInstData *setWaitConv();
  DumpLocMemInstData *setWaitMisc();
  int getWaitFieldLen() const;
  int64_t getRelease() const override;
  bool isReleaseLoad() const;
  bool isReleaseSave() const;
  bool isReleaseConv() const;
  bool isReleaseMisc() const;
  pair<int64_t, int64_t> getReleaseRange() const;
  DumpLocMemInstData *setRelease(const string &str_val);
  DumpLocMemInstData *setRelease(int64_t val) override;
  DumpLocMemInstData *setReleaseLoad();
  DumpLocMemInstData *setReleaseSave();
  DumpLocMemInstData *setReleaseConv();
  DumpLocMemInstData *setReleaseMisc();
  int getReleaseFieldLen() const;
  int64_t getFunct() const;
  int64_t getLocGid() const;
  pair<int64_t, int64_t> getLocGidRange() const;
  DumpLocMemInstData *setLocGid(int64_t val);
  int getLocGidFieldLen() const;

}; // class DumpLocMemInstData


} // namespace npuv2
} // namespace nipe
} // namespace cps
// clang-format on
