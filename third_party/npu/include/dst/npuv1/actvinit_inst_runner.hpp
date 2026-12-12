#pragma once

#include "dst/npuv1/npuv1_inst_runner.hpp"

namespace cps {
namespace dst {
namespace npuv1 {

class ActvInitInstRunner final : public Npuv1InstRunner {
 public:
  enum NonlinearType {
    None = 0,
    Relu = 1,
    LeakyRelu01 = 2,
    LeakyRelu001 = 4,
  };

 public:
  ActvInitInstRunner(BankManager *bm, const nipe::InstData *inst_data);
  ~ActvInitInstRunner() = default;

  static unique_ptr<ActvInitInstRunner> create(BankManager *bm,
                                               const nipe::InstData *inst_data);
  ProfData profile() const override;

 private:
  void innerRun(const RunParam &run_param) override;
  void updateStaticMembers() const;

 public:
  static int64_t input_channel_;
  static int64_t nonlinear_;
  static int64_t img_width_;

  static const nipe::npuv1::ActvInitInstData *s_inst_data_;
};  // class ActvInitInstRunner

}  // namespace npuv1
}  // namespace dst
}  // namespace cps
