#include "ros/ros.h"
#include <offboard_control/PosVelAcc.h>
#include "armadillo"


class Attack{
    private:
        ros::NodeHandle _nh;
        ros::Subscriber _leaderSub;
        ros::Publisher _attackPub;
        offboard_control::PosVelAcc _attackMsg;

        int _maxStoreNum;
        std::vector<offboard_control::PosVelAcc> _storedMsgs;

        double _dosValue;
        double _fdiValue;
        
        static double _timeNow;
    public:
        Attack(ros::NodeHandle & nh);
        void leaderCallback(const offboard_control::PosVelAcc::ConstPtr& msg);
        void dosAttack();
        void fdiAttack();
        void replayAttack();
        void noAttack();
        
        void setDosValue(double val){ _dosValue = val;}
        void setFdiValue(double val){ _fdiValue = val;}
};