#include "ReviewQueue.h"
#include <iostream>
using namespace std;

ReviewQueue::ReviewQueue() : frontPtr(nullptr), rearPtr(nullptr), count(0) {}

void ReviewQueue::enqueue(int taskId){
    QNode *n = new QNode;
    n->taskId = taskId;
    n->next = nullptr;

    if(rearPtr == nullptr) {
        frontPtr = rearPtr = n;
    } else {
        rearPtr->next = n;
        rearPtr = n;
    }
    count++;
}

bool ReviewQueue::dequeue(int& taskId){
    if(frontPtr == nullptr) return false;

    QNode *temp = frontPtr;
    taskId = temp->taskId;
    frontPtr = frontPtr->next;

    if(frontPtr == nullptr) rearPtr = nullptr;

    delete temp;
    count--;
    return true;
}

ReviewQueue::~ReviewQueue() {
    int dummy;
    while(dequeue(dummy)) {}
}

bool ReviewQueue::front(int& taskId) const {
    if(frontPtr == nullptr) return false;
    taskId = frontPtr->taskId;
    return true;
}

bool ReviewQueue::isEmpty() const{
    return count == 0;
}

int ReviewQueue::size() const {
    return count;
}

bool ReviewQueue::contains(int taskId) const{
    for (QNode *p = frontPtr; p != nullptr; p = p->next){
        if(p->taskId == taskId) return true;
    }
    return false;
}

bool ReviewQueue:: removeById(int taskId) {
    QNode *prev = nullptr;
    QNode *cur = frontPtr;

    while(cur != nullptr && cur->taskId != taskId) {
        prev = cur;
        cur = cur->next;
    }

    if (cur == nullptr) return false;

    if(prev == nullptr) frontPtr = cur->next;
    else prev->next = cur->next;

    if(cur == rearPtr) rearPtr = prev;

    delete cur;
    count--;
    return true;
}

QNode* ReviewQueue::getFront() const {
    return frontPtr;
}

void ReviewQueue::display() const {
    if(frontPtr == nullptr) {
        cout << "Queue is Empty." << endl;
        return;
    }
    cout << "Front -> ";
    for (QNode *p = frontPtr; p != nullptr; p = p->next) {
        cout << p->taskId;
        if(p->next != nullptr) cout << " -> ";
    }
    cout << " <- Rear (size " << count << ")" << endl;
}