#ifndef WORKSPACE_H
#define WORKSPACE_H

#include <string>

#include "task.h"
#include "task_chain.h"
#include "task_index.h"
#include "undo_log.h"
#include "review_line.h"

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