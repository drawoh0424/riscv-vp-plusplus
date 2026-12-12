#pragma once
// clang-format off
#include "nipe/npuv2/npuv2_inst_data.hpp"

namespace cps {
namespace nipe {
namespace npuv2 {

class DwPoolCfg1InstData final : public Npuv2InstData {
public:
  static unique_ptr<DwPoolCfg1InstData> create();
  unique_ptr<DwPoolCfg1InstData> clone() const;

public:
  DwPoolCfg1InstData();
  ~DwPoolCfg1InstData() = default;

public:
  int64_t getOpcode() const;
  int64_t getOptype() const;
  int64_t getCfgType() const;
  int64_t getIcRsh() const;
  pair<int64_t, int64_t> getIcRshRange() const;
  DwPoolCfg1InstData *setIcRsh(int64_t val);
  int getIcRshFieldLen() const;
  int64_t getActType() const;
  pair<int64_t, int64_t> getActTypeRange() const;
  DwPoolCfg1InstData *setActType(int64_t val);
  int getActTypeFieldLen() const;
  int64_t getBidIn() const;
  pair<int64_t, int64_t> getBidInRange() const;
  DwPoolCfg1InstData *setBidIn(int64_t val);
  int getBidInFieldLen() const;
  int64_t getTbdDivSh() const;
  pair<int64_t, int64_t> getTbdDivShRange() const;
  DwPoolCfg1InstData *setTbdDivSh(int64_t val);
  int getTbdDivShFieldLen() const;
  int64_t getRowIn() const;
  pair<int64_t, int64_t> getRowInRange() const;
  DwPoolCfg1InstData *setRowIn(int64_t val);
  int getRowInFieldLen() const;
  int64_t getUint8In() const;
  pair<int64_t, int64_t> getUint8InRange() const;
  DwPoolCfg1InstData *setUint8In(int64_t val);
  int getUint8InFieldLen() const;
  int64_t getMacType() const;
  pair<int64_t, int64_t> getMacTypeRange() const;
  DwPoolCfg1InstData *setMacType(int64_t val);
  int getMacTypeFieldLen() const;
  int64_t getPadValue() const;
  pair<int64_t, int64_t> getPadValueRange() const;
  DwPoolCfg1InstData *setPadValue(int64_t val);
  int getPadValueFieldLen() const;
  int64_t getAddBias() const;
  pair<int64_t, int64_t> getAddBiasRange() const;
  DwPoolCfg1InstData *setAddBias(int64_t val);
  int getAddBiasFieldLen() const;
  int64_t getBiasOffset() const;
  pair<int64_t, int64_t> getBiasOffsetRange() const;
  DwPoolCfg1InstData *setBiasOffset(int64_t val);
  int getBiasOffsetFieldLen() const;
  int64_t getOffsetPerChannel() const;
  pair<int64_t, int64_t> getOffsetPerChannelRange() const;
  DwPoolCfg1InstData *setOffsetPerChannel(int64_t val);
  int getOffsetPerChannelFieldLen() const;
  int64_t getWgtAddr() const;
  pair<int64_t, int64_t> getWgtAddrRange() const;
  DwPoolCfg1InstData *setWgtAddr(int64_t val);
  int getWgtAddrFieldLen() const;
  int64_t getBiasAddr() const;
  pair<int64_t, int64_t> getBiasAddrRange() const;
  DwPoolCfg1InstData *setBiasAddr(int64_t val);
  int getBiasAddrFieldLen() const;

}; // class DwPoolCfg1InstData


} // namespace npuv2
} // namespace nipe
} // namespace cps
// clang-format on
