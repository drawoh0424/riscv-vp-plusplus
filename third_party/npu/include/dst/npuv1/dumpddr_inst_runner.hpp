#pragma once

#include "dst/npuv1/npuv1_inst_runner.hpp"

namespace cps {
namespace dst {
namespace npuv1 {

class DumpDdrInstRunner final : public Npuv1InstRunner {
 public:
  DumpDdrInstRunner(BankManager *bm, const nipe::InstData *inst_data);
  ~DumpDdrInstRunner() = default;

  static unique_ptr<DumpDdrInstRunner> create(BankManager *bm,
                                              const nipe::InstData *inst_data);
  ProfData profile() const override;

 protected:
  void innerRun(const RunParam &run_param) override;

 private:
  void dumpBin(const std::string &filename, cps::SaveMode save_mode,
               const RunParam &run_param) const;
  void dumpHex(const std::string &filename, cps::SaveMode save_mode,
               const RunParam &run_param) const;

 private:
  int64_t opcode_;
  int64_t wait_;
  int64_t release_;
  int64_t file_type_;
  int64_t save_mode_;
  int64_t hex_addr_width_;
  int64_t hex_line_size_;

  int64_t name_size_;
  int64_t name_addr_;

  int64_t glb_addr_;

  int64_t total_size_;

  int64_t line_size_;

  int64_t glb_addr_base_;
  int64_t glb_step_;
};  // class DumpDdrInstRunner

}  // namespace npuv1
}  // namespace dst
}  // namespace cps
