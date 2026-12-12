#pragma once
// clang-format off

#include "nipe/inst_data.hpp"

namespace cps {
namespace nipe {
namespace npuv2 {

class Npuv2InstData : public InstData {
public:
  virtual ~Npuv2InstData() = default;
public:
  using InstData::getWait;
  using InstData::setWait;
  using InstData::setWaitCategory;
  using InstData::getRelease;
  using InstData::setRelease;
  using InstData::setReleaseCategory;
protected:
  Npuv2InstData(int inst_type);

protected:
  bool isFieldDataTypeString(int field_id) const override;
  bool isFieldDataTypeInt(int field_id) const override;

}; // class Npuv2InstData


} // namespace npuv2
} // namespace nipe
} // namespace cps
// clang-format on
