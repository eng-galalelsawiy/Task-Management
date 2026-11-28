#ifndef REVIEWQUEUE_H
#define REVIEWQUEUE_H

struct QNode{
    int taskId;
    QNode* next;
};

class ReviewQueue {
    private:
    QNode* frontPtr;
    QNode* rearPtr;
    int count;

    public:
        ReviewQueue();
        ~ReviewQueue();
        void enqueue(int taskId);
        bool dequeue(int &taskId);
        bool front(int &taskId) const;
        bool isEmpty() const;
        int size() const;
        bool contains(int taskId) const;
        bool removeById(int taskId);
        QNode *getFront() const;
        void display() const;
};
#endif