#pragma once

#include "dst/npuv1/npuv1_inst_runner.hpp"

namespace cps {
namespace dst {
namespace npuv1 {

class PoolInitInstRunner final : public Npuv1InstRunner {
 public:
  PoolInitInstRunner(BankManager *bm, const nipe::InstData *inst_data);
  ~PoolInitInstRunner() = default;

  static unique_ptr<PoolInitInstRunner> create(BankManager *bm,
                                               const nipe::InstData *inst_data);
  ProfData profile() const override;

 private:
  void innerRun(const RunParam &run_param) override;
  void updateStaticMembers() const;

 public:
  static int64_t wait_;
  static int64_t release_;
  static int64_t input_channel_;
  static int64_t kernel_w_;
  static int64_t kernel_h_;
  static int64_t stride_w_;
  static int64_t img_width_;

  static int64_t type_;
  static int64_t shift_cut_;
  static int64_t img_addr_jump_;
  static int64_t is_in_uint8_;
  static int64_t is_out_uint8_;

  static const nipe::npuv1::PoolInitInstData *s_inst_data_;
};  // class PoolInitInstRunner

}  // namespace npuv1
}  // namespace dst
}  // namespace cps
