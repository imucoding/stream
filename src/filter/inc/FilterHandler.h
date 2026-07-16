#pragma once

class FilterHandler {
public:
    FilterHandler() = default;
    ~FilterHandler() = default;

    bool initialize();
    void apply_filter();
};
