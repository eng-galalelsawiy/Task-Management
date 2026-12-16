#include "task_chain.h"
#include <iostream>

using std::cout;

TaskNode* TaskChain::pushBack(const Task& t) {
    auto* n = new TaskNode{t, nullptr};
    if (!head_) {
        head_ = tail_ = n;
    } else {
        tail_->next = n;
        tail_ = n;
    }
    return n;
}

bool TaskChain::erase(int id) {
    TaskNode* prev = nullptr;
    TaskNode* cur = head_;

    while (cur && cur->data.id != id) {
        prev = cur;
        cur = cur->next;
    }
    if (!cur) return false;

    if (prev) prev->next = cur->next;
    else      head_ = cur->next;

    if (cur == tail_) tail_ = prev;

    delete cur;
    return true;
}

void TaskChain::printAll() const {
    if (!head_) {
        cout << "  (no tasks yet)\n";
        return;
    }

    for (auto* p = head_; p; p = p->next) {
        cout << "  #" << p->data.id << "  " << p->data.title
             << "  [" << p->data.status << "]\n";
    }
}

TaskChain::~TaskChain() {
    while (head_) {
        TaskNode* nxt = head_->next;
        delete head_;
        head_ = nxt;
    }
}