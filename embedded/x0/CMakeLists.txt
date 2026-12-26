idf_component_register(SRC_DIRS src src/components INCLUDE_DIRS include PRIV_INCLUDE_DIRS src)
target_compile_features(${COMPONENT_LIB} PUBLIC cxx_std_17)
