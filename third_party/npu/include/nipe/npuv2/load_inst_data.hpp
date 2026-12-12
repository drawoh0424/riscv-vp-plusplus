#pragma once
// clang-format off
#include "nipe/npuv2/npuv2_inst_data.hpp"

namespace cps {
namespace nipe {
namespace npuv2 {

class LoadInstData final : public Npuv2InstData {
public:
  static unique_ptr<LoadInstData> create();
  unique_ptr<LoadInstData> clone() const;

public:
  LoadInstData();
  ~LoadInstData() = default;

public:
  int64_t getOpcode() const;
  int64_t getOptype() const;
  int64_t getWait() const override;
  bool isWaitSystem() const;
  bool isWaitSave() const;
  bool isWaitConv() const;
  bool isWaitMisc() const;
  pair<int64_t, int64_t> getWaitRange() const;
  LoadInstData *setWait(const string &str_val);
  LoadInstData *setWait(int64_t val) override;
  LoadInstData *setWaitSystem();
  LoadInstData *setWaitSave();
  LoadInstData *setWaitConv();
  LoadInstData *setWaitMisc();
  int getWaitFieldLen() const;
  int64_t getRelease() const override;
  bool isReleaseSystem() const;
  bool isReleaseSave() const;
  bool isReleaseConv() const;
  bool isReleaseMisc() const;
  pair<int64_t, int64_t> getReleaseRange() const;
  LoadInstData *setRelease(const string &str_val);
  LoadInstData *setRelease(int64_t val) override;
  LoadInstData *setReleaseSystem();
  LoadInstData *setReleaseSave();
  LoadInstData *setReleaseConv();
  LoadInstData *setReleaseMisc();
  int getReleaseFieldLen() const;
  int64_t getLocGid() const;
  pair<int64_t, int64_t> getLocGidRange() const;
  LoadInstData *setLocGid(int64_t val);
  int getLocGidFieldLen() const;
  int64_t getLocBid() const;
  pair<int64_t, int64_t> getLocBidRange() const;
  LoadInstData *setLocBid(int64_t val);
  int getLocBidFieldLen() const;
  int64_t getLocBaddr() const;
  pair<int64_t, int64_t> getLocBaddrRange() const;
  LoadInstData *setLocBaddr(int64_t val);
  int getLocBaddrFieldLen() const;
  int64_t getGlbAddr() const;
  pair<int64_t, int64_t> getGlbAddrRange() const;
  LoadInstData *setGlbAddr(int64_t val);
  int getGlbAddrFieldLen() const;

}; // class LoadInstData


} // namespace npuv2
} // namespace nipe
} // namespace cps
// clang-format on
