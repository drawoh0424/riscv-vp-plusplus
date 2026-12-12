#pragma once
// clang-format off
#include "nipe/npuv2/npuv2_inst_data.hpp"

namespace cps {
namespace nipe {
namespace npuv2 {

class SaveInstData final : public Npuv2InstData {
public:
  static unique_ptr<SaveInstData> create();
  unique_ptr<SaveInstData> clone() const;

public:
  SaveInstData();
  ~SaveInstData() = default;

public:
  int64_t getOpcode() const;
  int64_t getOptype() const;
  int64_t getWait() const override;
  bool isWaitSystem() const;
  bool isWaitLoad() const;
  bool isWaitConv() const;
  bool isWaitMisc() const;
  pair<int64_t, int64_t> getWaitRange() const;
  SaveInstData *setWait(const string &str_val);
  SaveInstData *setWait(int64_t val) override;
  SaveInstData *setWaitSystem();
  SaveInstData *setWaitLoad();
  SaveInstData *setWaitConv();
  SaveInstData *setWaitMisc();
  int getWaitFieldLen() const;
  int64_t getRelease() const override;
  bool isReleaseSystem() const;
  bool isReleaseLoad() const;
  bool isReleaseConv() const;
  bool isReleaseMisc() const;
  pair<int64_t, int64_t> getReleaseRange() const;
  SaveInstData *setRelease(const string &str_val);
  SaveInstData *setRelease(int64_t val) override;
  SaveInstData *setReleaseSystem();
  SaveInstData *setReleaseLoad();
  SaveInstData *setReleaseConv();
  SaveInstData *setReleaseMisc();
  int getReleaseFieldLen() const;
  int64_t getLocGid() const;
  pair<int64_t, int64_t> getLocGidRange() const;
  SaveInstData *setLocGid(int64_t val);
  int getLocGidFieldLen() const;
  int64_t getLocBid() const;
  pair<int64_t, int64_t> getLocBidRange() const;
  SaveInstData *setLocBid(int64_t val);
  int getLocBidFieldLen() const;
  int64_t getLocBaddr() const;
  pair<int64_t, int64_t> getLocBaddrRange() const;
  SaveInstData *setLocBaddr(int64_t val);
  int getLocBaddrFieldLen() const;
  int64_t getGlbAddr() const;
  pair<int64_t, int64_t> getGlbAddrRange() const;
  SaveInstData *setGlbAddr(int64_t val);
  int getGlbAddrFieldLen() const;

}; // class SaveInstData


} // namespace npuv2
} // namespace nipe
} // namespace cps
// clang-format on
