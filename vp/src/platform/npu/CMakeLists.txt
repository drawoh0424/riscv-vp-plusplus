# Prebuilt NPU functional model, vendored under this repository:
#   third_party/npu/include/{dst,nipe,ncl}
#   third_party/npu/lib/{libdst,libnipe,libncl}.a
set(_NPU_VENDOR_ROOT "${CMAKE_SOURCE_DIR}/../third_party/npu")
get_filename_component(_NPU_VENDOR_ROOT "${_NPU_VENDOR_ROOT}" ABSOLUTE)

set(_NPU_INCLUDE_DIR "${_NPU_VENDOR_ROOT}/include")
set(_NPU_DST_LIBRARY "${_NPU_VENDOR_ROOT}/lib/libdst.a")
set(_NPU_NIPE_LIBRARY "${_NPU_VENDOR_ROOT}/lib/libnipe.a")
set(_NPU_NCL_LIBRARY "${_NPU_VENDOR_ROOT}/lib/libncl.a")

if(NOT EXISTS "${_NPU_INCLUDE_DIR}/dst/npu_simulator.hpp"
		OR NOT EXISTS "${_NPU_INCLUDE_DIR}/nipe/nipe.hpp"
		OR NOT EXISTS "${_NPU_INCLUDE_DIR}/ncl/ncl.hpp"
		OR NOT EXISTS "${_NPU_DST_LIBRARY}"
		OR NOT EXISTS "${_NPU_NIPE_LIBRARY}"
		OR NOT EXISTS "${_NPU_NCL_LIBRARY}")
	message(FATAL_ERROR
		"Vendored NPU model is incomplete under ${_NPU_VENDOR_ROOT}. "
		"Expected headers in include/ and libdst.a, libnipe.a, libncl.a in lib/.")
endif()

find_package(OpenMP REQUIRED)

add_library(platform-npu
	npu.cpp
	npu.h)

target_include_directories(platform-npu PUBLIC
	${CMAKE_CURRENT_SOURCE_DIR}
	${_NPU_INCLUDE_DIR})

target_link_libraries(platform-npu PUBLIC
	-Wl,--start-group
	${_NPU_DST_LIBRARY}
	${_NPU_NIPE_LIBRARY}
	${_NPU_NCL_LIBRARY}
	-Wl,--end-group
	OpenMP::OpenMP_CXX
	systemc)

add_executable(npu32-vp main.cpp)
target_compile_definitions(npu32-vp PUBLIC TARGET_RV32)
target_link_libraries(npu32-vp
	rv32
	platform-npu
	platform-common
	gdb-mc
	${Boost_LIBRARIES}
	systemc
	pthread)

install(TARGETS npu32-vp RUNTIME DESTINATION bin)
