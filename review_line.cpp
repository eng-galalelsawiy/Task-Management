#include "review_line.h"
#include <iostream>

using std::cout;

void ReviewLine::enqueue(int id) {
    auto* n = new QNode{id, nullptr};
    if (!last_) {
        first_ = last_ = n;
    } else {
        last_->next = n;
        last_ = n;
    }
}

bool ReviewLine::dequeue(int& out) {
    if (!first_) return false;

    out = first_->id;
    QNode* dead = first_;
    first_ = first_->next;
    if (!first_) last_ = nullptr;
    delete dead;
    return true;
}

bool ReviewLine::contains(int id) const {
    for (auto* p = first_; p; p = p->next)
        if (p->id == id) return true;
    return false;
}

void ReviewLine::display() const {
    if (!first_) {
        cout << "  (review line is empty)\n";
        return;
    }

    int pos = 1;
    for (auto* p = first_; p; p = p->next)
        cout << "  " << pos++ << ") task #" << p->id << "\n";
}

ReviewLine::~ReviewLine() {
    while (first_) {
        QNode* dead = first_;
        first_ = first_->next;
        delete dead;
    }
}