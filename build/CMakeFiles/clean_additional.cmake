# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "BinarySearchTreeGUI_autogen"
  "CMakeFiles\\BinarySearchTreeGUI_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\BinarySearchTreeGUI_autogen.dir\\ParseCache.txt"
  )
endif()
