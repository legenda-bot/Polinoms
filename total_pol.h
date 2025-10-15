#ifndef TOTAL_POL_H
#define TOTAL_POL_H
#include <iostream>
#include <utility>
#include <vector>
#include <cmath>
#include <algorithm>
#include <fstream>
#include <string>
#include <map>
#include <queue>
#include <stack>
#include <set>
#include <bitset>
#include <unordered_map>
#include <random>
#include <sstream>
#include "Quick_and_Merge_sort.h"
#include "DKA.h"

using namespace std;
using ll = long long;
using dl = double long;

bool f = 1;


//class Polinoms;
//void make_polinom(Polinoms &list, string &s);


class Polinoms {

public:

    void insert_end(Node *p) {
        ++size;
        if (head == nullptr) {
            head = p;
            last = p;
            return;
        }
        p->prev = last;
        last->next = p;
        last = p;
    }

    void delet(Node *q) {
        --size;
        if (!q) {
            return;
        }
        if (q->prev) {
            q->prev = q->next;
        }
        if (q->next) {
            q->next = q->prev;
        }
        delete q;
    }




    //Polinoms(string num);
    Polinoms() {};

    Polinoms(const Polinoms &a) {
        head = nullptr;
        last = nullptr;
        size = 0;
        cur_lett = a.cur_lett;
        Node *cur_a = a.head;
        while (cur_a) {
            Node *p = new Node(cur_a);
            insert_end(p);
            cur_a = cur_a->next;
        }
    }



    ~Polinoms() {
        dеl(head);
    }

    void del(Node *a){
        if(!a){
            return;
        }
        del(a->next);
        delete a;
    }


    Polinoms &operator=(Polinoms a);

    Polinoms &operator+=(Polinoms a);

    Polinoms &operator-=(Polinoms a);

    friend void print(Node *l, string &ans);

    friend void delet(Node *l);

    friend void is_one_letter(Polinoms &a);

    friend Polinoms operator+(Polinoms a, Polinoms b);

    friend Polinoms operator+(Polinoms a, Node *b);

    friend Polinoms operator-(Polinoms a, Polinoms b);

    friend Polinoms operator+(Polinoms a);

    friend Polinoms operator-(Polinoms a);

    friend Polinoms operator*(Polinoms a, Polinoms b);

    friend pair<Polinoms, Polinoms> operator/(Polinoms a, Polinoms b);

    friend Polinoms n_proizv(Polinoms a, ll n);

    friend vector<ll> whole_roots(Polinoms a);

    friend dl dote(vector<ll> let, Polinoms a);



    //private:

    Node *head = nullptr;
    Node *last = nullptr;
    ll size = 0;
    vector<ll> cur_lett;

    Polinoms *next = nullptr;
    Polinoms *prev = nullptr;
};


dl dote(vector<ll> let, Polinoms a) {
    dl ans = 0;
    Node *cur_a = a.head;
    while (cur_a) {
        dl tmp = 1;
        for (ll i = 0; i < 26; ++i) {

            if (cur_a->letters[i] != 0) {
                tmp *= pow(let[i], cur_a->letters[i]);
            }
        }
        ans += tmp * cur_a->cof;
        cur_a = cur_a->next;
    }
    return ans;
}

void is_one_letter(Polinoms &a) {
    Node *cur_a = a.head;
    set<ll> m;
    while (cur_a) {
        for (ll i = 0; i < 26; ++i) {
            if (cur_a->letters[i] != 0) {
                m.insert(i);
            }
        }
        cur_a = cur_a->next;
    }
    for (auto t: m) {
        a.cur_lett.push_back(t);
    }
}

Polinoms &Polinoms::operator=(Polinoms a) {
    delet(this->head);
    this->head = nullptr;
    this->last = nullptr;
    this->size = 0;
    this->cur_lett = a.cur_lett;
    Node *cur_a = a.head;
    while (cur_a) {
        Node *p = new Node(cur_a);
        this->insert_end(p);
        cur_a = cur_a->next;
    }
    return *this;
}

Polinoms operator+(Polinoms a) {
    return a;
}

Polinoms operator-(Polinoms a) {
    Polinoms t;
    Node *cur_a = a.head;
    while (cur_a) {
        Node *p = new Node(cur_a);
        p->cof *= -1;
        t.insert_end(p);
        cur_a = cur_a->next;
    }
    return t;
}

Polinoms operator+(Polinoms a, Polinoms b) {
    Polinoms ans;
    Node *cur_a = a.head, *cur_b = b.head;
    while (cur_a || cur_b) {
        if (!cur_a) {
            Node *p = new Node(cur_b);
            ans.insert_end(p);
            cur_b = cur_b->next;
        } else if (!cur_b) {
            Node *p = new Node(cur_a);
            ans.insert_end(p);
            cur_a = cur_a->next;
        } else if (cur_a->letters < cur_b->letters) {
            Node *p = new Node(cur_a);
            cur_a = cur_a->next;
            ans.insert_end(p);
        } else if (cur_a->letters == cur_b->letters) {
            Node *p = new Node(cur_a);
            p->cof += cur_b->cof;
            if (p->cof != 0) {
                ans.insert_end(p);
            }
            cur_a = cur_a->next;
            cur_b = cur_b->next;
        } else {
            Node *p = new Node(cur_b);
            cur_b = cur_b->next;
            ans.insert_end(p);
        }
    }
    is_one_letter(ans);
    return ans;
}

Polinoms operator+(Polinoms a, Node *b) {
    Polinoms c;
    c.insert_end(b);
    return a + c;
}

Polinoms operator-(Polinoms a, Polinoms b) {
    return -b + a;
}

Polinoms &Polinoms::operator+=(Polinoms a) {
    *this = a + *this;
    return *this;
}

Polinoms &Polinoms::operator-=(Polinoms a) {
    *this = *this - a;
    return *this;
}


vector<ll> whole_roots(Polinoms a) {
    vector<ll> ans;
    if(a.cur_lett.size() ==0){
        return ans;
    }
    if (a.cur_lett.size() != 1) {
        throw Error("функция от многих переных");
    }
    Node *cur_a = a.head;
    while (cur_a) {
        if (cur_a->cof != ll(cur_a->cof)) {
            throw Error("нецелые коэфиценты");
        }
        cur_a = cur_a->next;
    }

    ll small_cof = abs(a.head->cof);

    set<ll> del;
    del.insert(0);
    for (ll i = 1; i * i <= small_cof; ++i) {
        if (small_cof % i == 0) {
            del.insert(i);
            del.insert(small_cof / i);
        }
    }
    vector<ll> p(26);
    for (auto t: del) {
        p[a.cur_lett[0]] = t;
        if (dote(p, a) == 0) {
            ans.push_back(t);
        }
        p[a.cur_lett[0]] = -t;
        if (dote(p, a) == 0 && t!=0) {
            ans.push_back(-t);
        }
    }
    return ans;
}

Polinoms operator*(Polinoms a, Polinoms b) {
    Polinoms ans;
    if (a.size < b.size) {
        swap(a, b);
    }

    if (b.size < 40) {
        Node *cur_b = b.head;
        while (cur_b) {
            Polinoms t;
            Node *cur_a = a.head;
            while (cur_a) {
                Node *p = new Node;
                p->cof = cur_a->cof * cur_b->cof;
                p->letters = cur_a->letters;
                for (ll i = 0; i < 26; ++i) {
                    p->letters[i] += cur_b->letters[i];
                }
                t = t + p;
                cur_a = cur_a->next;
            }
            ans += t;
            cur_b = cur_b->next;
        }
    }
    is_one_letter(ans);
    return ans;
}

Polinoms operator*(Polinoms a, Node *b) {
    Polinoms t;
    t.insert_end(b);
    return a * t;
}

pair<Polinoms, Polinoms> operator/(Polinoms a, Polinoms b) {
    Polinoms ans, ost;
    if (a.cur_lett.size() > 1 || b.cur_lett.size() > 1) {
        throw Error("мноогочлены от разных или многих переменых");
    }
    if (a.cur_lett.size() > 0 && b.cur_lett.size() > 0 && a.cur_lett[0] != b.cur_lett[0]) {
        throw Error("мноогочлены от разных или многих переменых");
    }
    if (a.cur_lett.size() == 0 && b.cur_lett.size() == 0) {
        ll x = a.head->cof / b.head->cof, y = a.head->cof - x * b.head->cof;
        Node *p1 = new Node(x), *p2 = new Node(y);
        ans.insert_end(p1), ost.insert_end(p2);
        return {ans, ost};
    }
    if (a.cur_lett.size() == 0) {
        ans = b;
        return {ans, ost};
    }
    ll in = a.cur_lett[0];
    Polinoms t;
    t = a;
    Node *cur_t = t.last;
    while (cur_t && b.last->letters[in] <= t.last->letters[in]) {
        Node *del = new Node;
        del->cof = cur_t->cof / b.last->cof;
        del->letters[in] = cur_t->letters[in] - b.last->letters[in];
        t -= b * del;
        ans.insert_end(del);
        cur_t = t.last;
    }

    ost = t;


    return {ans, ost};
}


Polinoms n_proizv(Polinoms a, ll n,ll in) {
    Polinoms ans;
    if (a.cur_lett.size() == 0) {
        return ans;
    }
    ans = a;
    //ll in = a.cur_lett[0];
    while (n--) {
        Polinoms t;
        Node *cur_ans = ans.head;
        while (cur_ans) {
            Node *p = new Node(cur_ans);
            p->cof *= cur_ans->letters[in];
            if (p->letters[in] != 0) {
                p->letters[in]--;
            }
            t = t + p;
            cur_ans = cur_ans->next;
        }
        ans = t;
    }
    return ans;
}


void print(Node *l, string &ans,ll size) {
    if (l == nullptr) {
        return;
    }
    if(l->cof == 0 && size == 1){
        ans+="0";
        return print(l->prev, ans,size);
    }
    if(l->cof == 0){
        return print(l->prev, ans,size);
    }
    if (l->cof > 0 && !ans.empty()) {
        ans += "+ ";
    }
    dl x =l->cof;
    if (l->cof < 0) {
        ans += "- ";
        x *= -1;
    }
    string a = to_string(x);
    a.erase(a.find_last_not_of('0') + 1, std::string::npos);
    if(a.back() == '.') {
        a.pop_back();
    }
    bool f = 0;
    for (auto t: l->letters) if(t != 0) f =1;
    if (!f) {
        ans += a;
    } else {
        ans += x != 1 ? a : "";
    }
    for (ll i = 0; i < 26; ++i) {
        if (l->letters[i] != 0) {
            ans += char('a' + i);
            if (l->letters[i] != 1) {
                ans += '^' + to_string(l->letters[i]);
            }
        }
    }
    ans += " ";
    print(l->prev, ans,size);
}


void delet(Node *l) {
    if (l == nullptr) {
        return;
    }
    delet(l->next);
    delete l;
}


bool comp(const vector<ll> &a, const vector<ll> &b) {
    ll sum_a = 0, sum_b = 0;
    for (ll i = 0; i < 26; ++i) {
        sum_a += a[i], sum_b += b[i];
    }

    if (sum_a < sum_b) {
        return 1;
    }
    if(sum_a>sum_b){
        return 0;
    }
    return a < b;
}

void make_polinom(Polinoms &list, string &s) {
    ll cof = 1;
    string coficent = "", deg = "";
    char c = ' ';
    bool f = 0, f1 = 0;
    vector<ll> bukv(26, 0);
    std::map<vector<ll>, dl, decltype(&comp)> a(comp);
    for (ll i = 0; i < s.size(); ++i) {
        if (s[i] == '-' || s[i] == '+' || i == 0) {
            if (f1 || !coficent.empty() || c != ' ') {
                //Node *pol = new Node;
                if (coficent.empty()) {
                    coficent = "1";
                }
                if (c != ' ') {
                    bukv[c - 'a'] += deg.empty() ? 1 : stoll(deg);
                }
                a[bukv] += stod(coficent) * cof;
                //pol->cof = stod(coficent) * cof;
                //pol->letters = bukv;
                //list.insert_end(pol);


                bukv = vector<ll>(26, 0);
                cof = 1;
                coficent = "";
                deg = "";
                c = ' ';
                f = 0;
            }

            f1 = 1;
            if (s[i] == '-') {
                cof = -1;
            } else {
                cof = 1;
            }
        }
        if (isdigit(s[i]) || s[i] == '.') {
            if (f) {
                deg.push_back(s[i]);
            } else {
                coficent.push_back(s[i]);
            }
        } else if (isalpha(s[i])) {
            if (c != ' ') {
                bukv[c - 'a'] += deg.empty() ? 1 : stoll(deg);
                deg = "";
            }
            c = s[i];
            f = 0;
        } else if (s[i] == '^') {
            f = 1;
        }
    }
    // Node *pol = new Node;
    if (coficent.empty()) {
        coficent = "1";
    }
    if (c != ' ') {
        bukv[c - 'a'] += deg.empty() ? 1 : stoll(deg);
    }
    //pol->cof = stod(coficent) * cof;
    // pol->letters = bukv;
    // list.insert_end(pol);
    a[bukv] += stod(coficent) * cof;
    for (auto t: a) {
        Node *p = new Node;
        p->letters = t.first;
        p->cof = t.second;
        list.insert_end(p);
    }
    is_one_letter(list);
}

class List {
public:
    void insert_end(Polinoms *p) {
        ++size;
        if (head == nullptr) {
            head = p;
            tail = p;
            return;
        }
        p->prev = tail;
        tail->next = p;
        tail = p;
    }

    void delet(Polinoms *q) {

        if (!q) {
            return;
        }
        --size;

        if(q == head){
            head = q->next;
        }
        if(q == tail){
            tail = q->prev;
        }


        if (q->prev) {
            q->prev->next = q->next;
        }
        if (q->next) {
            q->next->prev = q->prev;
        }


        delete q;
    }


    void dele(Polinoms *h){
        if(h==nullptr){
            return;
        }
        dele(h->next);
        delete h;
    }

    ll size = 0;
    Polinoms *head, *tail;
};


// int main() {
//     cin.tie(nullptr);
//     cout.tie(nullptr);
//     ios_base::sync_with_stdio(false);

//     Polinoms a, b, c;
//     string s1, s2;
//     getline(cin, s1);
//     // getline(cin, s2);
//     try {
//         s0(s1);
//     }
//     catch (const Error &a) {
//         cout << a.er << "\n" << a.in + 1 << "\n1";
//     }
//     make_polinom(a, s1);
//     make_polinom(b, s2);
//     string ans1, ans2;
//     c = n_proizv(a, 2);
//     //    pair<Polinoms,Polinoms> c = a / b;
//     //    Polinoms dell = c.first , ost = c.second;
//     print(c.head, ans1);
//     print(a.head, ans2);
//     cout << ans1 << "\n" << ans2;
//     return 0;
// }
#endif // TOTAL_POL_H
