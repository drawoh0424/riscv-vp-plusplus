#pragma once
// clang-format off
#include "nipe/npuv1/npuv1_inst_data.hpp"

namespace cps {
namespace nipe {
namespace npuv1 {

class ConvInitInstData final : public Npuv1InstData {
public:
  static unique_ptr<ConvInitInstData> create();
  unique_ptr<ConvInitInstData> clone() const;

public:
  ConvInitInstData();
  ~ConvInitInstData() = default;

public:
  int64_t getOpcode() const;
  int64_t getKernelW() const;
  pair<int64_t, int64_t> getKernelWRange() const;
  ConvInitInstData *setKernelW(int64_t val);
  int getKernelWFieldLen() const;
  int64_t getKernelH() const;
  pair<int64_t, int64_t> getKernelHRange() const;
  ConvInitInstData *setKernelH(int64_t val);
  int getKernelHFieldLen() const;
  int64_t getStrideW() const;
  pair<int64_t, int64_t> getStrideWRange() const;
  ConvInitInstData *setStrideW(int64_t val);
  int getStrideWFieldLen() const;
  int64_t getStrideH() const;
  pair<int64_t, int64_t> getStrideHRange() const;
  ConvInitInstData *setStrideH(int64_t val);
  int getStrideHFieldLen() const;
  int64_t getAddBias() const;
  pair<int64_t, int64_t> getAddBiasRange() const;
  ConvInitInstData *setAddBias(int64_t val);
  int getAddBiasFieldLen() const;
  int64_t getBiasRightShift() const;
  pair<int64_t, int64_t> getBiasRightShiftRange() const;
  ConvInitInstData *setBiasRightShift(int64_t val);
  int getBiasRightShiftFieldLen() const;
  int64_t getShiftBias() const;
  pair<int64_t, int64_t> getShiftBiasRange() const;
  ConvInitInstData *setShiftBias(int64_t val);
  int getShiftBiasFieldLen() const;
  int64_t getShiftCut() const;
  pair<int64_t, int64_t> getShiftCutRange() const;
  ConvInitInstData *setShiftCut(int64_t val);
  int getShiftCutFieldLen() const;
  int64_t getStrideHNext() const;
  pair<int64_t, int64_t> getStrideHNextRange() const;
  ConvInitInstData *setStrideHNext(int64_t val);
  int getStrideHNextFieldLen() const;
  int64_t getInputChannel() const;
  pair<int64_t, int64_t> getInputChannelRange() const;
  ConvInitInstData *setInputChannel(int64_t val);
  int getInputChannelFieldLen() const;
  int64_t getOutputChannel() const;
  pair<int64_t, int64_t> getOutputChannelRange() const;
  ConvInitInstData *setOutputChannel(int64_t val);
  int getOutputChannelFieldLen() const;
  int64_t getImgAddrJump() const;
  pair<int64_t, int64_t> getImgAddrJumpRange() const;
  ConvInitInstData *setImgAddrJump(int64_t val);
  int getImgAddrJumpFieldLen() const;
  int64_t getOutAddrJump() const;
  pair<int64_t, int64_t> getOutAddrJumpRange() const;
  ConvInitInstData *setOutAddrJump(int64_t val);
  int getOutAddrJumpFieldLen() const;
  int64_t getImgWidth() const;
  pair<int64_t, int64_t> getImgWidthRange() const;
  ConvInitInstData *setImgWidth(int64_t val);
  int getImgWidthFieldLen() const;
  int64_t getRatioW() const;
  pair<int64_t, int64_t> getRatioWRange() const;
  ConvInitInstData *setRatioW(int64_t val);
  int getRatioWFieldLen() const;
  int64_t getOutOffsetDiff() const;
  pair<int64_t, int64_t> getOutOffsetDiffRange() const;
  ConvInitInstData *setOutOffsetDiff(int64_t val);
  int getOutOffsetDiffFieldLen() const;
  int64_t getBiasOffsetDiff() const;
  pair<int64_t, int64_t> getBiasOffsetDiffRange() const;
  ConvInitInstData *setBiasOffsetDiff(int64_t val);
  int getBiasOffsetDiffFieldLen() const;
  int64_t getRatioH() const;
  pair<int64_t, int64_t> getRatioHRange() const;
  ConvInitInstData *setRatioH(int64_t val);
  int getRatioHFieldLen() const;
  int64_t getNonlinear() const;
  pair<int64_t, int64_t> getNonlinearRange() const;
  ConvInitInstData *setNonlinear(int64_t val);
  int getNonlinearFieldLen() const;
  int64_t getDeconvNext() const;
  pair<int64_t, int64_t> getDeconvNextRange() const;
  ConvInitInstData *setDeconvNext(int64_t val);
  int getDeconvNextFieldLen() const;
  int64_t getIsInUint8() const;
  pair<int64_t, int64_t> getIsInUint8Range() const;
  ConvInitInstData *setIsInUint8(int64_t val);
  int getIsInUint8FieldLen() const;
  int64_t getIsOutUint8() const;
  pair<int64_t, int64_t> getIsOutUint8Range() const;
  ConvInitInstData *setIsOutUint8(int64_t val);
  int getIsOutUint8FieldLen() const;

}; // class ConvInitInstData


} // namespace npuv1
} // namespace nipe
} // namespace cps
// clang-format on
