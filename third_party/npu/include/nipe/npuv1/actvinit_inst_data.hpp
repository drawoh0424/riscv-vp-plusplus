#pragma once
// clang-format off
#include "nipe/npuv1/npuv1_inst_data.hpp"

namespace cps {
namespace nipe {
namespace npuv1 {

class ActvInitInstData final : public Npuv1InstData {
public:
  static unique_ptr<ActvInitInstData> create();
  unique_ptr<ActvInitInstData> clone() const;

public:
  ActvInitInstData();
  ~ActvInitInstData() = default;

public:
  int64_t getOpcode() const;
  int64_t getInputChannel() const;
  pair<int64_t, int64_t> getInputChannelRange() const;
  ActvInitInstData *setInputChannel(int64_t val);
  int getInputChannelFieldLen() const;
  int64_t getNonlinear() const;
  pair<int64_t, int64_t> getNonlinearRange() const;
  ActvInitInstData *setNonlinear(int64_t val);
  int getNonlinearFieldLen() const;
  int64_t getImgWidth() const;
  pair<int64_t, int64_t> getImgWidthRange() const;
  ActvInitInstData *setImgWidth(int64_t val);
  int getImgWidthFieldLen() const;

}; // class ActvInitInstData


} // namespace npuv1
} // namespace nipe
} // namespace cps
// clang-format on
