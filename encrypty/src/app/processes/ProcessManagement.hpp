#pragma once
#include <queue>
#include <memory>
#include <iostream>
#include "Task.hpp"

class ProcessManagement {
private:
    // Queue to store pending tasks
    std::queue<std::unique_ptr<Task> > taskQueue;

public:
    ProcessManagement() = default;

    // Add a new task to the queue
    void submitToQueue(std::unique_ptr<Task> task) {
        taskQueue.push(std::move(task));
    }

    // Execute all queued tasks
    void executeTasks() {
        while (!taskQueue.empty()) {
            std::unique_ptr<Task> currentTask = std::move(taskQueue.front());
            taskQueue.pop();

            if (currentTask) {
                currentTask->execute();  // call Task::execute()
            }
        }
    }
};
