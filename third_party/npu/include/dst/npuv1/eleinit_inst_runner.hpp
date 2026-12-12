#pragma once

#include "dst/npuv1/npuv1_inst_runner.hpp"

namespace cps {
namespace dst {
namespace npuv1 {

class EleInitInstRunner final : public Npuv1InstRunner {
 public:
  EleInitInstRunner(BankManager *bm, const nipe::InstData *inst_data);
  ~EleInitInstRunner() = default;

  static unique_ptr<EleInitInstRunner> create(BankManager *bm,
                                              const nipe::InstData *inst_data);
  ProfData profile() const override;

 private:
  void innerRun(const RunParam &run_param) override;
  void updateStaticMembers() const;

 public:
  static int64_t input_channel_;
  static int64_t scale_a_;
  static int64_t scale_b_;
  static int64_t shift_cut_;

  static int64_t img_width_;
  static int64_t is_in_uint8_a_;
  static int64_t is_in_uint8_b_;
  static int64_t is_out_uint8_;
  static int64_t type_;

  static const nipe::npuv1::EleInitInstData *s_inst_data_;
};  // class EleInitInstRunner

}  // namespace npuv1
}  // namespace dst
}  // namespace cps
