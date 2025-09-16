// multi_map_action_server.cpp
}
sqlite3_finalize(res);
sqlite3_close(db);
return false;
}


void sendMoveBaseGoal(const geometry_msgs::PoseStamped &goal) {
move_base_msgs::MoveBaseGoal mbg;
mbg.target_pose = goal;
mb_ac_.sendGoal(mbg);
mb_ac_.waitForResult();
}


void switchMap(const std::string &mapname) {
std::string pkg = ros::package::getPath("anscer_wormhole");
std::string mapyaml = pkg + "/maps/" + mapname + ".yaml";
std::string cmd = "bash " + pkg + "/scripts/map_switch.sh " + mapyaml + " &";
ROS_INFO("Running: %s", cmd.c_str());
system(cmd.c_str());
ros::Duration(2.0).sleep();
}


void publishInitialPose(const geometry_msgs::PoseStamped &p) {
geometry_msgs::PoseWithCovarianceStamped init;
init.header.stamp = ros::Time::now();
init.header.frame_id = "map";
init.pose.pose = p.pose;
// small covariance for confident localization
init.pose.covariance[0] = 0.25;
init.pose.covariance[7] = 0.25;
init.pose.covariance[35] = 0.06853891945200942;
pub_initialpose_.publish(init);
ros::Duration(1.0).sleep();
}


void executeCB(const anscer_wormhole::MultiMapNavGoalConstPtr &g) {
anscer_wormhole::MultiMapNavResult result;
anscer_wormhole::MultiMapNavFeedback feedback;
ROS_INFO("Goal received: target map = %s", g->target_map.c_str());


if (g->target_map == current_map_) {
feedback.status = "Same map: sending direct goal";
as_.publishFeedback(feedback);
sendMoveBaseGoal(g->target);
if (mb_ac_.getState() == actionlib::SimpleClientGoalState::SUCCEEDED) {
result.success = true; result.message = "Reached in same map"; as_.setSucceeded(result);
} else { result.success = false; result.message = "Failed in same map"; as_.setAborted(result); }
return;
}


geometry_msgs::PoseStamped wormpose;
if (!queryWormhole(current_map_, g->target_map, wormpose)) {
result.success = false; result.message = "No wormhole found";
as_.setAborted(result); return;
}


feedback.status = "Going to wormhole"; as_.publishFeedback(feedback);
sendMoveBaseGoal(wormpose);
if (mb_ac_.getState() != actionlib::SimpleClientGoalState::SUCCEEDED) {
result.success = false; result.message = "Failed to reach wormhole"; as_.setAborted(result); return;
}


feedback.status = "Switching maps"; as_.publishFeedback(feedback);
switchMap(g->target_map);
current_map_ = g->target_map;


publishInitialPose(wormpose);


feedback.status = "Going to final target"; as_.publishFeedback(feedback);
sendMoveBaseGoal(g->target);


if (mb_ac_.getState() == actionlib::SimpleClientGoalState::SUCCEEDED) {
result.success = true; result.message = "Reached target after map switch";
as_.setSucceeded(result);
} else {
result.success = false; result.message = "Failed after map switch";
as_.setAborted(result);
}
}
};


int main(int argc, char** argv) {
ros::init(argc, argv, "multi_map_nav_server");
MultiMapNavServer server("multi_map_nav");
ros::spin();
return 0;
}