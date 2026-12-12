#pragma once

#include "dst/npuv1/npuv1_inst_runner.hpp"

namespace cps {
namespace dst {
namespace npuv1 {

class DumpBankInstRunner final : public Npuv1InstRunner {
 public:
  DumpBankInstRunner(BankManager *bm, const nipe::InstData *inst_data);
  ~DumpBankInstRunner() = default;

  static unique_ptr<DumpBankInstRunner> create(BankManager *bm,
                                               const nipe::InstData *inst_data);
  ProfData profile() const override;

 protected:
  void innerRun(const RunParam &run_param) override;

 private:
  void dumpBin(const Npuv1BankManager::BankGroup &bank_type_info,
               const std::string &filename, cps::SaveMode save_mode) const;
  void dumpHex(const Npuv1BankManager::BankGroup &bank_type_info,
               const std::string &filename, cps::SaveMode save_mode) const;

 private:
  int64_t opcode_;
  int64_t wait_;
  int64_t release_;
  int64_t file_type_;
  int64_t save_mode_;
  int64_t hex_addr_width_;
  int64_t hex_bank_id_width_;
  int64_t bank_type_;
  int64_t select_bank_;

  int64_t name_size_;
  int64_t name_addr_;

  int64_t bank_id_;
  int64_t bank_num_;
};  // class DumpBankInstRunner

}  // namespace npuv1
}  // namespace dst
}  // namespace cps
