add_library(taller_qt_comun STATIC
    navegador_paginas.cpp
    navegador_paginas.h
    vista_responsive.cpp
    vista_responsive.h
    )
set_target_properties(taller_qt_comun PROPERTIES AUTOMOC ON)
target_include_directories(taller_qt_comun PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(taller_qt_comun PUBLIC Qt6::Widgets)
