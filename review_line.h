#ifndef REVIEW_LINE_H
#define REVIEW_LINE_H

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

#endif