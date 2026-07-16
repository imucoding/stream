#include "InputHandler.h"
#include <iostream>

bool InputHandler::initialize(const std::string& input_source) {
    std::cout << "[InputHandler] Initializing source: " << input_source << std::endl;
    return true;
}

void InputHandler::start() {
    std::cout << "[InputHandler] Starting capture..." << std::endl;
}

void InputHandler::stop() {
    std::cout << "[InputHandler] Stopping capture..." << std::endl;
}
