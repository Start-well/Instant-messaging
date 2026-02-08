# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\Tcp-Server_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\Tcp-Server_autogen.dir\\ParseCache.txt"
  "Tcp-Server_autogen"
  )
endif()
