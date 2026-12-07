#ifndef TASKS_H
#define TASKS_H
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

// Undo stack (one snapshot per change)
class UndoLog {
public:
    void remember(const Task& t);
    bool recall(Task& out);
    ~UndoLog();

private:
    struct Frame {
        Task snapshot;
        Frame* below;
    };
    Frame* top_ = nullptr;
};

// FIFO queue of ids waiting for review
class ReviewLine {
public:
    void enqueue(int id);
    bool dequeue(int& out);
    bool contains(int id) const;
    void display() const;
    ~ReviewLine();

private:
    struct QNode {
        int id;
        QNode* next;
    };
    QNode* first_ = nullptr;
    QNode* last_ = nullptr;
};

// Everything the menu needs, in one place
class Workspace {
public:
    void createTask(const std::string& title);
    void showAll() const;
    void showOne(int id) const;
    void modifyTask(int id, const std::string& title, const std::string& status);
    void undo();
    void queueForReview(int id);
    void processNextReview(bool approve);
    void showReviewQueue() const;
    void deleteTask(int id);

private:
    TaskChain chain_;
    TaskIndex index_;
    UndoLog undo_;
    ReviewLine reviewLine_;
    int counter_ = 1;
};

#endif