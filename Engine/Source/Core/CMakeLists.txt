engine_module(Core PRIVATE spdlog::spdlog)

option(SAPPHIRE_ENABLE_ASSERTS "Enable SAPPHIRE_ASSERT" OFF)
if(SAPPHIRE_ENABLE_ASSERTS)
    target_compile_definitions(SapphireCore PUBLIC SAPPHIRE_ENABLE_ASSERTS)
endif()

if(MSVC)
    target_compile_options(SapphireCore PUBLIC /Zc:preprocessor)
endif()