#include <ros/ros.h>
#include <geometry_msgs/PoseStamped.h>
#include <geometry_msgs/TwistStamped.h>
#include <sensor_msgs/Imu.h>
#include <message_filters/subscriber.h>
#include <message_filters/synchronizer.h>
#include <message_filters/sync_policies/approximate_time.h>
#include <offboard_control/PosVelAcc.h>
#include <armadillo>
class SynPosSub
{
private:
    ros::NodeHandle _nh;
    
    // 定义消息过滤器订阅器
    message_filters::Subscriber<geometry_msgs::PoseStamped> _posSub;
    message_filters::Subscriber<geometry_msgs::TwistStamped> _velSub;
    message_filters::Subscriber<sensor_msgs::Imu> _accSub;

    ros::Publisher _mixMsgPub;

    // 定义同步策略
    typedef message_filters::sync_policies::ApproximateTime<
        geometry_msgs::PoseStamped, 
        geometry_msgs::TwistStamped,
        sensor_msgs::Imu> SyncPolicy;
    
    // 定义同步器
    typedef message_filters::Synchronizer<SyncPolicy> Sync;
    boost::shared_ptr<Sync> _sync;

    // measurements noise covariance
    // assume only pos and vel have noise
    arma::mat _yPosR;
    arma::mat _yVelR;

    double _gConst = 9.8;
public:
    SynPosSub(ros::NodeHandle nh) : 
        _nh(nh),
        _posSub(_nh, "/mavros/local_position/pose", 1),
        _velSub(_nh, "/mavros/local_position/velocity_local", 1),
        _accSub(_nh, "/mavros/imu/data_raw", 1),
        _mixMsgPub(_nh.advertise<offboard_control::PosVelAcc>("/leader/information", 10))
    {
        // 初始化同步器，设置队列大小
        _sync.reset(new Sync(SyncPolicy(10), _posSub, _velSub, _accSub));
        
        // 注册回调函数
        _sync->registerCallback(boost::bind(&SynPosSub::syncCallback, this, _1, _2,_3));

        // measurement noise covariance
        arma::vec posRVec = {0.01, 0.01, 0.01};
        arma::vec velRVec = {0.01, 0.01, 0.01};
        _yPosR = diagmat(posRVec);
        _yVelR = diagmat(velRVec);

        ROS_INFO("Synchronized subscriber initialized");
    }
    double generateGaussianNoise(double mean = 0.0, double dev = 1.0) {
        // 生成标准正态分布 N(0,1)
        double noise = arma::randn();

        // 调整均值和标准差
        noise = mean + std::sqrt(dev) * noise;

        return noise;
    }
    // 同步回调函数
    void syncCallback(const geometry_msgs::PoseStampedConstPtr& posMsg,
                     const geometry_msgs::TwistStampedConstPtr& velMsg
                    , const sensor_msgs::ImuConstPtr& imuMsg)
    {
        geometry_msgs::PoseStamped pos = *posMsg;
        geometry_msgs::TwistStamped vel = *velMsg;
        sensor_msgs::Imu imu = *imuMsg;

        offboard_control::PosVelAcc mixMsg;

        mixMsg.timestamp = pos.header.stamp.toSec();
        mixMsg.x_pos = pos.pose.position.x + generateGaussianNoise(0.0, _yPosR(0,0));
        mixMsg.y_pos = pos.pose.position.y + generateGaussianNoise(0.0, _yPosR(1,1));
        mixMsg.z_pos = pos.pose.position.z + generateGaussianNoise(0.0, _yPosR(2,2));

        mixMsg.x_ori = pos.pose.orientation.x;
        mixMsg.y_ori = pos.pose.orientation.y;
        mixMsg.z_ori = pos.pose.orientation.z;
        mixMsg.w_ori = pos.pose.orientation.w;

        mixMsg.x_vel = vel.twist.linear.x + generateGaussianNoise(0.0, _yVelR(0,0));
        mixMsg.y_vel = vel.twist.linear.y + generateGaussianNoise(0.0, _yVelR(1,1));
        mixMsg.z_vel = vel.twist.linear.z + generateGaussianNoise(0.0, _yVelR(2,2));

        mixMsg.x_acc = imu.linear_acceleration.x;
        mixMsg.y_acc = imu.linear_acceleration.y;
        mixMsg.z_acc = imu.linear_acceleration.z -_gConst;

        _mixMsgPub.publish(mixMsg);
    }

};