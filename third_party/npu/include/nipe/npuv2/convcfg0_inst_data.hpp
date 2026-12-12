#pragma once
// clang-format off
#include "nipe/npuv2/npuv2_inst_data.hpp"

namespace cps {
namespace nipe {
namespace npuv2 {

class ConvCfg0InstData final : public Npuv2InstData {
public:
  static unique_ptr<ConvCfg0InstData> create();
  unique_ptr<ConvCfg0InstData> clone() const;

public:
  ConvCfg0InstData();
  ~ConvCfg0InstData() = default;

public:
  int64_t getOpcode() const;
  int64_t getOptype() const;
  int64_t getCfgType() const;
  int64_t getWgtWAddrJump() const;
  pair<int64_t, int64_t> getWgtWAddrJumpRange() const;
  ConvCfg0InstData *setWgtWAddrJump(int64_t val);
  int getWgtWAddrJumpFieldLen() const;
  int64_t getStrideHNext() const;
  pair<int64_t, int64_t> getStrideHNextRange() const;
  ConvCfg0InstData *setStrideHNext(int64_t val);
  int getStrideHNextFieldLen() const;
  int64_t getBidOut() const;
  pair<int64_t, int64_t> getBidOutRange() const;
  ConvCfg0InstData *setBidOut(int64_t val);
  int getBidOutFieldLen() const;
  int64_t getRowOut() const;
  pair<int64_t, int64_t> getRowOutRange() const;
  ConvCfg0InstData *setRowOut(int64_t val);
  int getRowOutFieldLen() const;
  int64_t getFusion() const;
  pair<int64_t, int64_t> getFusionRange() const;
  ConvCfg0InstData *setFusion(int64_t val);
  int getFusionFieldLen() const;
  int64_t getBiasAddr() const;
  pair<int64_t, int64_t> getBiasAddrRange() const;
  ConvCfg0InstData *setBiasAddr(int64_t val);
  int getBiasAddrFieldLen() const;
  int64_t getRowIn() const;
  pair<int64_t, int64_t> getRowInRange() const;
  ConvCfg0InstData *setRowIn(int64_t val);
  int getRowInFieldLen() const;
  int64_t getTbdDivSh() const;
  pair<int64_t, int64_t> getTbdDivShRange() const;
  ConvCfg0InstData *setTbdDivSh(int64_t val);
  int getTbdDivShFieldLen() const;
  int64_t getTbdBankOffset() const;
  pair<int64_t, int64_t> getTbdBankOffsetRange() const;
  ConvCfg0InstData *setTbdBankOffset(int64_t val);
  int getTbdBankOffsetFieldLen() const;
  int64_t getWgtAddr() const;
  pair<int64_t, int64_t> getWgtAddrRange() const;
  ConvCfg0InstData *setWgtAddr(int64_t val);
  int getWgtAddrFieldLen() const;

}; // class ConvCfg0InstData


} // namespace npuv2
} // namespace nipe
} // namespace cps
// clang-format on
