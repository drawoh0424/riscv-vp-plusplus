#pragma once
// clang-format off
#include "nipe/npuv1/npuv1_inst_data.hpp"

namespace cps {
namespace nipe {
namespace npuv1 {

class DwInitInstData final : public Npuv1InstData {
public:
  static unique_ptr<DwInitInstData> create();
  unique_ptr<DwInitInstData> clone() const;

public:
  DwInitInstData();
  ~DwInitInstData() = default;

public:
  int64_t getOpcode() const;
  int64_t getKernelW() const;
  pair<int64_t, int64_t> getKernelWRange() const;
  DwInitInstData *setKernelW(int64_t val);
  int getKernelWFieldLen() const;
  int64_t getKernelH() const;
  pair<int64_t, int64_t> getKernelHRange() const;
  DwInitInstData *setKernelH(int64_t val);
  int getKernelHFieldLen() const;
  int64_t getStrideW() const;
  pair<int64_t, int64_t> getStrideWRange() const;
  DwInitInstData *setStrideW(int64_t val);
  int getStrideWFieldLen() const;
  int64_t getStrideH() const;
  pair<int64_t, int64_t> getStrideHRange() const;
  DwInitInstData *setStrideH(int64_t val);
  int getStrideHFieldLen() const;
  int64_t getAddBias() const;
  pair<int64_t, int64_t> getAddBiasRange() const;
  DwInitInstData *setAddBias(int64_t val);
  int getAddBiasFieldLen() const;
  int64_t getBiasRightShift() const;
  pair<int64_t, int64_t> getBiasRightShiftRange() const;
  DwInitInstData *setBiasRightShift(int64_t val);
  int getBiasRightShiftFieldLen() const;
  int64_t getShiftBias() const;
  pair<int64_t, int64_t> getShiftBiasRange() const;
  DwInitInstData *setShiftBias(int64_t val);
  int getShiftBiasFieldLen() const;
  int64_t getShiftCut() const;
  pair<int64_t, int64_t> getShiftCutRange() const;
  DwInitInstData *setShiftCut(int64_t val);
  int getShiftCutFieldLen() const;
  int64_t getInputChannel() const;
  pair<int64_t, int64_t> getInputChannelRange() const;
  DwInitInstData *setInputChannel(int64_t val);
  int getInputChannelFieldLen() const;
  int64_t getImgAddrJump() const;
  pair<int64_t, int64_t> getImgAddrJumpRange() const;
  DwInitInstData *setImgAddrJump(int64_t val);
  int getImgAddrJumpFieldLen() const;
  int64_t getImgWidth() const;
  pair<int64_t, int64_t> getImgWidthRange() const;
  DwInitInstData *setImgWidth(int64_t val);
  int getImgWidthFieldLen() const;
  int64_t getIsInUint8() const;
  pair<int64_t, int64_t> getIsInUint8Range() const;
  DwInitInstData *setIsInUint8(int64_t val);
  int getIsInUint8FieldLen() const;
  int64_t getIsOutUint8() const;
  pair<int64_t, int64_t> getIsOutUint8Range() const;
  DwInitInstData *setIsOutUint8(int64_t val);
  int getIsOutUint8FieldLen() const;
  int64_t getNonlinear() const;
  pair<int64_t, int64_t> getNonlinearRange() const;
  DwInitInstData *setNonlinear(int64_t val);
  int getNonlinearFieldLen() const;
  int64_t getOutOffsetDiff() const;
  pair<int64_t, int64_t> getOutOffsetDiffRange() const;
  DwInitInstData *setOutOffsetDiff(int64_t val);
  int getOutOffsetDiffFieldLen() const;
  int64_t getBiasOffsetDiff() const;
  pair<int64_t, int64_t> getBiasOffsetDiffRange() const;
  DwInitInstData *setBiasOffsetDiff(int64_t val);
  int getBiasOffsetDiffFieldLen() const;

}; // class DwInitInstData


} // namespace npuv1
} // namespace nipe
} // namespace cps
// clang-format on
