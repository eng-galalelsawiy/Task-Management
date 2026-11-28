#include "ReviewQueue.h"
#include <iostream>
#include <string>
using namespace std;

static int passed = 0, failed = 0;

static void check(const string& name, bool ok) {
    cout << (ok ? "[PASS] " : "[FAIL] ") << name << endl;
    if(ok) passed++; else failed++;
}

int main() {
    int x = -1;

    cout << "=== T01: FIFO order ===" << endl;
    {
        ReviewQueue q;
        q.enqueue(101);
        q.enqueue(105);
        q.enqueue(103);
        q.display();
        int a, b, c;
        bool ok = q.dequeue(a) && q.dequeue(b) && q.dequeue(c);
        cout << "Out: " << a << ", " << b << ", " << c << endl;
        check("T01 order out is 101, 105, 103", ok && a == 101 && b == 105 && c == 103);
    }

    cout << "\n=== T02: dequeue on empty queue ===" << endl;
    {
        ReviewQueue q;
        bool r = q.dequeue(x);
        check("T02 dequeue returns false", r == false);
    }

    cout << "\n=== T03: front on empty queue ===" << endl;
    {
        ReviewQueue q;
        check("T03 front return false, no crash", q.front(x) == false);
    }

    cout << "\n=== T04: single item, rear reset ===" << endl;
    {
        ReviewQueue q;
        q.enqueue(1);
        q.dequeue(x);
        q.enqueue(2);
        q.enqueue(3);
        int a, b;
        bool ok = q.dequeue(a) && q.dequeue(b);
        check("T04 works after emptying", ok && a == 2 && b == 3 && q.isEmpty());
    }

    cout << "\n=== T05: removeById ===" << endl;
    {
        ReviewQueue q;
        q.enqueue(10);
        q.enqueue(20);
        q.enqueue(30);
        q.enqueue(40);

        check("T05 remove middle (20)", q.removeById(20) && q.size() == 3 && !q.contains(20));
        check("T05 remove rear (40)", q.removeById(40) && q.size() == 2 && !q.contains(40));

        q.enqueue(50);
        q.display();

        int a, b, c;
        bool ok = q.dequeue(a) && q.dequeue(b) && q.dequeue(c);
        check("T05 order is 10, 30, 50", ok && a == 10 && b == 30 && c == 50);
        check("T05 remove missing id returns false", q.removeById(999) == false);
    }

    cout << "\n=== T06: contains ===" << endl;
    {
        ReviewQueue q;
        q.enqueue(101);
        q.enqueue(105);
        q.enqueue(103);
        check("T06 contains(105) is true", q.contains(105));
        check("T06 contains(999) is false", !q.contains(999));
        check("T06 contains first and last", q.contains(101) && q.contains(103));
    }

    cout << "\n=== summary: " << passed << " passed, " << failed << " failed ===" << endl;
    return failed == 0 ? 0 : 1;
}