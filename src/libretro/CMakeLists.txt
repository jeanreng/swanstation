add_library(swanstation_libretro SHARED
  libretro_audio_stream.cpp
  libretro_audio_stream.h
  libretro_game_settings.cpp
  libretro_game_settings.h
  libretro_host_display.cpp
  libretro_host_display.h
  libretro_host_interface.cpp
  libretro_settings_interface.cpp
  libretro_settings_interface.h
  splitscreen/sio_bridge.cpp
  splitscreen/sio_bridge.h
  splitscreen/composite.cpp
  splitscreen/composite.h
  splitscreen/link_session.cpp
  splitscreen/link_session.h
  splitscreen/config.cpp
  splitscreen/splitscreen_config.h
  splitscreen/psx_instance.h
)

target_include_directories(swanstation_libretro PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")

target_link_libraries(swanstation_libretro PRIVATE core common glad vulkan-loader libretro-common)

# no lib prefix
set_target_properties(swanstation_libretro PROPERTIES PREFIX "")

# drop in the build directory
set_target_properties(swanstation_libretro PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")
set_target_properties(swanstation_libretro PROPERTIES LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")

# work around .sln issue of hardcoded config directories
if(WIN32)
  set_target_properties(swanstation_libretro PROPERTIES RUNTIME_OUTPUT_DIRECTORY_DEBUG "${CMAKE_BINARY_DIR}")
  set_target_properties(swanstation_libretro PROPERTIES RUNTIME_OUTPUT_DIRECTORY_RELEASE "${CMAKE_BINARY_DIR}")
endif()

# for android, suffix _android
if(ANDROID)
  set_target_properties(swanstation_libretro PROPERTIES OUTPUT_NAME "swanstation_libretro_android")
endif()
