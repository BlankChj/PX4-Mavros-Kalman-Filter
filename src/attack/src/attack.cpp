#include "Attack.h"
#include <ros/ros.h>
#include "termios.h"
#include "unistd.h"
#include <iostream>
#include <thread>

std::atomic<char> key(0);
std::atomic<double> valuekey(0);
std::atomic<bool> running(true);

void SetNonBlockingInput(){
    struct termios ttystate;
    tcgetattr(STDIN_FILENO,&ttystate);
    // ttystate.c_lflag &= ~(ICANON | ECHO);
    // ttystate.c_lflag &= ~(ICANON);
    ttystate.c_lflag &= ~(ECHO);
    // ttystate.c_cc[VMIN] = 1;
    // ttystate.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO,TCSANOW,&ttystate);
}

void RestoreInput(){
    struct termios ttystate;
    tcgetattr(STDIN_FILENO,&ttystate);
    ttystate.c_lflag |= (ICANON | ECHO);
    tcsetattr(STDIN_FILENO,TCSANOW,&ttystate);
}

void printInfo(){
    std::cout << "================ Attack Menu ================" << std::endl;
    std::cout << "Press '1' to launch DoS Attack" << std::endl;
    std::cout << "Press '2' to launch FDI Attack" << std::endl;
    std::cout << "Press '3' to launch Replay Attack" << std::endl;
    std::cout << "Press any other keyboard to publish normal data" << std::endl;
    std::cout << "Press 'q' to quit" << std::endl;
    std::cout << "=============================================" << std::endl << std::endl;
}

void NonBlockingInput(){
    SetNonBlockingInput();
    
    char ch;
    double value;
    while (running){
        printInfo();
        std::cin >> ch;
        if (ch != EOF){
            std::cout << "Key pressed: " << ch << std::endl;
            switch (ch){
                case '1':
                    std::cout << "Plese Set DOS Attack Value (0.0-1.0): " << std::endl;
                    std::cin >> value;
                    std::cout << "DOS Value set to: " << value << std::endl;
                    key = ch;
                    valuekey = value;
                    std::cout << "Executing DoS Attack" << std::endl<< std::endl;
                    break;
                case '2':
                    std::cout << "Plese Set FDI Attack Value (0.0-1.0): " << std::endl;
                    std::cin >> value;
                    std::cout << "FDI Value set to: " << value << std::endl;
                    key = ch;
                    valuekey = value;
                    std::cout << "Executing FDI Attack" << std::endl<< std::endl;
                    break;
                case '3':
                    key = ch;
                    valuekey = 0;
                    std::cout << "Executing Replay Attack" << std::endl<< std::endl;
                    break;
                case 'q':
                    key = ch;
                    valuekey = 0;
                    std::cout << "Quitting..." << std::endl<< std::endl;
                    break;
                default :
                    key = ch;
                    valuekey = 0;
                    std::cout << "No Attack" << std::endl<< std::endl;
                    break;
            }
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    }
}

int main(int argc,char ** argv){
    ros::init(argc,argv,"attack_node");
    ros::NodeHandle nh;

    Attack attack(nh);

    std::thread inputThread(NonBlockingInput);

    ros::Rate loop_rate(10);

    while (ros::ok()){
        ros::spinOnce();

        switch (key){
        case '1':
            attack.setDosValue(static_cast<double>(valuekey));
            attack.dosAttack();
            break;
        case '2':
            attack.setFdiValue(static_cast<double>(valuekey));
            attack.fdiAttack();
            break;
        case '3':
            attack.replayAttack();
            break;
        case 'q':
            running = false;
            ros::shutdown();
            break;
        default:
            attack.noAttack();
            break;
        }
        loop_rate.sleep();
    }
       
    
    running = false;
    inputThread.join();
    RestoreInput();

    return 0;
}
