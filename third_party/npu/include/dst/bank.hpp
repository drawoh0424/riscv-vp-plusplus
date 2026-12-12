#pragma once

#include "dst/basis.hpp"

namespace cps {
namespace dst {

class Bank {
 public:
  static constexpr uint32_t HEX_DEFAULT_ADDR_WIDTH = 6;
  static constexpr uint32_t HEX_DEFAULT_ID_WIDTH = 4;

 public:
  Bank(int id, int depth, int width);

  int id() const { return id_; }
  int depth() const { return data_.size() / width_; }
  int width() const { return width_; }

  void read(void *buf, int size, int bank_addr) const;
  void read(void *buf, int size, int bank_addr, int ddr_line_size,
            int bank_stride) const;
  vector<uint8_t> read(int bank_addr, int size) const;

  void write(const void *data, int size, int bank_addr);
  void write(const void *data, int size, int bank_addr, int ddr_line_size,
             int bank_stride);

  void fill(int bank_addr, int size, uint8_t value);
  void fill(int bank_addr, int size, uint8_t value, int ddr_line_size,
            int bank_stride);

  string getHex(int addr_width = HEX_DEFAULT_ADDR_WIDTH,
                int bank_id_width = HEX_DEFAULT_ID_WIDTH) const;

  struct BankLine {
    int bank_id;
    int64_t line_id;
    std::vector<uint8_t> data;
    BankLine() : bank_id(-1), line_id(-1) {}
  };
  static BankLine parseHexLine(const string &hex_line);

 protected:
  string getHexLine(const uint8_t *line_data, int line_addr, int addr_width,
                    int bank_id_width) const;

 public:
  Bank(const Bank &) = delete;
  Bank &operator=(const Bank &) = delete;

 protected:
  int id_;
  int width_;
  std::vector<uint8_t> data_;
  mutable std::mutex mtx_;
};  // class Bank

}  // namespace dst
}  // namespace cps
