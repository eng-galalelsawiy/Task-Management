# 46-Management_Workspace

A console-based **Task Management Workspace** written in C++. It lets a user create, view, update, delete and review tasks from a text menu. The project is built to demonstrate four classic data structures — a **linked list**, a **binary search tree**, a **stack** and a **queue** — each implemented by hand (no STL containers) and each solving a real part of the application.

## Team

| Name | ID |
|---|---|
| Mahmoud Waleed Fikry | 200068642 |
| Reem Hani Abdelsaboor | 200065631 |
| Merna Amr Elfiky | 200068567 |
| Jalal Ahmed Jalal | 200072054 |
| Malak Mohamed Mostafa | 200068533 |
| Mariam Safwat Ali | 200068532 |

## Features

- Create tasks (auto-numbered IDs starting at 1, default status `Todo`)
- List all tasks in creation order
- Look up a single task by ID
- Update a task's title and/or status (leave a field empty to keep it)
- Undo the last change
- Send a task to review, then approve or reject the next task in line (FIFO)
- View the review queue
- Delete a task
- Robust input handling: non-numeric input is rejected and re-requested; end-of-input exits cleanly

## Project Structure

```
.
├── main.cpp    # Menu loop and input helpers (readInt, readText)
├── tasks.h     # Task, node types and class declarations
├── tasks.cpp   # Implementation of all data structures and Workspace
└── README.md
```

## Data Structures

| Class | Structure | Role in the app |
|---|---|---|
| `TaskChain` | Singly linked list (head + tail) | Stores tasks in creation order; O(1) append; used for "Show all tasks" |
| `TaskIndex` | Binary search tree (recursive) | Maps task ID → pointer to its `TaskNode` for fast lookup, update and delete |
| `UndoLog` | Stack (linked) | Holds a snapshot (`Task` copy) before each change; `recall` pops the latest |
| `ReviewLine` | Queue (linked, head + tail) | FIFO queue of task IDs waiting for review |
| `Workspace` | Facade | Owns one of each structure and exposes the operations used by the menu |

The list and the BST share the same nodes: the BST stores a `TaskNode*` into the list, so a lookup never copies a task and the data exists in only one place.

## Build and Run

Requires a C++17 compiler (g++, clang++ or MSVC).

```bash
g++ -std=c++17 -Wall -Wextra main.cpp tasks.cpp -o task_workspace
./task_workspace          # on Windows: task_workspace.exe
```

## Usage

```
-- Task Workspace --
1. New task
2. Show all tasks
3. Look up task
4. Update task
5. Undo last change
6. Send to review
7. Review next
8. Show review queue
9. Delete task
0. Quit
```

Example session:

```
> 1
Title: Write report
Created task #1
> 6
Task ID: 1
Task #1 added to review queue.
> 7
Approve? (y/n): y
Task #1 marked Approved.
```

Task statuses: `Todo`, `In Review`, `Approved`, `Rejected` (the update option also accepts any custom text).

## How the Main Operations Work

- **Create** – a `Task` is appended to the list, and its ID plus node pointer is inserted into the BST.
- **Look up / Update** – the BST finds the node by ID; update first pushes a copy of the old task on the undo stack.
- **Undo** – pops snapshots until it finds one whose task still exists, restores it, and stops. If the task was deleted, that snapshot is skipped.
- **Send to review** – rejects unknown or already-queued IDs, snapshots the task, sets it to `In Review` and enqueues the ID.
- **Review next** – dequeues IDs until it finds an existing task (deleted ones are skipped), then sets `Approved` or `Rejected`.
- **Delete** – removes the entry from the BST and the node from the list. Stale IDs left in the undo stack or review queue are skipped safely later.

## Complexity

Let *n* be the number of tasks and *h* the height of the BST.

| Operation | Time |
|---|---|
| Create task | O(h) (BST insert; list append is O(1)) |
| Show all | O(n) |
| Look up by ID | O(h) |
| Update | O(h) |
| Undo | O(1) per snapshot examined, plus O(h) lookup |
| Send to review | O(q + h), q = queue length (the `contains` check scans the queue) |
| Review next | O(1) dequeue + O(h) lookup |
| Delete | O(h) for the BST + O(n) for the list |

## Known Limitations

- IDs are always increasing, so the unbalanced BST degenerates into a chain (h = n). Lookups are therefore O(n) in practice; a self-balancing tree (AVL / red-black) would restore O(log n).
- Data is kept in memory only; nothing is saved when the program exits.
- Delete cannot be undone, and undoing "Send to review" restores the old status but leaves the ID in the review queue.
- IDs are never reused after deletion.

## Possible Improvements

- Replace the BST with an AVL tree
- Save and load tasks from a file
- Add due dates, priorities and search by title
- Make delete undoable and keep undo consistent with the review queue
