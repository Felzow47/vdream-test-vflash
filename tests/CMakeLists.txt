# SPDX-FileCopyrightText: 2025-2026 FODSOFT. Neo Fodere de Frutos
# SPDX-License-Identifier: GPL-3.0+

add_executable(vflash_bench EXCLUDE_FROM_ALL vflash_bench.c)
target_link_libraries(vflash_bench PRIVATE vdreamcore_static)

# The generators run on the machine that builds: with a target of another architecture (Windows on ARM
# built on an x64 runner, for one) the compiler of the project makes programs that cannot run here.
set(_vd_cross ${CMAKE_CROSSCOMPILING})
if (MSVC AND (CMAKE_C_COMPILER_ARCHITECTURE_ID MATCHES "ARM" OR CMAKE_GENERATOR_PLATFORM MATCHES "ARM"))
	set(_vd_cross ON)
endif()

if (_vd_cross)
	find_program(VDREAM_HOST_CC NAMES cc gcc clang)
	set(_vd_cc ${VDREAM_HOST_CC})
	set(_vd_msvc OFF)
	if (CMAKE_HOST_WIN32)
		set(_vd_host_exe ".exe")
	else()
		set(_vd_host_exe "")
	endif()
else()
	set(_vd_cc ${CMAKE_C_COMPILER})
	set(_vd_msvc ${MSVC})
	set(_vd_host_exe ${CMAKE_EXECUTABLE_SUFFIX})
endif()

if (NOT _vd_cc)
	message(WARNING "No host C compiler found: the test ROMs (V.Smile and V.Flash) are not generated.")
	return()
endif()

set(VSMILE_TESTROM ${CMAKE_BINARY_DIR}/tests/roms/vsmile_testrom.bin)
add_custom_command(
	OUTPUT ${VSMILE_TESTROM}
	COMMAND ${CMAKE_COMMAND}
		-DCC=${_vd_cc}
		-DMSVC_CC=${_vd_msvc}
		-DHOST_EXE=${_vd_host_exe}
		-DSRC=${CMAKE_CURRENT_SOURCE_DIR}/vsmile_testrom.c
		-DINPUTS=${CMAKE_SOURCE_DIR}/assets/img/vritxy.bmp
		-DOUT=${VSMILE_TESTROM}
		-DWORK=${CMAKE_CURRENT_BINARY_DIR}/scratch
		-P ${CMAKE_SOURCE_DIR}/cmake/VDreamTestRom.cmake
	DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/vsmile_testrom.c ${CMAKE_SOURCE_DIR}/assets/img/vritxy.bmp
		${CMAKE_SOURCE_DIR}/cmake/VDreamTestRom.cmake
	COMMENT "Generating the V.Smile test cartridge"
	VERBATIM)
add_custom_target(vsmile_testrom_bin ALL DEPENDS ${VSMILE_TESTROM})

# The V.Flash test ROM: a boot image, not a disc. Its model data (vflash_model.h) is made from
# assets/models/vritxy.glb by tools/glb_to_vflash.py and kept in the tree, so no Python is needed here.
set(VFLASH_TESTROM ${CMAKE_BINARY_DIR}/tests/roms/vflash_testrom.bin)
add_custom_command(
	OUTPUT ${VFLASH_TESTROM}
	COMMAND ${CMAKE_COMMAND}
		-DCC=${_vd_cc}
		-DMSVC_CC=${_vd_msvc}
		-DHOST_EXE=${_vd_host_exe}
		-DSRC=${CMAKE_CURRENT_SOURCE_DIR}/vflash_testrom.c
		-DINPUTS=
		-DOUT=${VFLASH_TESTROM}
		-DWORK=${CMAKE_CURRENT_BINARY_DIR}/scratch
		-P ${CMAKE_SOURCE_DIR}/cmake/VDreamTestRom.cmake
	DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/vflash_testrom.c ${CMAKE_CURRENT_SOURCE_DIR}/vflash_model.h
		${CMAKE_SOURCE_DIR}/cmake/VDreamTestRom.cmake
	COMMENT "Generating the V.Flash test ROM"
	VERBATIM)
add_custom_target(vflash_testrom_bin ALL DEPENDS ${VFLASH_TESTROM})

# Kept out of bin/, which is what gets packaged.
add_executable(vsmile_smoke vsmile_smoke.c)
target_link_libraries(vsmile_smoke PRIVATE vdreamcore_static)
foreach (config DEBUG RELEASE RELWITHDEBINFO MINSIZEREL)
	set_target_properties(vsmile_smoke PROPERTIES RUNTIME_OUTPUT_DIRECTORY_${config} ${CMAKE_CURRENT_BINARY_DIR})
endforeach()
add_test(NAME vsmile_smoke COMMAND vsmile_smoke ${VSMILE_TESTROM})
set_tests_properties(vsmile_smoke PROPERTIES TIMEOUT 60)
