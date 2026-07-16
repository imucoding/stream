#pragma once

class EncodeHandler {
public:
    EncodeHandler() = default;
    ~EncodeHandler() = default;

    bool initialize();
    void encode_frame();
};
