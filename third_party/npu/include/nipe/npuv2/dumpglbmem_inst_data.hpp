#pragma once
// clang-format off
#include "nipe/npuv2/npuv2_inst_data.hpp"

namespace cps {
namespace nipe {
namespace npuv2 {

class DumpGlbMemInstData final : public Npuv2InstData {
public:
  static unique_ptr<DumpGlbMemInstData> create();
  unique_ptr<DumpGlbMemInstData> clone() const;

public:
  DumpGlbMemInstData();
  ~DumpGlbMemInstData() = default;

public:
  int64_t getOpcode() const;
  int64_t getOptype() const;
  int64_t getWait() const override;
  bool isWaitLoad() const;
  bool isWaitSave() const;
  bool isWaitConv() const;
  bool isWaitMisc() const;
  pair<int64_t, int64_t> getWaitRange() const;
  DumpGlbMemInstData *setWait(const string &str_val);
  DumpGlbMemInstData *setWait(int64_t val) override;
  DumpGlbMemInstData *setWaitLoad();
  DumpGlbMemInstData *setWaitSave();
  DumpGlbMemInstData *setWaitConv();
  DumpGlbMemInstData *setWaitMisc();
  int getWaitFieldLen() const;
  int64_t getRelease() const override;
  bool isReleaseLoad() const;
  bool isReleaseSave() const;
  bool isReleaseConv() const;
  bool isReleaseMisc() const;
  pair<int64_t, int64_t> getReleaseRange() const;
  DumpGlbMemInstData *setRelease(const string &str_val);
  DumpGlbMemInstData *setRelease(int64_t val) override;
  DumpGlbMemInstData *setReleaseLoad();
  DumpGlbMemInstData *setReleaseSave();
  DumpGlbMemInstData *setReleaseConv();
  DumpGlbMemInstData *setReleaseMisc();
  int getReleaseFieldLen() const;
  int64_t getFunct() const;
  int64_t getGlbSize() const;
  pair<int64_t, int64_t> getGlbSizeRange() const;
  DumpGlbMemInstData *setGlbSize(int64_t val);
  int getGlbSizeFieldLen() const;
  int64_t getGlbAddr() const;
  pair<int64_t, int64_t> getGlbAddrRange() const;
  DumpGlbMemInstData *setGlbAddr(int64_t val);
  int getGlbAddrFieldLen() const;

}; // class DumpGlbMemInstData


} // namespace npuv2
} // namespace nipe
} // namespace cps
// clang-format on
