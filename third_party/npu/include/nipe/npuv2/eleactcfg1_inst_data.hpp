#pragma once
// clang-format off
#include "nipe/npuv2/npuv2_inst_data.hpp"

namespace cps {
namespace nipe {
namespace npuv2 {

class EleActCfg1InstData final : public Npuv2InstData {
public:
  static unique_ptr<EleActCfg1InstData> create();
  unique_ptr<EleActCfg1InstData> clone() const;

public:
  EleActCfg1InstData();
  ~EleActCfg1InstData() = default;

public:
  int64_t getOpcode() const;
  int64_t getOptype() const;
  int64_t getCfgType() const;
  int64_t getIcRsh() const;
  pair<int64_t, int64_t> getIcRshRange() const;
  EleActCfg1InstData *setIcRsh(int64_t val);
  int getIcRshFieldLen() const;
  int64_t getActType() const;
  pair<int64_t, int64_t> getActTypeRange() const;
  EleActCfg1InstData *setActType(int64_t val);
  int getActTypeFieldLen() const;
  int64_t getBidIn() const;
  int64_t getTbdDivSh() const;
  int64_t getRowIn() const;
  int64_t getUint8In() const;
  pair<int64_t, int64_t> getUint8InRange() const;
  EleActCfg1InstData *setUint8In(int64_t val);
  int getUint8InFieldLen() const;
  int64_t getEleType() const;
  pair<int64_t, int64_t> getEleTypeRange() const;
  EleActCfg1InstData *setEleType(int64_t val);
  int getEleTypeFieldLen() const;
  int64_t getUint8InB() const;
  pair<int64_t, int64_t> getUint8InBRange() const;
  EleActCfg1InstData *setUint8InB(int64_t val);
  int getUint8InBFieldLen() const;
  int64_t getScaleA() const;
  pair<int64_t, int64_t> getScaleARange() const;
  EleActCfg1InstData *setScaleA(int64_t val);
  int getScaleAFieldLen() const;
  int64_t getScaleB() const;
  pair<int64_t, int64_t> getScaleBRange() const;
  EleActCfg1InstData *setScaleB(int64_t val);
  int getScaleBFieldLen() const;

}; // class EleActCfg1InstData


} // namespace npuv2
} // namespace nipe
} // namespace cps
// clang-format on
