add_library(thermomatter_core STATIC
  grid.cpp
  solver.cpp
)

add_library(ThermoMatter::core ALIAS thermomatter_core)

target_include_directories(thermomatter_core
  PUBLIC ${PROJECT_SOURCE_DIR}/include
)

target_compile_features(thermomatter_core PUBLIC cxx_std_20)

if(TM_ENABLE_OPENMP)
  find_package(OpenMP REQUIRED)
  target_link_libraries(thermomatter_core PRIVATE OpenMP::OpenMP_CXX)
endif()
