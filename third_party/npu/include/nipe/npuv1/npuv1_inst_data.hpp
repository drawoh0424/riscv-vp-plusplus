#pragma once
// clang-format off

#include "nipe/inst_data.hpp"

namespace cps {
namespace nipe {
namespace npuv1 {

class Npuv1InstData : public InstData {
public:
  virtual ~Npuv1InstData() = default;
public:
  using InstData::getWait;
  using InstData::setWait;
  using InstData::setWaitCategory;
  using InstData::getRelease;
  using InstData::setRelease;
  using InstData::setReleaseCategory;
protected:
  Npuv1InstData(int inst_type);

protected:
  bool isFieldDataTypeString(int field_id) const override;
  bool isFieldDataTypeInt(int field_id) const override;

}; // class Npuv1InstData


} // namespace npuv1
} // namespace nipe
} // namespace cps
// clang-format on
