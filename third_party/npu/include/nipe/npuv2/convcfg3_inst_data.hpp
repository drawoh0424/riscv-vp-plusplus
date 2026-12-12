#pragma once
// clang-format off
#include "nipe/npuv2/npuv2_inst_data.hpp"

namespace cps {
namespace nipe {
namespace npuv2 {

class ConvCfg3InstData final : public Npuv2InstData {
public:
  static unique_ptr<ConvCfg3InstData> create();
  unique_ptr<ConvCfg3InstData> clone() const;

public:
  ConvCfg3InstData();
  ~ConvCfg3InstData() = default;

public:
  int64_t getOpcode() const;
  int64_t getOptype() const;
  int64_t getCfgType() const;
  int64_t getReuseOptEn() const;
  pair<int64_t, int64_t> getReuseOptEnRange() const;
  ConvCfg3InstData *setReuseOptEn(int64_t val);
  int getReuseOptEnFieldLen() const;
  int64_t getDilAddrJump() const;
  pair<int64_t, int64_t> getDilAddrJumpRange() const;
  ConvCfg3InstData *setDilAddrJump(int64_t val);
  int getDilAddrJumpFieldLen() const;
  int64_t getIcRsh() const;
  pair<int64_t, int64_t> getIcRshRange() const;
  ConvCfg3InstData *setIcRsh(int64_t val);
  int getIcRshFieldLen() const;
  int64_t getOcRsh() const;
  pair<int64_t, int64_t> getOcRshRange() const;
  ConvCfg3InstData *setOcRsh(int64_t val);
  int getOcRshFieldLen() const;
  int64_t getBiasOffset() const;
  pair<int64_t, int64_t> getBiasOffsetRange() const;
  ConvCfg3InstData *setBiasOffset(int64_t val);
  int getBiasOffsetFieldLen() const;
  int64_t getAddBias() const;
  pair<int64_t, int64_t> getAddBiasRange() const;
  ConvCfg3InstData *setAddBias(int64_t val);
  int getAddBiasFieldLen() const;
  int64_t getOffset() const;
  pair<int64_t, int64_t> getOffsetRange() const;
  ConvCfg3InstData *setOffset(int64_t val);
  int getOffsetFieldLen() const;
  int64_t getOffsetPerChannel() const;
  pair<int64_t, int64_t> getOffsetPerChannelRange() const;
  ConvCfg3InstData *setOffsetPerChannel(int64_t val);
  int getOffsetPerChannelFieldLen() const;
  int64_t getActType() const;
  pair<int64_t, int64_t> getActTypeRange() const;
  ConvCfg3InstData *setActType(int64_t val);
  int getActTypeFieldLen() const;
  int64_t getPadValue() const;
  pair<int64_t, int64_t> getPadValueRange() const;
  ConvCfg3InstData *setPadValue(int64_t val);
  int getPadValueFieldLen() const;

}; // class ConvCfg3InstData


} // namespace npuv2
} // namespace nipe
} // namespace cps
// clang-format on
