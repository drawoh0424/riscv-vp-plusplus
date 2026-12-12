#pragma once

#include "dst/bank_manager.hpp"
#include "dst/ddr.hpp"

namespace cps {
namespace dst {

class InstRunner {
 public:
  InstRunner(BankManager *bm, const nipe::InstData *inst_data);
  virtual ~InstRunner() = default;

  struct RunParam {
    int64_t io_ddr_base_addr;
    int64_t wgt_ddr_base_addr;
    int64_t dbg_ddr_base_addr;
    std::string debug_dir;
  };
  virtual void run(const RunParam &run_param);

  double runTime() const { return run_time_; }
  void printInst() const;

  const nipe::InstData *instData() const { return inst_data_; }

  struct ProfData {
    int64_t duration;
    vector<string> configs;
  };
  virtual ProfData profile() const = 0;

  virtual uint32_t getLatencyCycles() { return 0; };

 protected:
  int64_t roundShiftCut(int64_t value, int64_t shift_cut) const;

  virtual void innerRun(const RunParam &run_param) = 0;

 protected:
  BankManager *bank_manager_;
  Ddr *ddr_;
  const nipe::InstData *inst_data_;
  double run_time_;
};  // class InstRunner

}  // namespace dst
}  // namespace cps
