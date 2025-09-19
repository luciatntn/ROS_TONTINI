#include "ros/ros.h"
#include "turtlesim/Pose.h"
#include "geometry_msgs/Twist.h"
#include "turtlesim/Spawn.h"
#include "turtlesim/Kill.h"
#include "turtlesim/TeleportAbsolute.h"
#include "assignement_rt/custom.h"
#include <iostream>
using namespace std;

ros::Publisher pub;
ros::Publisher pub2;
ros::Publisher pub3;

turtlesim::Pose dove_t2; // per la posa di turtle2

void turtleCallback(const turtlesim::Pose::ConstPtr& msg)
{
    dove_t2 = *msg;

    assignement_rt::custom custom_msg;
    custom_msg.name = "turtle2";
    custom_msg.vel_x = msg->x;
    custom_msg.vel_z = msg->y;
    custom_msg.theta = msg->theta;

    pub3.publish(custom_msg);
}

int main(int argc, char **argv)
{
    ros::init(argc, argv, "turtlebot_assignment1");
    ros::NodeHandle nh;

    // Spawna turtle2
    ros::ServiceClient client1 = nh.serviceClient<turtlesim::Spawn>("/spawn");
    turtlesim::Spawn srv1;
    srv1.request.x = 1.0;
    srv1.request.y = 5.0;
    srv1.request.theta = 0.0;
    srv1.request.name = "turtle2";
    client1.call(srv1);

    // Publisher
    pub  = nh.advertise<geometry_msgs::Twist>("turtle1/cmd_vel", 10);
    pub2 = nh.advertise<geometry_msgs::Twist>("turtle2/cmd_vel", 10);
    pub3 = nh.advertise<assignement_rt::custom>("custom_topic", 10);

    // Subscriber
    ros::Subscriber sub = nh.subscribe("turtle2/pose", 10, turtleCallback);

    ros::Rate rate(10);

    while (ros::ok()) {
        string quale_turtle;
        float vel_lin, vel_ang;

        cout << "Quale vuoi controllare (1 o 2)? ";
        cin >> quale_turtle;

        cout << "Inserisci velocita' lineare (x): ";
        cin >> vel_lin;

        cout << "Inserisci velocita' angolare (z): ";
        cin >> vel_ang;

        geometry_msgs::Twist cmd_vel;
        cmd_vel.linear.x  = vel_lin;
        cmd_vel.angular.z = vel_ang;

        // Muove la turtle per 1 secondo (10 cicli a 10 Hz)
        for (int i = 0; i < 10; i++) {
            if (quale_turtle == "1") {
                pub.publish(cmd_vel);
            } else if (quale_turtle == "2") {
                pub2.publish(cmd_vel);
            } else {
                cout << "Non esiste: nomi validi -> 1 o 2" << endl;
                break;
            }
            ros::spinOnce();
            rate.sleep();
        }

        // Ferma la turtle
        cmd_vel.linear.x  = 0;
        cmd_vel.angular.z = 0;
        
        cout << "Posizione attuale di turtle2 -> "
	     << "x: " << dove_t2.x
	     << "  y: " << dove_t2.y
	     << "  theta: " << dove_t2.theta
	     << endl;

        if (quale_turtle == "1") {
            pub.publish(cmd_vel);
        } else if (quale_turtle == "2") {
            pub2.publish(cmd_vel);
        }
    }

    return 0;
}

