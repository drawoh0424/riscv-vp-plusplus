#pragma once

#include "dst/basis.hpp"

namespace cps {
namespace dst {

class Ddr {
 public:
  static constexpr uint32_t BLOCK_SIZE = 4096;
  static constexpr uint32_t HEX_DEFAULT_LINE_SIZE = 16;
  static constexpr uint32_t HEX_DEFAULT_ADDR_WIDTH = 10;

 public:
  static Ddr *getInstance();
  static int64_t blockSize();

  void read(void *buf, int64_t addr, int64_t size) const;
  vector<uint8_t> read(int64_t addr, int64_t size) const;
  void write(const void *data, int64_t addr, int64_t size);
  string getHex(int line_size = HEX_DEFAULT_LINE_SIZE,
                int addr_width = HEX_DEFAULT_ADDR_WIDTH) const;
  void setHex(const string &hex);
  void clear();

  void loadBin(const string &filename, int64_t addr);
  void loadDec(const string &filename, int64_t addr);
  void loadHex(const string &filename);
  void saveBin(const string &filename, int64_t addr, int64_t size) const;
  void saveDec(const string &filename, int64_t addr, int64_t size) const;
  void saveHex(const string &filename, int64_t addr, int64_t size,
               cps::SaveMode save_mode = cps::SaveMode::TRUNC,
               int line_size = HEX_DEFAULT_LINE_SIZE,
               int addr_width = HEX_DEFAULT_ADDR_WIDTH) const;
  void saveHexAll(const string &filename, int line_size = HEX_DEFAULT_LINE_SIZE,
                  int addr_width = HEX_DEFAULT_ADDR_WIDTH) const;

  struct AccessStatistics {
    int64_t read_bytes;
    int64_t write_bytes;
    int64_t read_count;
    int64_t write_count;
    AccessStatistics()
        : read_bytes(0), write_bytes(0), read_count(0), write_count(0) {}
  };
  const AccessStatistics &getAccessStatistics() const {
    return access_statistics_;
  };
  void printStatus() const;

 protected:
  static string getHex(const uint8_t *data, int64_t data_size,
                       int64_t addr_base, int line_size, int addr_width);
  void parseHexStream(istream &ss);

 private:
  Ddr();

 public:
  Ddr(const Ddr &) = delete;
  Ddr(Ddr &&) = delete;
  Ddr &operator=(const Ddr &) = delete;
  Ddr &operator=(Ddr &&) = delete;

 private:
  mutable AccessStatistics access_statistics_;

  mutable std::mutex mtx_;
  std::map<int64_t, std::array<uint8_t, BLOCK_SIZE>> block_map_;
};  // class Ddr

}  // namespace dst
}  // namespace cps
