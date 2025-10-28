cmake_minimum_required(VERSION 3.8)
project(px4_fake_localizer)

#-----------------------------------------------------
# Compiler options
#-----------------------------------------------------
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if (NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
  add_compile_options(-O3)
endif()

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic -Wshadow)
endif()

#-----------------------------------------------------
# Dependencies
#-----------------------------------------------------
find_package(ament_cmake REQUIRED)
find_package(gz-transport12 REQUIRED)
set(ROS_DEPENDENCIES
  rclcpp
  geometry_msgs
)
foreach(DEP ${ROS_DEPENDENCIES})
  find_package(${DEP} REQUIRED)
endforeach()

#-----------------------------------------------------
# Build targets
#-----------------------------------------------------
add_library(${PROJECT_NAME} src/fake_localizer.cpp)
ament_target_dependencies(${PROJECT_NAME} ${ROS_DEPENDENCIES})
target_include_directories(${PROJECT_NAME}
  PUBLIC
    $<INSTALL_INTERFACE:include>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)
target_link_libraries(${PROJECT_NAME} gz-transport12)

add_executable(${PROJECT_NAME}_node src/fake_localizer_node.cpp)
target_link_libraries(${PROJECT_NAME}_node ${PROJECT_NAME})

#-----------------------------------------------------
# Install targets
#-----------------------------------------------------
install(
  DIRECTORY include/
  DESTINATION include/${PROJECT_NAME}
)

install(
  TARGETS ${PROJECT_NAME}
  EXPORT export_${PROJECT_NAME}
  LIBRARY DESTINATION lib
  ARCHIVE DESTINATION lib
  RUNTIME DESTINATION bin
)

install(
  TARGETS ${PROJECT_NAME}_node
  DESTINATION lib/${PROJECT_NAME}
)

install(
  DIRECTORY launch/
  DESTINATION share/${PROJECT_NAME}/launch
)

#-----------------------------------------------------
# Export targets
#-----------------------------------------------------
ament_export_targets(export_${PROJECT_NAME} HAS_LIBRARY_TARGET)
ament_export_dependencies(${ROS_DEPENDENCIES})

ament_package()