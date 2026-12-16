#include "task_index.h"

IndexNode* TaskIndex::insertAt(IndexNode* n, int id, TaskNode* ptr) {
    if (!n) return new IndexNode{id, ptr};

    if (id < n->id)
        n->left = insertAt(n->left, id, ptr);
    else if (id > n->id)
        n->right = insertAt(n->right, id, ptr);
    // dup ids can't happen (counter is monotonic), so ignore

    return n;
}

IndexNode* TaskIndex::leftmost(IndexNode* n) {
    while (n && n->left) n = n->left;
    return n;
}

IndexNode* TaskIndex::removeAt(IndexNode* n, int id) {
    if (!n) return nullptr;

    if (id < n->id) {
        n->left = removeAt(n->left, id);
        return n;
    }
    if (id > n->id) {
        n->right = removeAt(n->right, id);
        return n;
    }

    // found it
    if (!n->left) {
        IndexNode* r = n->right;
        delete n;
        return r;
    }
    if (!n->right) {
        IndexNode* l = n->left;
        delete n;
        return l;
    }

    // two children, replace with successor
    IndexNode* s = leftmost(n->right);
    n->id = s->id;
    n->taskPtr = s->taskPtr;
    n->right = removeAt(n->right, s->id);
    return n;
}

void TaskIndex::destroy(IndexNode* n) {
    if (!n) return;
    destroy(n->left);
    destroy(n->right);
    delete n;
}

void TaskIndex::add(int id, TaskNode* ptr) {
    root_ = insertAt(root_, id, ptr);
}

void TaskIndex::drop(int id) {
    root_ = removeAt(root_, id);
}

TaskNode* TaskIndex::find(int id) const {
    IndexNode* cur = root_;
    while (cur) {
        if (id == cur->id) return cur->taskPtr;
        cur = (id < cur->id) ? cur->left : cur->right;
    }
    return nullptr;
}

TaskIndex::~TaskIndex() {
    destroy(root_);
}