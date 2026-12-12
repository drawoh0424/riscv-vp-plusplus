#pragma once

#include "dst/inst_runner_registry.hpp"

namespace cps {
namespace dst {
namespace npuv1 {

using npuv1_inst_runner_creator_t = std::function<unique_ptr<InstRunner>(
    BankManager *, const nipe::InstData *)>;
class Npuv1InstRunnerRegistry final
    : public InstRunnerRegistry<npuv1_inst_runner_creator_t> {
 public:
  Npuv1InstRunnerRegistry();

  static Npuv1InstRunnerRegistry *getInstance();
};  // class Npuv1InstRunnerRegistry

}  // namespace npuv1
}  // namespace dst
}  // namespace cps
