#include <ros/ros.h>
#include "DataHandle.h"

int main(int argc, char ** argv){
    ros::init("data_process");
    ros::NodeHandle nh;
    DataHandle dataHandle(nh);

    ros::Rate lp(10);

    while ( ros::ok()){
        ros::spinOnce();

        dataHandle.run()

        lp.sleep();
    }
}