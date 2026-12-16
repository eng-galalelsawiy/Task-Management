#ifndef TASK_H
#define TASK_H

#include <string>

struct Task {
    int id = 0;
    std::string title;
    std::string status = "Todo"; // Todo, In Review, Approved, Rejected
};

struct TaskNode {
    Task data;
    TaskNode* next = nullptr;
};

#endif