# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "")
  file(REMOVE_RECURSE
  "CMakeFiles/inventaris_autogen.dir/AutogenUsed.txt"
  "CMakeFiles/inventaris_autogen.dir/ParseCache.txt"
  "inventaris_autogen"
  )
endif()
