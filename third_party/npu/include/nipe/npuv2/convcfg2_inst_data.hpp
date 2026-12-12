#pragma once
// clang-format off
#include "nipe/npuv2/npuv2_inst_data.hpp"

namespace cps {
namespace nipe {
namespace npuv2 {

class ConvCfg2InstData final : public Npuv2InstData {
public:
  static unique_ptr<ConvCfg2InstData> create();
  unique_ptr<ConvCfg2InstData> clone() const;

public:
  ConvCfg2InstData();
  ~ConvCfg2InstData() = default;

public:
  int64_t getOpcode() const;
  int64_t getOptype() const;
  int64_t getCfgType() const;
  int64_t getIc() const;
  pair<int64_t, int64_t> getIcRange() const;
  ConvCfg2InstData *setIc(int64_t val);
  int getIcFieldLen() const;
  int64_t getOc() const;
  pair<int64_t, int64_t> getOcRange() const;
  ConvCfg2InstData *setOc(int64_t val);
  int getOcFieldLen() const;
  int64_t getFmpW() const;
  pair<int64_t, int64_t> getFmpWRange() const;
  ConvCfg2InstData *setFmpW(int64_t val);
  int getFmpWFieldLen() const;
  int64_t getInAddrJump() const;
  pair<int64_t, int64_t> getInAddrJumpRange() const;
  ConvCfg2InstData *setInAddrJump(int64_t val);
  int getInAddrJumpFieldLen() const;
  int64_t getOutAddrJump() const;
  pair<int64_t, int64_t> getOutAddrJumpRange() const;
  ConvCfg2InstData *setOutAddrJump(int64_t val);
  int getOutAddrJumpFieldLen() const;

}; // class ConvCfg2InstData


} // namespace npuv2
} // namespace nipe
} // namespace cps
// clang-format on
