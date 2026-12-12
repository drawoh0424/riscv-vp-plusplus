#pragma once

#include "dst/npuv1/npuv1_inst_runner.hpp"

namespace cps {
namespace dst {
namespace npuv1 {

class DwInitInstRunner final : public Npuv1InstRunner {
 public:
  DwInitInstRunner(BankManager *bm, const nipe::InstData *inst_data);
  ~DwInitInstRunner() = default;

  static unique_ptr<DwInitInstRunner> create(BankManager *bm,
                                             const nipe::InstData *inst_data);
  ProfData profile() const override;

 private:
  void innerRun(const RunParam &run_param) override;
  void updateStaticMembers() const;

 public:
  static int64_t kernel_w_;
  static int64_t kernel_h_;
  static int64_t stride_w_;
  static int64_t stride_h_;
  static int64_t add_bias_;
  static int64_t bias_right_shift_;
  static int64_t shift_bias_;
  static int64_t shift_cut_;

  static int64_t input_channel_;
  static int64_t img_addr_jump_;
  static int64_t img_width_;
  static int64_t is_in_uint8_;
  static int64_t is_out_uint8_;

  static int64_t nonlinear_;
  static int64_t out_offset_diff_;
  static int64_t bias_offset_diff_;

  static const nipe::npuv1::DwInitInstData *s_inst_data_;
};  // class DwInitInstRunner

}  // namespace npuv1
}  // namespace dst
}  // namespace cps
