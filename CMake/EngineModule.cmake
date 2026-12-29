function(engine_module name)
  set(target_name "Sapphire${name}")

  cmake_parse_arguments(ARG "" "" "PUBLIC;PRIVATE" ${ARGN})

  file(GLOB_RECURSE src CONFIGURE_DEPENDS
       Public/*.h Private/*.h Private/*.cpp)

  if(NOT LINUX)
    list(FILTER src EXCLUDE REGEX "/Private/Linux/")
  endif()

  if(NOT WIN32)
    list(FILTER src EXCLUDE REGEX "/Private/Windows/")
  endif()

  add_library(${target_name} STATIC ${src})
  add_library(Engine::${name} ALIAS ${target_name})
  target_compile_features(${target_name} PUBLIC cxx_std_23)
  target_include_directories(${target_name} PUBLIC Public PRIVATE Private)
  target_link_libraries(${target_name}
    PUBLIC ${ARG_PUBLIC} PRIVATE ${ARG_PRIVATE})

  enable_warnings(${target_name})

  if(ARG_UNPARSED_ARGUMENTS)
    message(FATAL_ERROR "Unknown arguments: ${ARG_UNPARSED_ARGUMENTS} for module ${name}")
  endif()

  foreach(dep IN LISTS ARG_PUBLIC ARG_PRIVATE)
    if (NOT TARGET "${dep}")
      message(FATAL_ERROR "Module '${name}' depends on undefined target '${dep}'. "
        "Forward dependencies are forbidden")
    endif()
  endforeach()

endfunction()
