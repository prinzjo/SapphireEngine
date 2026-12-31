engine_module(Engine PUBLIC Engine::Core Engine::Platform PRIVATE Engine::RHI)

option(SAPPHIRE_ENABLE_RHI_VALIDATION "Enable SAPPHIRE_RHI_VALIDATION" OFF)
if(SAPPHIRE_ENABLE_RHI_VALIDATION)
    target_compile_definitions(SapphireEngine PRIVATE SAPPHIRE_ENABLE_RHI_VALIDATION)
endif()