// Lab 1-3 — Logical equivalences
// Discrete Mathematics (Rosen, 8th ed., Section 1.3)
// Build: g++ -std=c++17 -Wall -Wextra lab1-3.cpp -o lab1-3

#include <iostream>
#include <initializer_list>
#include <iomanip>

using namespace std;

char tf(bool x) { return x ? 'T' : 'F'; }
bool implies(bool p, bool q) { return !p || q; }

// Exhaustive equality check over two variables.
bool check2(const char* name,
            bool (*lhs)(bool, bool),
            bool (*rhs)(bool, bool)) {
    bool ok = true;
    for (bool p : {true, false})
        for (bool q : {true, false})
            ok = ok && (lhs(p, q) == rhs(p, q));
    cout << left << setw(52) << name << (ok ? "PASS" : "FAIL") << '\n';
    return ok;
}

// Exhaustive equality check over three variables.
bool check3(const char* name,
            bool (*lhs)(bool, bool, bool),
            bool (*rhs)(bool, bool, bool)) {
    bool ok = true;
    for (bool p : {true, false})
        for (bool q : {true, false})
            for (bool r : {true, false})
                ok = ok && (lhs(p, q, r) == rhs(p, q, r));
    cout << left << setw(52) << name << (ok ? "PASS" : "FAIL") << '\n';
    return ok;
}

// Demonstrates one law with all intermediate columns.
void deMorganTable() {
    cout << "\nDe Morgan: !(p && q) == !p || !q\n";
    for (const char* h : {"p", "q", "p&&q", "!(p&&q)", "!p", "!q", "!p||!q", "equal"})
        cout << setw(9) << h;
    cout << '\n';

    for (bool p : {true, false}) {
        for (bool q : {true, false}) {
            bool lhs = !(p && q);
            bool rhs = !p || !q;
            for (bool v : {p, q, p && q, lhs, !p, !q, rhs, lhs == rhs})
                cout << setw(9) << tf(v);
            cout << '\n';
        }
    }
}

int main() {
    cout << "=== Lab 1-3: Logical equivalences ===\n";
    deMorganTable();

    cout << "\n--- Exhaustive equivalence checks (all assignments) ---\n";
    bool all = true;

    all &= check2("Identity:        p && T == p",
                  +[](bool p, bool) { return p && true; },
                  +[](bool p, bool) { return p; });
    all &= check2("Identity:        p || F == p",
                  +[](bool p, bool) { return p || false; },
                  +[](bool p, bool) { return p; });
    all &= check2("Domination:      p || T == T",
                  +[](bool p, bool) { return p || true; },
                  +[](bool, bool)   { return true; });
    all &= check2("Domination:      p && F == F",
                  +[](bool p, bool) { return p && false; },
                  +[](bool, bool)   { return false; });
    all &= check2("Idempotent:      p && p == p",
                  +[](bool p, bool) { return p && p; },
                  +[](bool p, bool) { return p; });
    all &= check2("Idempotent:      p || p == p",
                  +[](bool p, bool) { return p || p; },
                  +[](bool p, bool) { return p; });
    all &= check2("Double negation: !!p == p",
                  +[](bool p, bool) { return !!p; },
                  +[](bool p, bool) { return p; });
    all &= check2("Commutative:     p && q == q && p",
                  +[](bool p, bool q) { return p && q; },
                  +[](bool p, bool q) { return q && p; });
    all &= check2("Commutative:     p || q == q || p",
                  +[](bool p, bool q) { return p || q; },
                  +[](bool p, bool q) { return q || p; });
    all &= check3("Associative:     p && (q && r) == (p && q) && r",
                  +[](bool p, bool q, bool r) { return p && (q && r); },
                  +[](bool p, bool q, bool r) { return (p && q) && r; });
    all &= check3("Associative:     p || (q || r) == (p || q) || r",
                  +[](bool p, bool q, bool r) { return p || (q || r); },
                  +[](bool p, bool q, bool r) { return (p || q) || r; });
    all &= check3("Distributive:    p && (q || r) == (p && q) || (p && r)",
                  +[](bool p, bool q, bool r) { return p && (q || r); },
                  +[](bool p, bool q, bool r) { return (p && q) || (p && r); });
    all &= check3("Distributive:    p || (q && r) == (p || q) && (p || r)",
                  +[](bool p, bool q, bool r) { return p || (q && r); },
                  +[](bool p, bool q, bool r) { return (p || q) && (p || r); });
    all &= check2("De Morgan:       !(p && q) == !p || !q",
                  +[](bool p, bool q) { return !(p && q); },
                  +[](bool p, bool q) { return !p || !q; });
    all &= check2("De Morgan:       !(p || q) == !p && !q",
                  +[](bool p, bool q) { return !(p || q); },
                  +[](bool p, bool q) { return !p && !q; });
    all &= check2("Absorption:      p || (p && q) == p",
                  +[](bool p, bool q) { return p || (p && q); },
                  +[](bool p, bool)   { return p; });
    all &= check2("Absorption:      p && (p || q) == p",
                  +[](bool p, bool q) { return p && (p || q); },
                  +[](bool p, bool)   { return p; });
    all &= check2("Negation:        p || !p == T",
                  +[](bool p, bool) { return p || !p; },
                  +[](bool, bool)   { return true; });
    all &= check2("Negation:        p && !p == F",
                  +[](bool p, bool) { return p && !p; },
                  +[](bool, bool)   { return false; });
    all &= check2("Implication:     (p -> q) == !p || q",
                  +[](bool p, bool q) { return implies(p, q); },
                  +[](bool p, bool q) { return !p || q; });
    all &= check2("Implication:     !(p -> q) == p && !q",
                  +[](bool p, bool q) { return !implies(p, q); },
                  +[](bool p, bool q) { return p && !q; });
    all &= check2("Contraposition:  (p -> q) == (!q -> !p)",
                  +[](bool p, bool q) { return implies(p, q); },
                  +[](bool p, bool q) { return implies(!q, !p); });
    all &= check2("Biconditional:   (p <-> q) == (p -> q) && (q -> p)",
                  +[](bool p, bool q) { return p == q; },
                  +[](bool p, bool q) { return implies(p, q) && implies(q, p); });
    all &= check2("Biconditional:   (p <-> q) == (p && q) || (!p && !q)",
                  +[](bool p, bool q) { return p == q; },
                  +[](bool p, bool q) { return (p && q) || (!p && !q); });
    all &= check2("XOR:             (p != q) == (p || q) && !(p && q)",
                  +[](bool p, bool q) { return p != q; },
                  +[](bool p, bool q) { return (p || q) && !(p && q); });
    all &= check2("XOR:             (p != q) == !(p == q)",
                  +[](bool p, bool q) { return p != q; },
                  +[](bool p, bool q) { return !(p == q); });

    cout << "\nAll equivalences verified: " << boolalpha << all << '\n';
    return 0;
}
