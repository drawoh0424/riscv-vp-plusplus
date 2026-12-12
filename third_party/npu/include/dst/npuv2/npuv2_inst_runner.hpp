#pragma once

#include "dst/inst_runner.hpp"
#include "dst/npuv2/npuv2_bank_manager.hpp"

namespace cps {
namespace dst {
namespace npuv2 {

class Npuv2InstRunner : public InstRunner {
 public:
  Npuv2InstRunner(BankManager *bm, const nipe::InstData *inst_data);
  virtual ~Npuv2InstRunner() = default;
};  // class Npuv1InstRunner

}  // namespace npuv2
}  // namespace dst
}  // namespace cps
