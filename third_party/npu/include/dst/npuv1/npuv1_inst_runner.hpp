#pragma once

#include "dst/inst_runner.hpp"
#include "dst/npuv1/npuv1_bank_manager.hpp"

namespace cps {
namespace dst {
namespace npuv1 {

class Npuv1InstRunner : public InstRunner {
 public:
  Npuv1InstRunner(BankManager *bm, const nipe::InstData *inst_data);
  virtual ~Npuv1InstRunner() = default;

 protected:
  using Npuv1BankLogicGroupEnum = Npuv1BankManager::BankLogicGroupEnum;
};  // class Npuv1InstRunner

}  // namespace npuv1
}  // namespace dst
}  // namespace cps
