#pragma once
// clang-format off
#include "nipe/npuv1/npuv1_inst_data.hpp"

namespace cps {
namespace nipe {
namespace npuv1 {

class EleInitInstData final : public Npuv1InstData {
public:
  static unique_ptr<EleInitInstData> create();
  unique_ptr<EleInitInstData> clone() const;

public:
  EleInitInstData();
  ~EleInitInstData() = default;

public:
  int64_t getOpcode() const;
  int64_t getInputChannel() const;
  pair<int64_t, int64_t> getInputChannelRange() const;
  EleInitInstData *setInputChannel(int64_t val);
  int getInputChannelFieldLen() const;
  int64_t getScaleA() const;
  pair<int64_t, int64_t> getScaleARange() const;
  EleInitInstData *setScaleA(int64_t val);
  int getScaleAFieldLen() const;
  int64_t getScaleB() const;
  pair<int64_t, int64_t> getScaleBRange() const;
  EleInitInstData *setScaleB(int64_t val);
  int getScaleBFieldLen() const;
  int64_t getShiftCut() const;
  pair<int64_t, int64_t> getShiftCutRange() const;
  EleInitInstData *setShiftCut(int64_t val);
  int getShiftCutFieldLen() const;
  int64_t getImgWidth() const;
  pair<int64_t, int64_t> getImgWidthRange() const;
  EleInitInstData *setImgWidth(int64_t val);
  int getImgWidthFieldLen() const;
  int64_t getIsInUint8A() const;
  pair<int64_t, int64_t> getIsInUint8ARange() const;
  EleInitInstData *setIsInUint8A(int64_t val);
  int getIsInUint8AFieldLen() const;
  int64_t getIsInUint8B() const;
  pair<int64_t, int64_t> getIsInUint8BRange() const;
  EleInitInstData *setIsInUint8B(int64_t val);
  int getIsInUint8BFieldLen() const;
  int64_t getIsOutUint8() const;
  pair<int64_t, int64_t> getIsOutUint8Range() const;
  EleInitInstData *setIsOutUint8(int64_t val);
  int getIsOutUint8FieldLen() const;
  int64_t getType() const;
  pair<int64_t, int64_t> getTypeRange() const;
  EleInitInstData *setType(int64_t val);
  int getTypeFieldLen() const;

}; // class EleInitInstData


} // namespace npuv1
} // namespace nipe
} // namespace cps
// clang-format on
