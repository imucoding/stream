#pragma once

#include <string>

class OutputHandler {
public:
    OutputHandler() = default;
    ~OutputHandler() = default;

    bool initialize(const std::string& peer_ip, int port);
    void send_frame();
};
