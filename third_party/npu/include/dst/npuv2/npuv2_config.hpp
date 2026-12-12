#pragma once

#include "dst/npu_config.hpp"

namespace cps {
namespace dst {
namespace npuv2 {

class Npuv2Config final : public NpuConfig {
 public:
  // clang-format off
  enum CONFIG_ID {
    // basic info
    ARCH = 0,
    ARCH_FULL,
    EXT_SRAM_SIZE,
    ALL_PHYSICAL_GROUP_COUNT,

    // io_wgt cluster 
    INPUT_CHANNEL_PARALLEL,    // 16
    PIXEL_PARALLEL,            // 8
    OUTPUT_CHANNEL_PARALLEL,   // 16
    IO_WGT_BANK_DEPTH,         // 1024
    IO_WGT_GROUP_COUNT,        // 5

    // dw_conv cluster
    DWCONV_KERNEL_BANK_DEPTH,  // 1024
    DWCONV_KERNEL_BANK_COUNT,  // 1
    DWCONV_KERNEL_GROUP_ID,    // 5

    // bias_offset cluster
    BIAS_OFFSET_BANK_DEPTH,    // 768
    BIAS_OFFSET_BANK_COUNT,    // 2
    BIAS_OFFSET_GROUP_ID,      // 5
    MISC_BIAS_OFFSET_BANK_ID,  // 1
    CONV_BIAS_OFFSET_BANK_ID,  // 2
    OFFSET_BANK_ADDR,          // 512 

    // conv_misc_lut cluster
    CONV_MISC_LUT_BANK_DEPTH,   // 256
    CONV_MISC_LUT_BANK_COUNT,   // 2
    CONV_MISC_LUT_GROUP_ID,     // 5
    MISC_LUT_BANK_ID,           // 3
    CONV_LUT_BANK_ID,           // 4
    
    NPUV2_CONFIG_COUNT,
  };  // enum CONFIG_ID
  // clang-format on

  static Npuv2Config *getInstance();

 private:
  Npuv2Config();
};  // class Npuv2Config

}  // namespace npuv2
}  // namespace dst
}  // namespace cps
