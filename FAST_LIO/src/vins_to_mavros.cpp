#include <ros/ros.h>
#include <nav_msgs/Odometry.h>
#include <geometry_msgs/PoseStamped.h>
#include <tf2/LinearMath/Quaternion.h>
#include <tf2/LinearMath/Vector3.h>
#include <tf2_geometry_msgs/tf2_geometry_msgs.h>
#include <cmath>

geometry_msgs::PoseStamped px4_pose;
ros::Publisher px4_pub;

void poseCb(const nav_msgs::Odometry::ConstPtr& msg) {
    // 1. 定义修正四元数
    tf2::Quaternion correction_quaternion;
    correction_quaternion.setRPY(0, -20.0 * M_PI / 180.0, 0);

    // 2. 获取原始姿态四元数
    tf2::Quaternion original_quaternion;
    tf2::fromMsg(msg->pose.pose.orientation, original_quaternion);

    // 3. 将修正旋转应用到原始姿态上
    tf2::Quaternion corrected_quaternion = original_quaternion * correction_quaternion;
    corrected_quaternion.normalize();

    // 4. 获取原始位置信息并将其转换为 tf2::Vector3
    tf2::Vector3 original_position;
    tf2::fromMsg(msg->pose.pose.position, original_position);

    // 5. 将修正旋转应用到位置向量上
    tf2::Vector3 corrected_position = tf2::quatRotate(correction_quaternion, original_position);

    // 6. 填充要发布的消息
    px4_pose.header = msg->header;
    
    // 关键修改：将 corrected_position (tf2::Vector3) 的分量逐个赋值给 px4_pose.pose.position (geometry_msgs::Point)
    px4_pose.pose.position.x = corrected_position.getX();
    px4_pose.pose.position.y = corrected_position.getY();
    px4_pose.pose.position.z = corrected_position.getZ();
    
    // 填充修正后的姿态
    px4_pose.pose.orientation = tf2::toMsg(corrected_quaternion);

    // 7. 发布修正后的位姿
    px4_pub.publish(px4_pose);
}

int main(int argc, char **argv) {
    ros::init(argc, argv, "vins_to_mavros");
    ros::NodeHandle nh;

    px4_pub = nh.advertise<geometry_msgs::PoseStamped>("/mavros/vision_pose/pose", 1);
    ros::Subscriber px4_sub = nh.subscribe<nav_msgs::Odometry>("/Odometry", 1, poseCb);

    ros::spin();

    return 0;
}
