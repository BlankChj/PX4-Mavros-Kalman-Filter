#include "DataHandle.h"

DataHandle::DataHandle(ros::NodeHandle nh):
    _nh(nh),
    _stateSub(nh,"/mavros/local_position/pose",1),
    _estSub(nh,"/leader/filter_pos",1),
    _sensorSub(nh,"/leader/information",1),

    _errorEstPub(nh.advertise<kalman_filter::Vector3Stamped>("/errorEst",1)),
    _errorSensorPub(nh.advertise<kalman_filter::Vector3Stamped>("/errorSensor",1))
{
    _sync.reset(new Sync(SyncPolicy(10), _stateSub, _estSub, _sensorSub));
    _sync->registerCallback(boost::bind(&DataHandle::synCallback, this, _1, _2,_3));
}

void DataHandle::synCallback(const geometry_msgs::PoseStampedConstPtr &statemsg,
        const kalman_filter::Vector3StampedConstPtr &estmsg,
        const offboard_control::PosVelAccConstPtr &sensormsg){
    double time = estmsg->time;

    _pos.x = statemsg->pose.position.x;
    _pos.y = statemsg->pose.position.y;
    _pos.z = statemsg->pose.position.z;
    _pos.time = time;

    _sensor.x = sensormsg->x_pos;
    _sensor.y = sensormsg->y_pos;
    _sensor.z = sensormsg->z_pos;
    _sensor.time = time;

    _est = *estmsg;
}

void DataHandle::run(){
    
    _errorEst.time = _pos.time;
    _errorSensor.time = _pos.time;

    _errorEst.x = _pos.x - _est.x;
    _errorEst.y = _pos.y - _est.y;
    _errorEst.z = _pos.z - _est.z;

    _errorSensor.x = _pos.x - _sensor.x;
    _errorSensor.y = _pos.y - _sensor.y;
    _errorSensor.z = _pos.z - _sensor.z;

    _errorEstPub.publish(_errorEst);
    _errorSensorPub.publish(_errorSensor);
}
