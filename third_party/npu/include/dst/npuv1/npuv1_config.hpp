#pragma once

#include "dst/npu_config.hpp"

namespace cps {
namespace dst {
namespace npuv1 {

class Npuv1Config final : public NpuConfig {
 public:
  enum CONFIG_ID {
    ARCH = 0,
    ARCH_FULL,
    INPUT_CHANNEL_PARALLEL,
    PIXEL_PARALLEL,
    OUTPUT_CHANNEL_PARALLEL,
    IO_BANK_DEPTH,
    WEIGHT_BANK_DEPTH,
    BIAS_BANK_DEPTH,
    OFFSET_BANK_DEPTH,
    IO_BANK_GROUP_COUNT,
    BIAS_BANK_COUNT,
    OFFSET_BANK_COUNT,
    EXT_SRAM_SIZE,
    NPUV1_CONFIG_COUNT,
  };  // enum CONFIG_ID

  Npuv1Config();

  static Npuv1Config *getInstance();
};  // class Npuv1Config

}  // namespace npuv1
}  // namespace dst
}  // namespace cps
