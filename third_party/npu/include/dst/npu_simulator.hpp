#pragma once

#include "dst/bank_manager.hpp"
#include "dst/inst_runner.hpp"
#include "dst/inst_runner_registry.hpp"
#include "dst/program_manager.hpp"
#include "dst/register_manager.hpp"
#include "dst/sim_space.hpp"

namespace cps {
namespace dst {

class NpuSimulator {
 public:
  enum class TargetType { npuv1, npuv2, num };
  static TargetType getTargetType(const string &type_name);
  static string getTargetStr(TargetType type);
  static string getTargetList();

  enum class RunMode {
    sequential = 0,
    parallel = 1,
    dependence = 2,
    num,
  };  // enum class RunMode
  static const string &runModeEnum2Name(RunMode run_mode);
  static RunMode runModeName2Enum(const string &mode_name);
  static const string &getRunModeNameList();

  struct RunOption {
    RunMode run_mode;
    bool print_inst = false;
    std::string debug_dir;

    RunOption()
        : run_mode(RunMode::dependence), print_inst(false), debug_dir(".") {}
  };  // struct RunOption

 public:
  NpuSimulator(unique_ptr<BankManager> bm, unique_ptr<nipe::InstHolder> ih,
               const SimSpace &ss = SimSpace());
  virtual ~NpuSimulator() = default;

  vector<string> checkInst() const;
  void run(const RunOption &opt = RunOption());

  void setInput(const void *data, int64_t data_size, int64_t ddr_addr);
  virtual void setWeight(const void *data, int64_t data_size, int64_t ddr_addr);
  void setDebugSymbol(const void *data, int64_t data_size, int64_t ddr_addr);
  void getOutput(void *buff, int64_t size, int64_t ddr_addr) const;
  void saveDdrHex(const string &filename) const;
  void loadDdrHex(const string &filename);

  struct InstProf {
    const nipe::InstData *inst_data = nullptr;
    const nipe::InstHolder *inst_holder = nullptr;
    int64_t start_time = 0;
    int64_t finish_time = 0;
    int global_index = 0;
    vector<string> configs = vector<string>();
  };
  vector<InstProf> profile();

  const nipe::InstHolder *instHolder() const { return inst_holder_.get(); }

 protected:
  virtual void runSequential(const RunOption &opt);
  virtual void runParallel(const RunOption &opt);
  virtual void runDependence(const RunOption &opt);

  void loadInst(const void *inst_bin, int inst_bin_size);
  void loadInst(const char *inst_asm, int inst_asm_size = 0);
  virtual void createInstRunnerWithInstData() = 0;

 protected:
  unique_ptr<BankManager> bank_manager_;
  unique_ptr<nipe::InstHolder> inst_holder_;

  SimSpace sim_space_;

  vector<unique_ptr<InstRunner>> inst_runners_;
};  // class NpuSimulator

}  // namespace dst
}  // namespace cps
