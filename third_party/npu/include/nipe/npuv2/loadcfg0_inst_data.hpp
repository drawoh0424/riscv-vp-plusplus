#pragma once
// clang-format off
#include "nipe/npuv2/npuv2_inst_data.hpp"

namespace cps {
namespace nipe {
namespace npuv2 {

class LoadCfg0InstData final : public Npuv2InstData {
public:
  static unique_ptr<LoadCfg0InstData> create();
  unique_ptr<LoadCfg0InstData> clone() const;

public:
  LoadCfg0InstData();
  ~LoadCfg0InstData() = default;

public:
  int64_t getOpcode() const;
  int64_t getOptype() const;
  int64_t getCfgType() const;
  int64_t getLineNum() const;
  pair<int64_t, int64_t> getLineNumRange() const;
  LoadCfg0InstData *setLineNum(int64_t val);
  int getLineNumFieldLen() const;
  int64_t getLineSize() const;
  pair<int64_t, int64_t> getLineSizeRange() const;
  LoadCfg0InstData *setLineSize(int64_t val);
  int getLineSizeFieldLen() const;
  int64_t getLocStep() const;
  pair<int64_t, int64_t> getLocStepRange() const;
  LoadCfg0InstData *setLocStep(int64_t val);
  int getLocStepFieldLen() const;
  int64_t getGlbStep() const;
  pair<int64_t, int64_t> getGlbStepRange() const;
  LoadCfg0InstData *setGlbStep(int64_t val);
  int getGlbStepFieldLen() const;

}; // class LoadCfg0InstData


} // namespace npuv2
} // namespace nipe
} // namespace cps
// clang-format on
