#pragma once

#include "inst_holder.hpp"
#include "inst_package.hpp"

namespace cps {
namespace nipe {

struct EstimateExecInstAttr {
  int inst_index = 0;
  const InstHolder *inst_holder = nullptr;
  int inst_holder_index = 0;
};

struct EstimateExecInstProfile {
  const InstData *inst_data = nullptr;
  const InstHolder *inst_holder = nullptr;
  uint64_t start_time = 0;
  uint64_t finish_time = 0;
  int index_in_global = 0;
  int index_in_category = 0;
  int index_in_inst_type = 0;
  int index_in_inst_holder = 0;
  int inst_holder_index = 0;
  list<string> configs = list<string>();
};

class InstPerformance;
class NpuOpEngine {
 public:
  NpuOpEngine(int engine_index, InstPerformance *context);
  virtual ~NpuOpEngine() = default;

 public:
  virtual void addInst(const InstData *inst_data,
                       const EstimateExecInstAttr &inst_attr);
  int getInstNum() const;
  virtual void onCycle(uint64_t cycle);
  virtual void tryRelease(uint64_t cycle);
  virtual bool isInstFifoEmpty() const;
  virtual void reset();
  virtual const list<EstimateExecInstProfile> &getProfile() const;

 protected:
  struct estimate_execution_result_t {
    uint64_t duration = 0;
    list<string> configs = list<string>();
  };
  virtual estimate_execution_result_t exec(const InstData *inst_data) = 0;

 private:
  NpuOpEngine(const NpuOpEngine &) = delete;
  NpuOpEngine &operator=(const NpuOpEngine &) = delete;

 private:
  list<pair<const InstData *, EstimateExecInstAttr>> inst_list_;
  list<EstimateExecInstProfile> inst_profile_list_;
  int category_counter_;
  unordered_map<int, int> inst_type_counter_;

  int engine_index_;
  InstPerformance *context_;

  EstimateExecInstProfile current_profile_;
};  // class NpuOpEngine

class InstPerformance {
 public:
  virtual list<EstimateExecInstProfile> EstimateExec(
      const InstHolder *inst_holder);
  virtual list<list<EstimateExecInstProfile>> EstimateExec(
      const InstPackage *inst_package);
  virtual void reset();

 public:
  virtual bool wait(int engine_index, uint64_t wait_val);
  virtual void release(int engine_index, uint64_t release_val);

 public:
  InstPerformance(uint64_t engine_num);
  virtual ~InstPerformance() = default;

 protected:
  virtual void registerNpuEngine(int engine_index,
                                 unique_ptr<NpuOpEngine> engine);

  virtual void addInst(const InstData *inst_data,
                       const EstimateExecInstAttr &inst_attr);
  virtual list<list<EstimateExecInstProfile>> estimateExec();

 private:
  InstPerformance(const InstPerformance &) = delete;
  InstPerformance &operator=(const InstPerformance &) = delete;

 protected:
  map<int, unique_ptr<NpuOpEngine>> engine_map_;

 private:
  vector<vector<int>> wait_release_matrix_;
};  // class InstPerformance

}  // namespace nipe
}  // namespace cps
