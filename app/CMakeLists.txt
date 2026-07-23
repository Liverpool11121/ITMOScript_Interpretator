add_executable(itmoscript_cli main.cpp)

target_link_libraries(itmoscript_cli PRIVATE ITMOScript::ITMOScript)
target_compile_features(itmoscript_cli PRIVATE cxx_std_17)

set_target_properties(
        itmoscript_cli
        PROPERTIES
        CXX_EXTENSIONS OFF
        OUTPUT_NAME itmoscript
)
