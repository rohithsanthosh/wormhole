cmake_minimum_required(VERSION 3.0.2)
project(anscer_wormhole)


find_package(catkin REQUIRED COMPONENTS
roscpp
rospy
std_msgs
actionlib
actionlib_msgs
move_base_msgs
geometry_msgs
message_generation
)


add_action_files(
DIRECTORY action
FILES MultiMapNav.action
)


generate_messages(
DEPENDENCIES actionlib_msgs std_msgs geometry_msgs
)


catkin_package(
CATKIN_DEPENDS roscpp rospy std_msgs actionlib message_runtime geometry_msgs
)


include_directories(
include
${catkin_INCLUDE_DIRS}
)


add_executable(multi_map_nav_server src/multi_map_action_server.cpp)
add_dependencies(multi_map_nav_server ${${PROJECT_NAME}_EXPORTED_TARGETS} ${catkin_EXPORTED_TARGETS})
target_link_libraries(multi_map_nav_server ${catkin_LIBRARIES} sqlite3)