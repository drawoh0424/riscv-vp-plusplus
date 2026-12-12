#pragma once

#include "inst_holder.hpp"

namespace cps {
namespace nipe {

class InstPackage {
 public:
  explicit InstPackage(const InstTable *inst_table, const string &name = "");
  virtual ~InstPackage() = default;

 public:
  void addInstHolder(shared_ptr<InstHolder> inst_holder);
  InstHolder *getInstHolder(int index) const;
  vector<InstHolder *> getAllInstHolders() const;
  int getInstHolderNum() const;

  int getInstNum() const;
  vector<InstData *> getAllInsts() const;
  InstData *getInst(int inst_index) const;

  int getInstCountOfInstType(int inst_type) const;
  int getInstCountOfCategory(int inst_category) const;

  string getAssembly() const;
  vector<uint8_t> getBinary() const;
  int getBinarySize() const;
  void writeFile(const string &filename, InstFileType inst_file_type) const;

  const InstTable *getInstTable() const;

  vector<string> check() const;
  vector<vector<int>> getWaitReleaseMatrix() const;

 protected:
  void writeToAsmFile(const string &filename) const;
  void writeToBinFile(const string &filename) const;

  // supply for pybind
  vector<shared_ptr<InstData>> getAllInstsForPybind();
  shared_ptr<InstData> getInstForPybind(int inst_index);
  list<shared_ptr<InstHolder>> &getAllInstHoldersForPybind();
  shared_ptr<InstHolder> getInstHolderForPybind(int index);

 protected:
  const InstTable *inst_table_;
  string name_;
  list<shared_ptr<InstHolder>> inst_holder_list_;
};  // class InstPackage

}  // namespace nipe
}  // namespace cps
