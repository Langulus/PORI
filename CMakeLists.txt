cmake_minimum_required(VERSION 3.30)
project(LangulusPORI
   VERSION         1.0.0
   DESCRIPTION     "Langulus point-of-reflection information library"
   HOMEPAGE_URL    https://langulus.com
)

# Check if this project is built as standalone, or a part of something else 
if (PROJECT_IS_TOP_LEVEL OR NOT LANGULUS)
   set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${PROJECT_BINARY_DIR}/bin)
   set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${PROJECT_BINARY_DIR}/bin)
   set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${PROJECT_BINARY_DIR}/lib)
   include(LangulusUtilities.cmake)
   fetch_langulus_module(CT GIT_TAG wip)
   if (LANGULUS_OPTION_LOGGING)
      fetch_langulus_module(Logger GIT_TAG wip)
   endif()
endif()

# Build and install library                                                 
add_langulus_library(LangulusPORI
   SOURCES  $<$<BOOL:${LANGULUS_OPTION_LOGGING}>:$<TARGET_OBJECTS:LangulusLogger>>
            $<$<BOOL:${LANGULUS_OPTION_MANAGED_REFLECTION}>:source/Registry.cpp source/Boundary.cpp>
            source/DefinitionData.cpp
            source/MetaConst.cpp
            source/MetaVerb.cpp
)

target_include_directories(LangulusPORI
   PUBLIC   include
)

target_link_libraries(LangulusPORI
   PUBLIC   LangulusCT
            $<$<BOOL:${LANGULUS_OPTION_LOGGING}>:LangulusLogger>
)

target_compile_definitions(LangulusPORI
   PRIVATE  LANGULUS_EXPORT_ALL
)

if(LANGULUS_OPTION_TESTING)
   enable_testing()
   add_subdirectory(test)
endif()