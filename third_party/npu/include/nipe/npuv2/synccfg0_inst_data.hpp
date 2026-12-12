#pragma once
// clang-format off
#include "nipe/npuv2/npuv2_inst_data.hpp"

namespace cps {
namespace nipe {
namespace npuv2 {

class SyncCfg0InstData final : public Npuv2InstData {
public:
  static unique_ptr<SyncCfg0InstData> create();
  unique_ptr<SyncCfg0InstData> clone() const;

public:
  SyncCfg0InstData();
  ~SyncCfg0InstData() = default;

public:
  int64_t getOpcode() const;
  int64_t getOptype() const;
  int64_t getCfgType() const;
  int64_t getInfoId() const;
  pair<int64_t, int64_t> getInfoIdRange() const;
  SyncCfg0InstData *setInfoId(int64_t val);
  int getInfoIdFieldLen() const;
  int64_t getInfo() const;
  pair<int64_t, int64_t> getInfoRange() const;
  SyncCfg0InstData *setInfo(int64_t val);
  int getInfoFieldLen() const;

}; // class SyncCfg0InstData


} // namespace npuv2
} // namespace nipe
} // namespace cps
// clang-format on
