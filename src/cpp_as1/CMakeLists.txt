cmake_minimum_required(VERSION 3.5)
project(cpp_as1)

# Ensure C++14 is used for this package
if(NOT CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 14)
endif()

# Find the necessary dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(turtlesim REQUIRED)

# Include directories (optional, if needed for headers)
include_directories(
  include
)

# Create the executable for the first_node_interface
add_executable(first_node_interface src/first_node_interface.cpp)
ament_target_dependencies(first_node_interface rclcpp std_msgs geometry_msgs)

# Create the executable for the rotation node
add_executable(rotation src/rotation.cpp)
ament_target_dependencies(rotation rclcpp std_msgs geometry_msgs)

# Create the executable for the manager_node
add_executable(secondNodeBasicTurtlesControl src/secondNodeBasicTurtlesControl.cpp)
ament_target_dependencies(secondNodeBasicTurtlesControl rclcpp std_msgs geometry_msgs turtlesim)

# Install the executables
install(TARGETS
  first_node_interface
  rotation
  secondNodeBasicTurtlesControl
  DESTINATION lib/${PROJECT_NAME}
)

# Ensure the package is correctly installed
ament_package()

