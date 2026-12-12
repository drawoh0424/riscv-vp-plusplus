#pragma once
// clang-format off
#include "nipe/npuv2/npuv2_inst_data.hpp"

namespace cps {
namespace nipe {
namespace npuv2 {

class EleActInstData final : public Npuv2InstData {
public:
  static unique_ptr<EleActInstData> create();
  unique_ptr<EleActInstData> clone() const;

public:
  EleActInstData();
  ~EleActInstData() = default;

public:
  int64_t getOpcode() const;
  int64_t getOptype() const;
  int64_t getWait() const override;
  bool isWaitSystem() const;
  bool isWaitLoad() const;
  bool isWaitSave() const;
  bool isWaitConv() const;
  pair<int64_t, int64_t> getWaitRange() const;
  EleActInstData *setWait(const string &str_val);
  EleActInstData *setWait(int64_t val) override;
  EleActInstData *setWaitSystem();
  EleActInstData *setWaitLoad();
  EleActInstData *setWaitSave();
  EleActInstData *setWaitConv();
  int getWaitFieldLen() const;
  int64_t getRelease() const override;
  bool isReleaseSystem() const;
  bool isReleaseLoad() const;
  bool isReleaseSave() const;
  bool isReleaseConv() const;
  pair<int64_t, int64_t> getReleaseRange() const;
  EleActInstData *setRelease(const string &str_val);
  EleActInstData *setRelease(int64_t val) override;
  EleActInstData *setReleaseSystem();
  EleActInstData *setReleaseLoad();
  EleActInstData *setReleaseSave();
  EleActInstData *setReleaseConv();
  int getReleaseFieldLen() const;
  int64_t getFmpIAddr() const;
  pair<int64_t, int64_t> getFmpIAddrRange() const;
  EleActInstData *setFmpIAddr(int64_t val);
  int getFmpIAddrFieldLen() const;
  int64_t getFmpOAddr() const;
  pair<int64_t, int64_t> getFmpOAddrRange() const;
  EleActInstData *setFmpOAddr(int64_t val);
  int getFmpOAddrFieldLen() const;
  int64_t getOffset() const;
  pair<int64_t, int64_t> getOffsetRange() const;
  EleActInstData *setOffset(int64_t val);
  int getOffsetFieldLen() const;
  int64_t getBottomBorder() const;
  pair<int64_t, int64_t> getBottomBorderRange() const;
  EleActInstData *setBottomBorder(int64_t val);
  int getBottomBorderFieldLen() const;
  int64_t getFmpIAddrB() const;
  pair<int64_t, int64_t> getFmpIAddrBRange() const;
  EleActInstData *setFmpIAddrB(int64_t val);
  int getFmpIAddrBFieldLen() const;

}; // class EleActInstData


} // namespace npuv2
} // namespace nipe
} // namespace cps
// clang-format on
