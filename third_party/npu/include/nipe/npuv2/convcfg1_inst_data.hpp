#pragma once
// clang-format off
#include "nipe/npuv2/npuv2_inst_data.hpp"

namespace cps {
namespace nipe {
namespace npuv2 {

class ConvCfg1InstData final : public Npuv2InstData {
public:
  static unique_ptr<ConvCfg1InstData> create();
  unique_ptr<ConvCfg1InstData> clone() const;

public:
  ConvCfg1InstData();
  ~ConvCfg1InstData() = default;

public:
  int64_t getOpcode() const;
  int64_t getOptype() const;
  int64_t getCfgType() const;
  int64_t getWinCubLen() const;
  pair<int64_t, int64_t> getWinCubLenRange() const;
  ConvCfg1InstData *setWinCubLen(int64_t val);
  int getWinCubLenFieldLen() const;
  int64_t getGidWgt1() const;
  pair<int64_t, int64_t> getGidWgt1Range() const;
  ConvCfg1InstData *setGidWgt1(int64_t val);
  int getGidWgt1FieldLen() const;
  int64_t getGidWgt0() const;
  pair<int64_t, int64_t> getGidWgt0Range() const;
  ConvCfg1InstData *setGidWgt0(int64_t val);
  int getGidWgt0FieldLen() const;
  int64_t getGidOut() const;
  pair<int64_t, int64_t> getGidOutRange() const;
  ConvCfg1InstData *setGidOut(int64_t val);
  int getGidOutFieldLen() const;
  int64_t getGidIn() const;
  pair<int64_t, int64_t> getGidInRange() const;
  ConvCfg1InstData *setGidIn(int64_t val);
  int getGidInFieldLen() const;
  int64_t getDilationW() const;
  pair<int64_t, int64_t> getDilationWRange() const;
  ConvCfg1InstData *setDilationW(int64_t val);
  int getDilationWFieldLen() const;
  int64_t getDilationH() const;
  pair<int64_t, int64_t> getDilationHRange() const;
  ConvCfg1InstData *setDilationH(int64_t val);
  int getDilationHFieldLen() const;
  int64_t getStrideW() const;
  pair<int64_t, int64_t> getStrideWRange() const;
  ConvCfg1InstData *setStrideW(int64_t val);
  int getStrideWFieldLen() const;
  int64_t getStrideH() const;
  pair<int64_t, int64_t> getStrideHRange() const;
  ConvCfg1InstData *setStrideH(int64_t val);
  int getStrideHFieldLen() const;
  int64_t getKernelW() const;
  pair<int64_t, int64_t> getKernelWRange() const;
  ConvCfg1InstData *setKernelW(int64_t val);
  int getKernelWFieldLen() const;
  int64_t getKernelH() const;
  pair<int64_t, int64_t> getKernelHRange() const;
  ConvCfg1InstData *setKernelH(int64_t val);
  int getKernelHFieldLen() const;
  int64_t getUint8In() const;
  pair<int64_t, int64_t> getUint8InRange() const;
  ConvCfg1InstData *setUint8In(int64_t val);
  int getUint8InFieldLen() const;
  int64_t getUint8Out() const;
  pair<int64_t, int64_t> getUint8OutRange() const;
  ConvCfg1InstData *setUint8Out(int64_t val);
  int getUint8OutFieldLen() const;
  int64_t getGroupConvType() const;
  pair<int64_t, int64_t> getGroupConvTypeRange() const;
  ConvCfg1InstData *setGroupConvType(int64_t val);
  int getGroupConvTypeFieldLen() const;

}; // class ConvCfg1InstData


} // namespace npuv2
} // namespace nipe
} // namespace cps
// clang-format on
