#pragma once
// clang-format off
#include "nipe/npuv2/npuv2_inst_data.hpp"

namespace cps {
namespace nipe {
namespace npuv2 {

class LoadCfg1InstData final : public Npuv2InstData {
public:
  static unique_ptr<LoadCfg1InstData> create();
  unique_ptr<LoadCfg1InstData> clone() const;

public:
  LoadCfg1InstData();
  ~LoadCfg1InstData() = default;

public:
  int64_t getOpcode() const;
  int64_t getOptype() const;
  int64_t getCfgType() const;
  int64_t getScale() const;
  pair<int64_t, int64_t> getScaleRange() const;
  LoadCfg1InstData *setScale(int64_t val);
  int getScaleFieldLen() const;
  int64_t getOffset() const;
  pair<int64_t, int64_t> getOffsetRange() const;
  LoadCfg1InstData *setOffset(int64_t val);
  int getOffsetFieldLen() const;
  int64_t getUint8Glb() const;
  pair<int64_t, int64_t> getUint8GlbRange() const;
  LoadCfg1InstData *setUint8Glb(int64_t val);
  int getUint8GlbFieldLen() const;
  int64_t getUint8Loc() const;
  pair<int64_t, int64_t> getUint8LocRange() const;
  LoadCfg1InstData *setUint8Loc(int64_t val);
  int getUint8LocFieldLen() const;
  int64_t getLoadType() const;
  pair<int64_t, int64_t> getLoadTypeRange() const;
  LoadCfg1InstData *setLoadType(int64_t val);
  int getLoadTypeFieldLen() const;
  int64_t getRatioW() const;
  pair<int64_t, int64_t> getRatioWRange() const;
  LoadCfg1InstData *setRatioW(int64_t val);
  int getRatioWFieldLen() const;
  int64_t getRatioH() const;
  pair<int64_t, int64_t> getRatioHRange() const;
  LoadCfg1InstData *setRatioH(int64_t val);
  int getRatioHFieldLen() const;
  int64_t getKernelW() const;
  pair<int64_t, int64_t> getKernelWRange() const;
  LoadCfg1InstData *setKernelW(int64_t val);
  int getKernelWFieldLen() const;
  int64_t getStrideW() const;
  pair<int64_t, int64_t> getStrideWRange() const;
  LoadCfg1InstData *setStrideW(int64_t val);
  int getStrideWFieldLen() const;
  int64_t getPadLeft() const;
  pair<int64_t, int64_t> getPadLeftRange() const;
  LoadCfg1InstData *setPadLeft(int64_t val);
  int getPadLeftFieldLen() const;
  int64_t getPadRight() const;
  pair<int64_t, int64_t> getPadRightRange() const;
  LoadCfg1InstData *setPadRight(int64_t val);
  int getPadRightFieldLen() const;

}; // class LoadCfg1InstData


} // namespace npuv2
} // namespace nipe
} // namespace cps
// clang-format on
