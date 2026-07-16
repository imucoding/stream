#pragma once

class DecodeHandler {
public:
    DecodeHandler() = default;
    ~DecodeHandler() = default;

    bool initialize();
    void decode_packet();
};
