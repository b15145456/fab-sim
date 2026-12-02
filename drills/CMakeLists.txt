# 每個 drill 一個 executable：fab_add_drill(p01 p01/p01.cpp)
function(fab_add_drill name)
  add_executable(${name} ${ARGN})
  target_link_libraries(${name} PRIVATE fab_options)
endfunction()

fab_add_drill(p01 p01/p01.cpp)
