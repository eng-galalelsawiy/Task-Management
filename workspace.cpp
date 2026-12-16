#include "workspace.h"
#include <iostream>

using std::cout;
using std::string;

void Workspace::createTask(const string& title) {
    Task t;
    t.id = counter_++;
    t.title = title;
    t.status = "Todo";

    TaskNode* node = chain_.pushBack(t);
    index_.add(t.id, node);

    cout << "Created task #" << t.id << "\n";
}

void Workspace::showAll() const {
    chain_.printAll();
}

void Workspace::showOne(int id) const {
    TaskNode* n = index_.find(id);
    if (!n) {
        cout << "Task #" << id << " not found.\n";
        return;
    }

    cout << "  #" << n->data.id << "  " << n->data.title
         << "  [" << n->data.status << "]\n";
}

void Workspace::modifyTask(int id, const string& title, const string& status) {
    TaskNode* n = index_.find(id);
    if (!n) {
        cout << "Task #" << id << " not found.\n";
        return;
    }

    undo_.remember(n->data);

    if (!title.empty())  n->data.title  = title;
    if (!status.empty()) n->data.status = status;

    cout << "Task #" << id << " was updated.\n";
}

void Workspace::undo() {
    Task old;
    while (undo_.recall(old)) {
        TaskNode* n = index_.find(old.id);
        if (!n) continue; // task got deleted in the meantime, skip

        n->data = old;
        cout << "Reverted changes to task #" << old.id << ".\n";
        return;
    }

    cout << "Nothing to undo right now.\n";
}

void Workspace::queueForReview(int id) {
    TaskNode* n = index_.find(id);
    if (!n) {
        cout << "Task #" << id << " not found.\n";
        return;
    }

    if (reviewLine_.contains(id)) {
        cout << "Task #" << id << " is already queued for review.\n";
        return;
    }

    undo_.remember(n->data);
    n->data.status = "In Review";
    reviewLine_.enqueue(id);

    cout << "Task #" << id << " added to review queue.\n";
}

void Workspace::processNextReview(bool approve) {
    int id;
    while (reviewLine_.dequeue(id)) {
        TaskNode* n = index_.find(id);
        if (!n) continue; // was deleted before we got to it

        n->data.status = approve ? "Approved" : "Rejected";
        cout << "Task #" << id << " marked " << n->data.status << ".\n";
        return;
    }

    cout << "The review queue is empty.\n";
}

void Workspace::showReviewQueue() const {
    reviewLine_.display();
}

void Workspace::deleteTask(int id) {
    if (!index_.find(id)) {
        cout << "Task #" << id << " not found.\n";
        return;
    }

    index_.drop(id);
    chain_.erase(id);

    cout << "Task #" << id << " deleted.\n";
}