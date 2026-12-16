#include <iostream>
#include <limits>
#include <string>
#include <cstdlib>

#include "workspace.h"

using std::cout;
using std::cin;
using std::string;

// Keeps asking until we actually get a number.
static int readInt(const string& label) {
    int val;
    while (true) {
        cout << label;
        if (cin >> val) {
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return val;
        }
        if (cin.eof()) std::exit(0);

        cin.clear();
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        cout << "  Please enter a number.\n";
    }
}

static string readText(const string& label) {
    cout << label;
    string s;
    if (!std::getline(cin, s)) std::exit(0);
    return s;
}

static void printMenu() {
    cout << "\n-- Task Workspace --\n"
         << "1. New task\n"
         << "2. Show all tasks\n"
         << "3. Look up task\n"
         << "4. Update task\n"
         << "5. Undo last change\n"
         << "6. Send to review\n"
         << "7. Review next\n"
         << "8. Show review queue\n"
         << "9. Delete task\n"
         << "0. Quit\n";
}

int main() {
    Workspace ws;
    bool running = true;

    while (running) {
        printMenu();

        switch (readInt("> ")) {
        case 1:
            ws.createTask(readText("Title: "));
            break;

        case 2:
            ws.showAll();
            break;

        case 3:
            ws.showOne(readInt("Task ID: "));
            break;

        case 4: {
            int id = readInt("Task ID: ");
            string t = readText("New title (empty to keep): ");
            string s = readText("New status (empty to keep): ");
            ws.modifyTask(id, t, s);
            break;
        }

        case 5:
            ws.undo();
            break;

        case 6:
            ws.queueForReview(readInt("Task ID: "));
            break;

        case 7: {
            string ans = readText("Approve? (y/n): ");
            bool ok = !ans.empty() && (ans[0] == 'y' || ans[0] == 'Y');
            ws.processNextReview(ok);
            break;
        }

        case 8:
            ws.showReviewQueue();
            break;

        case 9:
            ws.deleteTask(readInt("Task ID: "));
            break;

        case 0:
            running = false;
            break;

        default:
            cout << "Invalid option, try again.\n";
        }
    }

    return 0;
}