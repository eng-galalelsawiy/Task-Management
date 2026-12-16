#ifndef TASK_INDEX_H
#define TASK_INDEX_H

#include "task.h"

// BST used for fast id lookups
struct IndexNode {
    int id;
    TaskNode* taskPtr;
    IndexNode* left = nullptr;
    IndexNode* right = nullptr;
};

class TaskIndex {
public:
    void add(int id, TaskNode* ptr);
    void drop(int id);
    TaskNode* find(int id) const;
    ~TaskIndex();

private:
    IndexNode* root_ = nullptr;

    static IndexNode* insertAt(IndexNode* n, int id, TaskNode* ptr);
    static IndexNode* leftmost(IndexNode* n);
    static IndexNode* removeAt(IndexNode* n, int id);
    static void destroy(IndexNode* n);
};

#endif