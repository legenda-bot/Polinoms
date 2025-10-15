#include <bits/stdc++.h>
using ll = long long;
using namespace std;


class Error{
public:
    Error(string er,ll in) :er(er),in(in) {};
    Error(string er): er(er){};
    string er ="";
    ll in = 0;
};


void s0(string &s, ll i);

void s1(string &s, ll i);

void s2(string &s, ll i);

void s3(string &s, ll i);

void s4(string &s, ll i);

void s5(string &s, ll i);

void s6(string &s, ll i);

void s7(string &s, ll i);

void s8(string &s, ll i);

void s9(string &s, ll i);

void s10(string &s, ll i);

void s11(string &s, ll i);


void s0(string &s, ll i = 0) {
    if (s[i] == '-' || s[i] == '+') return s7(s, i + 1);
    if (isdigit(s[i])) return s1(s, i + 1);
    if (s[i] == ' ') return s0(s, i + 1);
    if (isalpha(s[i])) return s2(s, i + 1);
    if (i == s.size()) return;
    throw Error("incorect",i);
}

void s1(string &s, ll i = 0) {
    if (s[i] == '-' || s[i] == '+') return s7(s, i + 1);
    if (isdigit(s[i])) return s1(s, i + 1);
    if (s[i] == '.') return s9(s, i + 1);
    if (isalpha(s[i])) return s2(s, i + 1);
    if (s[i] == ' ') return s8(s, i + 1);
    if (i == s.size()) return;
    throw Error("incorect coficent",i);
}

void s2(string &s, ll i = 0) {
    if (isalpha(s[i])) return s2(s, i + 1);
    if (s[i] == '-' || s[i] == '+') return s7(s, i + 1);
    if (s[i] == ' ') return s6(s, i + 1);
    if (s[i] == '^') return s3(s, i + 1);
    if (i == s.size()) return;
    throw Error("incorect",i);
}

void s3(string &s, ll i = 0) {
    if (i == s.size()) throw Error("incorect",i);
    if (isdigit(s[i])) return s5(s, i + 1);
    if (s[i] == ' ') return s4(s, i + 1);
    if (i == s.size()) return;
    throw Error("incorect degree",i);
}

void s4(string &s, ll i = 0) {
    if (i == s.size()) throw Error("incorect",i);
    if (isdigit(s[i])) return s5(s, i + 1);
    if (s[i] == ' ') return s4(s, i + 1);
    if (i == s.size()) return;
    throw Error("incorect",i);
}

void s5(string &s, ll i = 0) {
    if (isalpha(s[i])) return s2(s, i + 1);
    if (s[i] == '-' || s[i] == '+') return s7(s, i + 1);
    if (isdigit(s[i])) return s5(s, i + 1);
    if (s[i] == ' ') return s6(s, i + 1);
    if (i == s.size()) return;
    throw Error("incorect coficent",i);
}

void s6(string &s, ll i = 0) {
    if (s[i] == '^') return s3(s, i + 1);
    if (s[i] == '-' || s[i] == '+') return s7(s, i + 1);
    if (s[i] == ' ') return s6(s, i + 1);
    if (i == s.size()) return;
    throw Error("incorect",i);
}

void s7(string &s, ll i = 0) {
    if (i == s.size()) throw Error("incorect",i);
    if (isdigit(s[i])) return s1(s, i + 1);
    if (s[i] == ' ') return s10(s, i + 1);
    if (isalpha(s[i])) return s2(s, i + 1);
    throw Error("incorect",i);
}

void s8(string &s, ll i = 0) {
    if (i == s.size()) throw Error("incorect",i);
    if (s[i] == '-' || s[i] == '+') return s7(s, i + 1);
    if (s[i] == ' ') return s8(s, i + 1);
    if (isalpha(s[i])) return s2(s, i + 1);
    if (i == s.size()) return;
    throw Error("incorect",i);
}

void s9(string &s, ll i = 0) {

    if (isdigit(s[i])) return s11(s, i + 1);
    if (i == s.size()) return;
    throw Error("incorect coficent",i);
}

void s10(string &s, ll i = 0) {
    if (i == s.size()) throw Error("incorect",i);
    if (isdigit(s[i])) return s1(s, i + 1);
    if (s[i] == ' ') return s10(s, i + 1);
    if (isalpha(s[i])) return s2(s, i + 1);
    throw Error("incorect",i);
}

void s11(string &s, ll i = 0) {
    if (s[i] == '-' || s[i] == '+') s7(s, i + 1);
    if (isdigit(s[i])) return s10(s, i + 1);
    if (isalpha(s[i])) return s2(s, i + 1);
    if (s[i] == ' ') return s8(s, i + 1);
    if (i == s.size()) return;
    throw Error("incorect coficent",i);
}

