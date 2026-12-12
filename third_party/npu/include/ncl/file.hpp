#pragma once

#include "misc.hpp"
#include "str.hpp"

namespace cps {

enum class SaveMode { TRUNC, APPEND, NUM };

/**
 * get the prefix of the file name,
 * for example: given test.bin, return test
 *
 * @param fname: input file name.
 * @return: file name prefix.
 */
string getFilePrefix(const string &fname);

/**
 * get the suffix of the file name,
 * for example: given test.bin, return bin
 *
 * @param fname: input file name.
 * @return: file name suffix.
 */
string getFileSuffix(const string &fname);
uint64_t getFileSize(const string &fname);

uint64_t loadBin(const string &fname, char *data, uint64_t size);
vector<uint8_t> loadBin(const string &fname);
void saveBin(const string &fname, const char *data, uint64_t size,
             SaveMode mode = SaveMode::TRUNC);

template <typename T>
uint64_t loadDec(const string &fname, T *data, uint64_t size);
template <typename T>
void saveDec(const string &fname, const T *data, uint64_t size,
             int line_size = 1, SaveMode mode = SaveMode::TRUNC);

void delFileOrDir(const string &name);
bool chkFile(const string &name, bool del_exists = false);
bool chkFolder(const string &name, bool del_exists = false);
bool isDir(const string &name);
vector<string> getDirFiles(const string &path, bool recursive = false);
vector<string> getDirDirs(const string &path, bool recursive = false);

}  // namespace cps

// for all template implementation file
#include "file_template.hpp"
