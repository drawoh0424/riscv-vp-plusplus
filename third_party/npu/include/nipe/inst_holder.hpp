#pragma once

#include "inst_data.hpp"
#include "inst_factory.hpp"

namespace cps {
namespace nipe {

class InstHolder {
 public:
  explicit InstHolder(const InstFactory *inst_factory, const string &name = "");
  virtual ~InstHolder() = default;

  // basic insterface
  int getInstNum() const { return inst_data_.size(); }
  InstData *getInst(int inst_index) const;
  vector<InstData *> getAllInsts() const;
  string getAssembly() const;
  void setAssembly(const string &inst_assembly);
  vector<uint8_t> getBinary() const;
  int getBinarySize() const;
  void setBinary(const vector<uint8_t> &bin);
  void setBinary(const void *bin, size_t bin_size);

  // add inst data object into inst holder
  void addInst(shared_ptr<InstData> inst);
  void insertInst(int inst_index, shared_ptr<InstData> inst);
  shared_ptr<InstData> moveOutInstData(int inst_index);

  void addDescription(const string &desc);
  const vector<string> &getDescription() const;

  const string &getName() const;
  void setName(const string &name);

  virtual void clear();

  virtual vector<string> check() const;

  void readFile(const string &filename, InstFileType inst_file_type);
  void writeFile(const string &filename, InstFileType inst_file_type) const;

  const InstTable *getInstTable() const;

  int getInstCountOfInstType(int inst_type) const;
  int getInstCountOfCategory(int inst_category) const;

  vector<vector<int>> getWaitReleaseMatrix() const;

 protected:
  virtual void writeToAsmFile(const string &filename) const;
  virtual void writeToBinFile(const string &filename) const;

  virtual void parseAsmFile(const string &filename);
  virtual void parseBinFile(const string &filename);

  virtual void parseAsmStream(istream &in);

  virtual vector<string> checkInnerDependenceWait(
      vector<vector<int>> &io_wait_release_matrix, size_t &io_inst_index) const;
  static vector<string> checkInnerDependenceRelease(
      const vector<vector<int>> &wait_release_matrix,
      const vector<string> &category_name_vec);

 protected:
  // supply for pybind
  vector<shared_ptr<InstData>> &getAllInstsForPybind();
  shared_ptr<InstData> getInstForPybind(int inst_index);

  friend class InstPackage;
  virtual string getAssemblyAsInstSection(
      int &normal_inst_counter_base, int &debug_inst_counter_base,
      const vector<int> &global_inst_type_counters_base,
      const vector<int> &global_inst_category_counters_base) const;

 protected:
  vector<shared_ptr<InstData>> inst_data_;
  vector<string> inst_description_;
  string name_;

  vector<int> inst_category_counter_vec_;
  vector<int> inst_type_counter_vec_;

  const InstFactory *inst_factory_;
  const InstTable *inst_table_;

 private:
  InstHolder(const InstHolder &) = delete;
  InstHolder &operator=(const InstHolder &) = delete;
};  // class InstHolder

}  // namespace nipe
}  // namespace cps
