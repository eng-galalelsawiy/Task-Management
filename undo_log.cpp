#include "undo_log.h"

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