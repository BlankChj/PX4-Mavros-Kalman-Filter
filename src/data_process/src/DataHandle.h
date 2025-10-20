#include <ros/ros.h>
#include <kalman_filter/Vector3Stamped.h>
#include <offboard_control/PosVelAcc.h>
#include <message_filters/subscriber.h>
#include <message_filters/synchronizer.h>
#include <message_filters/sync_policies/approximate_time.h>
#include <geometry_msgs/PoseStamped.h>

class DataHandle{
    private:
        ros::NodeHandle _nh;

        message_filters::Subscriber<geometry_msgs::PoseStamped> _stateSub;
        message_filters::Subscriber<kalman_filter::Vector3Stamped>  _estSub;
        message_filters::Subscriber<offboard_control::PosVelAcc>  _sensorSub;

        typedef message_filters::sync_policies::ApproximateTime<
            geometry_msgs::PoseStamped,
            kalman_filter::Vector3Stamped,
            offboard_control::PosVelAcc> SyncPolicy;
        typedef message_filters::Synchronizer<SyncPolicy> Sync;
        boost::shared_ptr<Sync> _sync;

        ros::Publisher _errorEstPub;
        ros::Publisher _errorSensorPub;

        // abs is used to calculate error |x - xhat|
        kalman_filter::Vector3Stamped _errorEst;
        kalman_filter::Vector3Stamped _errorSensor;

        // geometry_msgs::PoseStamped _pos;
        // offboard_control::PosVelAcc _sensor;
        kalman_filter::Vector3Stamped _pos;
        kalman_filter::Vector3Stamped _sensor;
        kalman_filter::Vector3Stamped _est;

    public:
        DataHandle(ros::NodeHandle nh);

        void calError();
        void synCallback(const geometry_msgs::PoseStampedConstPtr &statemsg,
        const kalman_filter::Vector3StampedConstPtr &estmsg,
        const offboard_control::PosVelAccConstPtr &sensormsg);

        void run();
};