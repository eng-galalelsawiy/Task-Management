#ifndef UNDO_LOG_H
#define UNDO_LOG_H

#include "task.h"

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

#endif