#pragma once

#include "dst/inst_runner_registry.hpp"

namespace cps {
namespace dst {
namespace npuv2 {

using npuv2_inst_runner_creator_t = std::function<unique_ptr<InstRunner>(
    BankManager *, const nipe::InstData *)>;
class Npuv2InstRunnerRegistry final
    : public InstRunnerRegistry<npuv2_inst_runner_creator_t> {
 public:
  Npuv2InstRunnerRegistry();

  static Npuv2InstRunnerRegistry *getInstance();
};  // class Npuv2InstRunnerRegistry

}  // namespace npuv2
}  // namespace dst
}  // namespace cps
