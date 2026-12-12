#pragma once
// clang-format off
#include "nipe/npuv2/npuv2_inst_data.hpp"

namespace cps {
namespace nipe {
namespace npuv2 {

class DwPoolCfg0InstData final : public Npuv2InstData {
public:
  static unique_ptr<DwPoolCfg0InstData> create();
  unique_ptr<DwPoolCfg0InstData> clone() const;

public:
  DwPoolCfg0InstData();
  ~DwPoolCfg0InstData() = default;

public:
  int64_t getOpcode() const;
  int64_t getOptype() const;
  int64_t getCfgType() const;
  int64_t getGidOut() const;
  pair<int64_t, int64_t> getGidOutRange() const;
  DwPoolCfg0InstData *setGidOut(int64_t val);
  int getGidOutFieldLen() const;
  int64_t getGidIn() const;
  pair<int64_t, int64_t> getGidInRange() const;
  DwPoolCfg0InstData *setGidIn(int64_t val);
  int getGidInFieldLen() const;
  int64_t getIc() const;
  pair<int64_t, int64_t> getIcRange() const;
  DwPoolCfg0InstData *setIc(int64_t val);
  int getIcFieldLen() const;
  int64_t getFmpW() const;
  pair<int64_t, int64_t> getFmpWRange() const;
  DwPoolCfg0InstData *setFmpW(int64_t val);
  int getFmpWFieldLen() const;
  int64_t getInAddrJump() const;
  pair<int64_t, int64_t> getInAddrJumpRange() const;
  DwPoolCfg0InstData *setInAddrJump(int64_t val);
  int getInAddrJumpFieldLen() const;
  int64_t getFusion() const;
  pair<int64_t, int64_t> getFusionRange() const;
  DwPoolCfg0InstData *setFusion(int64_t val);
  int getFusionFieldLen() const;
  int64_t getKernelW() const;
  pair<int64_t, int64_t> getKernelWRange() const;
  DwPoolCfg0InstData *setKernelW(int64_t val);
  int getKernelWFieldLen() const;
  int64_t getKernelH() const;
  pair<int64_t, int64_t> getKernelHRange() const;
  DwPoolCfg0InstData *setKernelH(int64_t val);
  int getKernelHFieldLen() const;
  int64_t getStrideW() const;
  pair<int64_t, int64_t> getStrideWRange() const;
  DwPoolCfg0InstData *setStrideW(int64_t val);
  int getStrideWFieldLen() const;
  int64_t getStrideH() const;
  pair<int64_t, int64_t> getStrideHRange() const;
  DwPoolCfg0InstData *setStrideH(int64_t val);
  int getStrideHFieldLen() const;
  int64_t getUint8Out() const;
  pair<int64_t, int64_t> getUint8OutRange() const;
  DwPoolCfg0InstData *setUint8Out(int64_t val);
  int getUint8OutFieldLen() const;

}; // class DwPoolCfg0InstData


} // namespace npuv2
} // namespace nipe
} // namespace cps
// clang-format on
