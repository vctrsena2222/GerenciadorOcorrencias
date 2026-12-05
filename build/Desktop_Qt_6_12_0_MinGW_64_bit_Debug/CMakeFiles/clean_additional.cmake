# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\GerenciadorOcorrencias_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\GerenciadorOcorrencias_autogen.dir\\ParseCache.txt"
  "GerenciadorOcorrencias_autogen"
  )
endif()
