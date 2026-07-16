#include "OutputHandler.h"
#include <iostream>
#include <rtc/rtc.hpp> // libdatachannel 연동 확인용 헤더

bool OutputHandler::initialize(const std::string& peer_ip, int port) {
    std::cout << "[OutputHandler] Initializing WebRTC handler..." << std::endl;
    
    // libdatachannel 초기화 로거 테스트
    rtc::InitLogger(rtc::LogLevel::Info);
    
    std::cout << "[OutputHandler] Target Peer IP: " << peer_ip << ", Port: " << port << std::endl;
    return true;
}

void OutputHandler::send_frame() {
    // Frame transmission placeholder
}
