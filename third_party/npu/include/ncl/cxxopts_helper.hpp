#pragma once

#include <iostream>
#include <string>
#include <vector>

#include "cxxopts.hpp"

#define CXXOPTS_PARSE_CMD_REQUIRED(var, param_name, data_type) \
  if (result.count(#param_name)) {                             \
    var = result[#param_name].as<data_type>();                 \
  } else {                                                     \
    std::cerr << #param_name << " is required!\n";             \
    exit(1);                                                   \
  }

#define CXXOPTS_PARSE_CMD_OPTIONAL(var, param_name, data_type) \
  if (result.count(#param_name)) {                             \
    var = result[#param_name].as<data_type>();                 \
  }

#define CXXOPTS_PARSE_CMD_WITH_DEFAULT(var, param_name, data_type) \
  var = result[#param_name].as<data_type>();

#define CXXOPTS_OPTIONS_DEFINE_AND_INIT()                                   \
  string option_header = string(argv[0]) + string(" command line options"); \
  cxxopts::Options options(argv[0], option_header.c_str());                 \
  options.positional_help("[optional args]").show_positional_help();        \
  options.allow_unrecognised_options();                                     \
  options.set_width(70).set_tab_expansion();

#define CXXOPTS_OPTIONS_PARSE_AND_CHECK()                                    \
  auto result = options.parse(argc, argv);                                   \
  std::vector<std::string> unknown_options = result.unmatched();             \
  if (unknown_options.size() > 0) {                                          \
    std::cerr << argv[0] << ": unrecognized option: " << unknown_options[0]  \
              << "\n";                                                       \
    std::cerr << "Try \'" << argv[0] << " --help\' for more information.\n"; \
    exit(1);                                                                 \
  }                                                                          \
  if (result.count("help")) {                                    \
    std::cout << options.help() << "\n";                                     \
    exit(0);                                                                 \
  }

#define CXXOPTS_CATCH_EXCEPTION()                          \
  catch (const cxxopts::exceptions::exception& e) {        \
    cerr << "error parsing options: " << e.what() << "\n"; \
    exit(1);                                               \
  }
