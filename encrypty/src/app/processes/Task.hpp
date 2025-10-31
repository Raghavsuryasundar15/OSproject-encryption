#pragma once
#include <fstream>
#include <string>
#include <iostream>
#include <sstream>
#include <utility>

// Enum to specify action type
enum class Action {
    ENCRYPT,
    DECRYPT
};

struct Task {
    std::fstream f_stream;
    Action action;
    std::string filePath;

    // Constructor (accepts movable fstream)
    Task(std::fstream&& stream, Action act, std::string filePath)
        : f_stream(std::move(stream)), action(act), filePath(std::move(filePath)) {}

    // Delete copy constructor/assignment (fstream can't be copied)
    Task(const Task&) = delete;
    Task& operator=(const Task&) = delete;

    // Allow move constructor/assignment
    Task(Task&&) noexcept = default;
    Task& operator=(Task&&) noexcept = default;

    // Execute dummy encryption/decryption
    void execute() {
        if (!f_stream.is_open()) {
            std::cerr << "Error: Cannot open file " << filePath << std::endl;
            return;
        }

        std::cout << (action == Action::ENCRYPT ? "Encrypting " : "Decrypting ")
                  << filePath << std::endl;
    }

    // Helper function
    std::string toString() const {
        std::ostringstream oss;
        oss << filePath << " : "
            << (action == Action::ENCRYPT ? "ENCRYPT" : "DECRYPT");
        return oss.str();
    }
};
