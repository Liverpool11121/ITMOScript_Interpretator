add_library(itmoscript STATIC)
add_library(ITMOScript::ITMOScript ALIAS itmoscript)

target_sources(
        itmoscript
        PRIVATE
        api/interpreter.cpp
        ast/AST.cpp
        lexer/LexicalAnalyzer.cpp
        modules/LibParser.cpp
        parser/Parser.cpp
        runtime/Interpreter.cpp
        runtime/Value.cpp
)

target_include_directories(
        itmoscript
        PUBLIC
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
        PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_compile_features(itmoscript PUBLIC cxx_std_17)

if(MSVC)
    target_compile_options(itmoscript PRIVATE /W4)
    if(ITMOSCRIPT_WARNINGS_AS_ERRORS)
        target_compile_options(itmoscript PRIVATE /WX)
    endif()
else()
    target_compile_options(itmoscript PRIVATE -Wall -Wextra -Wpedantic)
    if(ITMOSCRIPT_WARNINGS_AS_ERRORS)
        target_compile_options(itmoscript PRIVATE -Werror)
    endif()
endif()

set_target_properties(
        itmoscript
        PROPERTIES
        CXX_EXTENSIONS OFF
        OUTPUT_NAME itmoscript
)
