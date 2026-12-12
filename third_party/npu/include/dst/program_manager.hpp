#pragma once

#include "dst/basis.hpp"

namespace cps {
namespace dst {

class ProgramManager {
 public:
  explicit ProgramManager();
  virtual ~ProgramManager() = default;

  int64_t getProgramCounter();
  void setProgramCounter(int64_t value);
  bool exitFlag();
  void setExitFlag();
  bool getJumpFlag();
  void setJumpFlag(bool flag);

  void pushLoopInfo(std::tuple<int64_t, int64_t, uint32_t> loopinfo);
  std::tuple<int64_t, int64_t, uint32_t> getLoopInfo();
  void cycleMinusOne();
  bool loopStackEmpty();

 protected:
  std::stack<std::tuple<int64_t, int64_t, uint32_t>> loop_info_;
  int64_t program_counter;
  bool exit_flag;
  bool jump_flag;
};  // class ProgramManager

}  // namespace dst
}  // namespace cps
