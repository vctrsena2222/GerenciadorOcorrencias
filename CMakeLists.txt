
cmake_minimum_required(VERSION 3.16)

project(GerenciadorOcorrencias VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets LinguistTools Sql)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets LinguistTools Sql)

set(TS_FILES GerenciadorOcorrencias_pt_BR.ts)

set(PROJECT_SOURCES
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    novasolicitacao.cpp
    novasolicitacao.h
    novasolicitacao.ui
    ocorrencia.cpp
    ocorrencia.h
    detalheocorrencia.h
    detalheocorrencia.cpp
    itemavariado.h
    itemavariado.cpp
    itemextraviado.h
    itemextraviado.cpp
    buscafilial.h
    buscafilial.cpp
    resumosolicitacaobusca.h
    resumosolicitacaobusca.cpp
    bancodedados.h
    bancodedados.cpp
    ${TS_FILES}
)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(GerenciadorOcorrencias
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
        bancodedados.h bancodedados.cpp
    )

    qt_create_translation(QM_FILES ${CMAKE_SOURCE_DIR} ${TS_FILES})
else()
    if(ANDROID)
        add_library(GerenciadorOcorrencias SHARED
            ${PROJECT_SOURCES}
        )
    else()
        add_executable(GerenciadorOcorrencias
            ${PROJECT_SOURCES}
        )
    endif()

    qt5_create_translation(QM_FILES ${CMAKE_SOURCE_DIR} ${TS_FILES})
endif()

target_link_libraries(GerenciadorOcorrencias PRIVATE
    Qt${QT_VERSION_MAJOR}::Widgets
    Qt${QT_VERSION_MAJOR}::Sql
)

include(GNUInstallDirs)

install(TARGETS GerenciadorOcorrencias
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(GerenciadorOcorrencias)
endif()
