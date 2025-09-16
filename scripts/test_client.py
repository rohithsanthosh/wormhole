#!/usr/bin/env python3
import rospy
import actionlib
from anscer_wormhole.msg import MultiMapNavAction, MultiMapNavGoal
from geometry_msgs.msg import PoseStamped


if __name__ == "__main__":
rospy.init_node('test_multi_map_client')
client = actionlib.SimpleActionClient('multi_map_nav', MultiMapNavAction)
rospy.loginfo("Waiting for server...")
client.wait_for_server(timeout=rospy.Duration(10))
g = MultiMapNavGoal()
g.target.header.frame_id = "map"
g.target.pose.position.x = 1.5
g.target.pose.position.y = -0.5
g.target.pose.orientation.w = 1.0
g.target_map = "room2"
client.send_goal(g)
client.wait_for_result()
print("Result:", client.get_result())