#ifndef TASK_CHAIN_H
#define TASK_CHAIN_H

#include "task.h"

// Tasks in the order they were created
class TaskChain {
public:
    TaskNode* pushBack(const Task& t);
    bool erase(int id);
    void printAll() const;
    ~TaskChain();

private:
    TaskNode* head_ = nullptr;
    TaskNode* tail_ = nullptr;
};

#endif