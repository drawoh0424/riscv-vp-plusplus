#pragma once
// clang-format off
#include "nipe/npuv1/npuv1_inst_data.hpp"

namespace cps {
namespace nipe {
namespace npuv1 {

class PoolInitInstData final : public Npuv1InstData {
public:
  static unique_ptr<PoolInitInstData> create();
  unique_ptr<PoolInitInstData> clone() const;

public:
  PoolInitInstData();
  ~PoolInitInstData() = default;

public:
  int64_t getOpcode() const;
  int64_t getInputChannel() const;
  pair<int64_t, int64_t> getInputChannelRange() const;
  PoolInitInstData *setInputChannel(int64_t val);
  int getInputChannelFieldLen() const;
  int64_t getKernelW() const;
  pair<int64_t, int64_t> getKernelWRange() const;
  PoolInitInstData *setKernelW(int64_t val);
  int getKernelWFieldLen() const;
  int64_t getKernelH() const;
  pair<int64_t, int64_t> getKernelHRange() const;
  PoolInitInstData *setKernelH(int64_t val);
  int getKernelHFieldLen() const;
  int64_t getStrideW() const;
  pair<int64_t, int64_t> getStrideWRange() const;
  PoolInitInstData *setStrideW(int64_t val);
  int getStrideWFieldLen() const;
  int64_t getImgWidth() const;
  pair<int64_t, int64_t> getImgWidthRange() const;
  PoolInitInstData *setImgWidth(int64_t val);
  int getImgWidthFieldLen() const;
  int64_t getType() const;
  pair<int64_t, int64_t> getTypeRange() const;
  PoolInitInstData *setType(int64_t val);
  int getTypeFieldLen() const;
  int64_t getShiftCut() const;
  pair<int64_t, int64_t> getShiftCutRange() const;
  PoolInitInstData *setShiftCut(int64_t val);
  int getShiftCutFieldLen() const;
  int64_t getImgAddrJump() const;
  pair<int64_t, int64_t> getImgAddrJumpRange() const;
  PoolInitInstData *setImgAddrJump(int64_t val);
  int getImgAddrJumpFieldLen() const;
  int64_t getIsInUint8() const;
  pair<int64_t, int64_t> getIsInUint8Range() const;
  PoolInitInstData *setIsInUint8(int64_t val);
  int getIsInUint8FieldLen() const;
  int64_t getIsOutUint8() const;
  pair<int64_t, int64_t> getIsOutUint8Range() const;
  PoolInitInstData *setIsOutUint8(int64_t val);
  int getIsOutUint8FieldLen() const;

}; // class PoolInitInstData


} // namespace npuv1
} // namespace nipe
} // namespace cps
// clang-format on
