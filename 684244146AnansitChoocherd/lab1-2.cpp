// Lab 1-2 — Compound propositions with three variables
// Discrete Mathematics (Rosen, 8th ed., Section 1.1)
// Build: g++ -std=c++17 -Wall -Wextra lab1-2.cpp -o lab1-2

#include <iostream>
#include <initializer_list>

using namespace std;

char tf(bool x) { return x ? 'T' : 'F'; }
bool implies(bool p, bool q) { return !p || q; }

int main() {
    cout << "=== Lab 1-2: Compound propositions ===\n";
    cout << "p q r | p AND q | NOT r | (p AND q) OR NOT r | !(p OR q) | (p AND q)->r\n";

    bool aCanBeTrue = false, aCanBeFalse = false;
    bool cCanBeTrue = false, cCanBeFalse = false;

    for (bool p : {true, false}) {
        for (bool q : {true, false}) {
            for (bool r : {true, false}) {
                bool a = (p && q) || !r;
                bool b = !(p || q);
                bool c = implies(p && q, r);

                cout << tf(p) << ' ' << tf(q) << ' ' << tf(r) << " | "
                     << tf(p && q) << " | " << tf(!r) << " | "
                     << tf(a) << " | " << tf(b) << " | " << tf(c) << '\n';

                aCanBeTrue  = aCanBeTrue  || a;
                aCanBeFalse = aCanBeFalse || !a;
                cCanBeTrue  = cCanBeTrue  || c;
                cCanBeFalse = cCanBeFalse || !c;
            }
        }
    }

    auto classify = [](bool anyTrue, bool anyFalse) {
        if (anyTrue && anyFalse) return "contingency";
        if (anyTrue) return "tautology";
        return "contradiction";
    };

    cout << "(p AND q) OR NOT r is a " << classify(aCanBeTrue, aCanBeFalse) << '\n';
    cout << "(p AND q)->r        is a " << classify(cCanBeTrue, cCanBeFalse) << '\n';

    return 0;
}
