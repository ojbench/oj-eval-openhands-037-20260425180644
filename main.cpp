
#include <bits/stdc++.h>
#include <iostream>
using namespace std;

namespace DoubleLinkList {

struct NODE {
    int data;
    NODE *next;
    NODE *pre;
    NODE() {}
    NODE(int val) { this->data = val; }
};

NODE *head = nullptr, *tail = nullptr;
int len = 0;

void Pre() {
    head = new NODE();
    tail = new NODE();
    head->pre = NULL;
    tail->next = NULL;
    head->next = tail;
    tail->pre = head;
}

NODE *move(int i) {
    NODE *cur = head;
    for (int j = 0; j <= i; j++) {
        cur = cur->next;
    }
    return cur;
}

void insert(int i, int x) {
    NODE *cur = move(i);
    NODE *new_node = new NODE(x);
    new_node->next = cur;
    new_node->pre = cur->pre;
    cur->pre->next = new_node;
    cur->pre = new_node;
    len++;
}

void remove(int i) {
    NODE *cur = move(i);
    cur->pre->next = cur->next;
    cur->next->pre = cur->pre;
    delete cur;
    len--;
}

int Get_length() {
    return len;
}

int Query(int i) {
    if (i < 0 || i >= len) {
        return -1;
    }
    NODE *cur = move(i);
    return cur->data;
}

void Print() {
    if (len == 0) {
        cout << -1 << endl;
        return;
    }
    NODE *cur = head->next;
    while (cur != tail) {
        cout << cur->data;
        if (cur->next != tail) {
            cout << " ";
        }
        cur = cur->next;
    }
    cout << endl;
}

void Clear() {
    NODE *cur = head->next;
    while (cur != tail) {
        NODE *temp = cur;
        cur = cur->next;
        delete temp;
    }
    delete head;
    delete tail;
    head = nullptr;
    tail = nullptr;
    len = 0;
}

} // namespace DoubleLinkList

int n;
int main() {
    cin >> n;
    int op, x, p, ans;
    DoubleLinkList::Pre();
    for (int _ = 0; _ < n; ++_) {
        cin >> op;
        switch (op) {
        case 0:
            ans = DoubleLinkList::Get_length();
            cout << ans << endl;
            break;
        case 1:
            cin >> p >> x;
            DoubleLinkList::insert(p, x);
            break;
        case 2:
            cin >> p;
            ans = DoubleLinkList::Query(p);
            cout << ans << endl;
            break;
        case 3:
            cin >> p;
            DoubleLinkList::remove(p);
            break;
        case 4:
            DoubleLinkList::Print();
            break;
        }
    }
    DoubleLinkList::Clear();
    return 0;
}
