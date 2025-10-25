#include "Attack.h"
#include <random>
#include <offboard_control/PosVelAcc.h>
#include <thread>
#include "unistd.h"

double randomDouble(double min, double max) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> dis(min, max);
    return dis(gen);
}

Attack::Attack(ros::NodeHandle & nh):
    _nh(nh),
    _leaderSub(_nh.subscribe("/leader/sensor",10,&Attack::leaderCallback,this)),
    _attackPub(_nh.advertise<offboard_control::PosVelAcc>("/leader/information",10)),
    _maxStoreNum(100)
{
    ROS_INFO("Attack node initialized");
}

void Attack::leaderCallback(const offboard_control::PosVelAcc::ConstPtr& msg){
    _attackMsg = *msg;

    int size = _storedMsgs.size();
    if (size < _maxStoreNum){
        _storedMsgs.push_back(*msg);
    } else {
        _storedMsgs.erase(_storedMsgs.begin());
        _storedMsgs.push_back(*msg);
    }
}

void Attack::dosAttack(){
    double dosMax = 3;
    static double timeNow = ros::Time::now().toSec();
    static double timeLast = 0;
    static double x_pos;
    static double y_pos;
    static double z_pos;
    static double x_vel;
    static double y_vel;
    static double z_vel;
    timeNow = ros::Time::now().toSec();
    if (timeNow - timeLast > dosMax * _dosValue ){
        x_pos = _attackMsg.x_pos;
        y_pos = _attackMsg.y_pos;
        z_pos = _attackMsg.z_pos;
        x_vel = _attackMsg.x_vel;
        y_vel = _attackMsg.y_vel;
        z_vel = _attackMsg.z_vel;
        timeLast = timeNow;
    } else {
        _attackMsg.x_pos = x_pos;
        _attackMsg.y_pos = y_pos;
        _attackMsg.z_pos = z_pos;
        _attackMsg.x_vel = x_vel;
        _attackMsg.y_vel = y_vel;
        _attackMsg.z_vel = z_vel;
    }
    _attackPub.publish(_attackMsg);

    // // static int count = 0;
    // double dosMax = 3000;
    // std::this_thread::sleep_for(std::chrono::duration<double>(3000 * _dosValue / 1000.0));
    // _attackPub.publish(_attackMsg);
    
    // count++;
}

void Attack::fdiAttack(){
    // false data injection attack

    _attackMsg.x_pos += randomDouble(-_fdiValue * _attackMsg.x_pos ,_fdiValue * _attackMsg.x_pos);
    _attackMsg.y_pos += randomDouble(-_fdiValue * _attackMsg.y_pos ,_fdiValue * _attackMsg.y_pos);
    _attackMsg.z_pos += randomDouble(-_fdiValue * _attackMsg.z_pos ,_fdiValue * _attackMsg.z_pos);
    _attackMsg.x_vel += randomDouble(-_fdiValue * _attackMsg.x_vel ,_fdiValue * _attackMsg.x_vel);
    _attackMsg.y_vel += randomDouble(-_fdiValue * _attackMsg.y_vel ,_fdiValue * _attackMsg.y_vel);
    _attackMsg.z_vel += randomDouble(-_fdiValue * _attackMsg.z_vel ,_fdiValue * _attackMsg.z_vel);

    _attackPub.publish(_attackMsg);
}

void Attack::replayAttack(){
    // replay attack
    offboard_control::PosVelAcc replayMsg;
    replayMsg = *_storedMsgs.begin();
    _attackMsg.x_pos = replayMsg.x_pos;
    _attackMsg.y_pos = replayMsg.y_pos;
    _attackMsg.z_pos = replayMsg.z_pos;
    _attackMsg.x_vel = replayMsg.x_vel;
    _attackMsg.y_vel = replayMsg.y_vel;
    _attackMsg.z_vel = replayMsg.z_vel;
    _attackPub.publish(replayMsg);
}

void Attack::noAttack(){
    _attackPub.publish(_attackMsg);
}