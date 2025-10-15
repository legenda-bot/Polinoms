#include <bits/stdc++.h>

using  dl = long double;
using  ll = long long;
using namespace std;

struct Node {
    dl cof = 0;
    vector<ll> letters = vector<ll>(26);
    Node *next = nullptr;
    Node *prev = nullptr;
    Node(dl cof,vector<ll> let): cof(cof),letters(let){};
    Node(Node* p) {cof = p->cof,letters = p->letters;}
    Node(dl cof) :cof(cof){};
    Node(){};
};



Node *mid(Node *head, Node *tail) {
    while (head != tail && head->next != tail) {
        head = head->next;
        tail = tail->prev;
    }
    return head;
}


Node *merge(Node *a, Node *b) {
    if (a == nullptr) {
        return b;
    }
    if (b == nullptr) {
        return a;
    }
    if (a->cof < b->cof) {
        a->next = merge(a->next, b);
        a->next->prev = a;
        return a;
    } else {
        b->next = merge(a, b->next);
        b->next->prev = b;
        return b;
    }
}

void Mergesort(Node *&head, Node *tail) {
    if (head == tail) {
        head->next = nullptr;
        head->prev = nullptr;
        return;
    }
    Node *midok = mid(head, tail);
    Node *next_m = midok->next;
    midok->next = nullptr;
    next_m->prev = nullptr;
    Mergesort(head, midok);
    Mergesort(next_m, tail);
    head = merge(head, next_m);
    head->prev = nullptr;
}


void partition(Node *head, Node *&less, Node *&equal, Node *&more, Node *&less_end, Node *&equal_end, Node *&more_end) {
    Node *pivot = head;
    Node *cur = head;

    while (cur != nullptr) {
        if (cur->cof < pivot->cof) {
            if (less == nullptr) {
                less_end = cur;
                less = cur;
            } else {
                less_end->next = cur;
                less_end = cur;
            }
        } else if (cur->cof == pivot->cof) {
            if (equal == nullptr) {
                equal_end = cur;
                equal = cur;
            } else {
                equal_end->next = cur;
                equal_end = cur;
            }
        } else {
            if (more == nullptr) {
                more_end = cur;
                more = cur;
            } else {
                more_end->next = cur;
                more_end = cur;
            }
        }
        cur = cur->next;
    }

    if (less_end != nullptr) {
        less_end->next = nullptr;
    }
    if (equal_end != nullptr) {
        equal_end->next = nullptr;
    }
    if (more_end != nullptr) {
        more_end->next = nullptr;
    }
}


void Quicksort(Node *&head, Node *&tail) {
    if (head == nullptr || head->next == nullptr) {
        return;
    }

    Node *less = nullptr, *equal = nullptr, *more = nullptr;
    Node *less_end = nullptr, *equal_end = nullptr, *more_end = nullptr;
    partition(head, less, equal, more, less_end, equal_end, more_end);

    Quicksort(less, less_end);
    Quicksort(more, more_end);


    Node *result = nullptr, *result_end = nullptr;// скеливаем
    if (less != nullptr) {
        result = less;
        result_end = less_end;
    }
    if (result == nullptr) {
        result = equal;
    } else {
        result_end->next = equal;
    }
    result_end = equal_end;


    if (more != nullptr) {
        if (result == nullptr) {
            result = more;
        } else {
            result_end->next = more;
        }
        result_end = more_end;
    }
    tail = result_end;
    head = result;
}






void dеl(Node * a){}
