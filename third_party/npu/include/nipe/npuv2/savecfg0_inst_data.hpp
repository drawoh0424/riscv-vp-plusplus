#pragma once
// clang-format off
#include "nipe/npuv2/npuv2_inst_data.hpp"

namespace cps {
namespace nipe {
namespace npuv2 {

class SaveCfg0InstData final : public Npuv2InstData {
public:
  static unique_ptr<SaveCfg0InstData> create();
  unique_ptr<SaveCfg0InstData> clone() const;

public:
  SaveCfg0InstData();
  ~SaveCfg0InstData() = default;

public:
  int64_t getOpcode() const;
  int64_t getOptype() const;
  int64_t getCfgType() const;
  int64_t getLineNum() const;
  pair<int64_t, int64_t> getLineNumRange() const;
  SaveCfg0InstData *setLineNum(int64_t val);
  int getLineNumFieldLen() const;
  int64_t getLineSize() const;
  pair<int64_t, int64_t> getLineSizeRange() const;
  SaveCfg0InstData *setLineSize(int64_t val);
  int getLineSizeFieldLen() const;
  int64_t getLocStep() const;
  pair<int64_t, int64_t> getLocStepRange() const;
  SaveCfg0InstData *setLocStep(int64_t val);
  int getLocStepFieldLen() const;
  int64_t getGlbStep() const;
  pair<int64_t, int64_t> getGlbStepRange() const;
  SaveCfg0InstData *setGlbStep(int64_t val);
  int getGlbStepFieldLen() const;

}; // class SaveCfg0InstData


} // namespace npuv2
} // namespace nipe
} // namespace cps
// clang-format on
