#pragma once
// clang-format off
#include "nipe/npuv2/npuv2_inst_data.hpp"

namespace cps {
namespace nipe {
namespace npuv2 {

class ConvInstData final : public Npuv2InstData {
public:
  static unique_ptr<ConvInstData> create();
  unique_ptr<ConvInstData> clone() const;

public:
  ConvInstData();
  ~ConvInstData() = default;

public:
  int64_t getOpcode() const;
  int64_t getOptype() const;
  int64_t getWait() const override;
  bool isWaitSystem() const;
  bool isWaitLoad() const;
  bool isWaitSave() const;
  bool isWaitMisc() const;
  pair<int64_t, int64_t> getWaitRange() const;
  ConvInstData *setWait(const string &str_val);
  ConvInstData *setWait(int64_t val) override;
  ConvInstData *setWaitSystem();
  ConvInstData *setWaitLoad();
  ConvInstData *setWaitSave();
  ConvInstData *setWaitMisc();
  int getWaitFieldLen() const;
  int64_t getRelease() const override;
  bool isReleaseSystem() const;
  bool isReleaseLoad() const;
  bool isReleaseSave() const;
  bool isReleaseMisc() const;
  pair<int64_t, int64_t> getReleaseRange() const;
  ConvInstData *setRelease(const string &str_val);
  ConvInstData *setRelease(int64_t val) override;
  ConvInstData *setReleaseSystem();
  ConvInstData *setReleaseLoad();
  ConvInstData *setReleaseSave();
  ConvInstData *setReleaseMisc();
  int getReleaseFieldLen() const;
  int64_t getLeftBorder() const;
  pair<int64_t, int64_t> getLeftBorderRange() const;
  ConvInstData *setLeftBorder(int64_t val);
  int getLeftBorderFieldLen() const;
  int64_t getRightRem() const;
  pair<int64_t, int64_t> getRightRemRange() const;
  ConvInstData *setRightRem(int64_t val);
  int getRightRemFieldLen() const;
  int64_t getTopBorder() const;
  pair<int64_t, int64_t> getTopBorderRange() const;
  ConvInstData *setTopBorder(int64_t val);
  int getTopBorderFieldLen() const;
  int64_t getBottomBorder() const;
  pair<int64_t, int64_t> getBottomBorderRange() const;
  ConvInstData *setBottomBorder(int64_t val);
  int getBottomBorderFieldLen() const;
  int64_t getFmpIAddr() const;
  pair<int64_t, int64_t> getFmpIAddrRange() const;
  ConvInstData *setFmpIAddr(int64_t val);
  int getFmpIAddrFieldLen() const;
  int64_t getFmpOAddr() const;
  pair<int64_t, int64_t> getFmpOAddrRange() const;
  ConvInstData *setFmpOAddr(int64_t val);
  int getFmpOAddrFieldLen() const;

}; // class ConvInstData


} // namespace npuv2
} // namespace nipe
} // namespace cps
// clang-format on
