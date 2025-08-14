// tacviewTCPtest.cpp: 定义应用程序的入口点。
//

#include "tacviewTCPtest.h"
#include "tacview_tcp_sender.h"
#include <iostream>
#include <thread>
#include <chrono>
#include <random>

using namespace std;

int main()
{
    cout << "=== Tacview TCP 测试程序 ===" << endl;

    // 创建TCP发送器对象
    TacviewTCPSender sender;

    // 初始化飞机信息并连接到Tacview服务器
    cout << "正在初始化飞机并启动TCP服务器..." << endl;
    cout << "等待Tacview客户端连接到端口5555..." << endl;
    if (!sender.initializeAircraft("F16", "A0100", "Red", "127.0.0.1", 5555)) {
        cerr << "初始化失败，程序退出" << endl;
        return -1;
    }

    cout << "Tacview客户端连接成功！开始发送遥测数据..." << endl;
    cout << "按Ctrl+C停止程序" << endl;

    // 随机数生成器
    random_device rd;
    mt19937 gen(rd());
    uniform_real_distribution<double> latDist(25.0, 26.0);      // 纬度范围
    uniform_real_distribution<double> lonDist(123.0, 124.0);    // 经度范围
    uniform_real_distribution<double> altDist(5000.0, 6000.0);  // 高度范围
    uniform_real_distribution<double> rollDist(-10.0, 10.0);    // 滚转角范围
    uniform_real_distribution<double> pitchDist(-5.0, 5.0);     // 俯仰角范围
    uniform_real_distribution<double> yawDist(0.0, 360.0);      // 偏航角范围

    // 初始位置和姿态
    double currentLat = 25.5;
    double currentLon = 123.4;
    double currentAlt = 5006.26;
    double currentRoll = 0.0;
    double currentPitch = -0.3;
    double currentYaw = 360.0;

    try {
        // 主循环：持续发送遥测数据
        while (sender.isConnected()) {
            // 开始新的数据帧
            sender.startNewFrame();

            // 模拟飞机运动：在当前位置基础上添加随机变化
            currentLat += uniform_real_distribution<double>(-0.01, 0.01)(gen);
            currentLon += uniform_real_distribution<double>(-0.01, 0.01)(gen);
            currentAlt += uniform_real_distribution<double>(-50.0, 50.0)(gen);
            currentRoll += uniform_real_distribution<double>(-5.0, 5.0)(gen);
            currentPitch += uniform_real_distribution<double>(-5.0, 5.0)(gen);
            currentYaw += uniform_real_distribution<double>(-30.0, 30.0)(gen);

            // 确保角度在合理范围内
            if (currentYaw < 0) currentYaw += 360.0;
            if (currentYaw >= 360.0) currentYaw -= 360.0;

            // 设置飞机位置
            sender.setLongitude(currentLon);
            sender.setLatitude(currentLat);
            sender.setAltitude(currentAlt);

            // 设置飞机姿态
            sender.setRoll(currentRoll);
            sender.setPitch(currentPitch);
            sender.setYaw(currentYaw);

            // 完成并发送当前帧
            if (!sender.finishFrameAndSend()) {
                cerr << "发送数据失败，程序退出" << endl;
                break;
            }

            // 等待1秒后发送下一帧
            this_thread::sleep_for(chrono::seconds(1));
        }
    }
    catch (const exception& e) {
        cerr << "程序异常: " << e.what() << endl;
    }

    cout << "程序结束" << endl;
    return 0;
}
