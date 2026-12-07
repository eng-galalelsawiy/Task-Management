#include "tasks.h"
#include <iostream>

using std::cout;
using std::string;

// TaskChain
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

// ----------------------------------------------------------------
// TaskIndex
// ----------------------------------------------------------------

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

// ----------------------------------------------------------------
// UndoLog
// ----------------------------------------------------------------

void UndoLog::remember(const Task& t) {
    top_ = new Frame{t, top_};
}

bool UndoLog::recall(Task& out) {
    if (!top_) return false;

    out = top_->snapshot;
    Frame* dead = top_;
    top_ = top_->below;
    delete dead;
    return true;
}

UndoLog::~UndoLog() {
    while (top_) {
        Frame* dead = top_;
        top_ = top_->below;
        delete dead;
    }
}

// ----------------------------------------------------------------
// ReviewLine
// ----------------------------------------------------------------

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

// ----------------------------------------------------------------
// Workspace
// ----------------------------------------------------------------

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