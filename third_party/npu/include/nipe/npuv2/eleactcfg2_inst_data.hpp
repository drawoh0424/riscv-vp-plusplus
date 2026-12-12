#pragma once
// clang-format off
#include "nipe/npuv2/npuv2_inst_data.hpp"

namespace cps {
namespace nipe {
namespace npuv2 {

class EleActCfg2InstData final : public Npuv2InstData {
public:
  static unique_ptr<EleActCfg2InstData> create();
  unique_ptr<EleActCfg2InstData> clone() const;

public:
  EleActCfg2InstData();
  ~EleActCfg2InstData() = default;

public:
  int64_t getOpcode() const;
  int64_t getOptype() const;
  int64_t getCfgType() const;
  int64_t getOutAddrJump() const;
  pair<int64_t, int64_t> getOutAddrJumpRange() const;
  EleActCfg2InstData *setOutAddrJump(int64_t val);
  int getOutAddrJumpFieldLen() const;
  int64_t getBidOut() const;
  pair<int64_t, int64_t> getBidOutRange() const;
  EleActCfg2InstData *setBidOut(int64_t val);
  int getBidOutFieldLen() const;
  int64_t getRowOut() const;
  pair<int64_t, int64_t> getRowOutRange() const;
  EleActCfg2InstData *setRowOut(int64_t val);
  int getRowOutFieldLen() const;
  int64_t getStrideHNext() const;
  pair<int64_t, int64_t> getStrideHNextRange() const;
  EleActCfg2InstData *setStrideHNext(int64_t val);
  int getStrideHNextFieldLen() const;

}; // class EleActCfg2InstData


} // namespace npuv2
} // namespace nipe
} // namespace cps
// clang-format on
