add_library(taller_toml_comun STATIC
    constantes_toml.h
    lectura_toml.cpp
    lectura_toml.h
    )
target_include_directories(taller_toml_comun PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(taller_toml_comun PUBLIC tomlplusplus::tomlplusplus)
