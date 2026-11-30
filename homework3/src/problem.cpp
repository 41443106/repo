#include <iostream>
#include <cmath>
using namespace std;

struct Term {
    int coef;
    int exp;
    Term* link;
    Term(int c = 0, int e = 0, Term* l = nullptr) : coef(c), exp(e), link(l) {}
};

template <class T>
class Chain;

template <class T>
class ChainIterator;

template <class T>
class ChainNode {
    friend class Chain<T>;
    friend class ChainIterator<T>;
private:
    T data;
    ChainNode<T>* link;
public:
    ChainNode(const T& d = T(), ChainNode<T>* l = nullptr) : data(d), link(l) {}
};

template <class T>
class ChainIterator {
private:
    ChainNode<T>* current;
    ChainNode<T>* header;
public:
    ChainIterator(ChainNode<T>* curr = nullptr, ChainNode<T>* hdr = nullptr)
        : current(curr), header(hdr) {}

    T& operator*() const { return current->data; }
    T* operator->() const { return &(current->data); }

    ChainIterator<T>& operator++() {
        if (current) current = current->link;
        return *this;
    }

    ChainIterator<T> operator++(int) {
        ChainIterator<T> temp = *this;
        if (current) current = current->link;
        return temp;
    }

    bool operator==(const ChainIterator<T>& rhs) const {
        return current == rhs.current;
    }

    bool operator!=(const ChainIterator<T>& rhs) const {
        return current != rhs.current;
    }
};

template <class T>
class Chain {
    friend class ChainIterator<T>;
private:
    ChainNode<T>* header;
    static ChainNode<T>* avail;

    static ChainNode<T>* getNode(const T& d = T(), ChainNode<T>* l = nullptr) {
        ChainNode<T>* p;
        if (avail) {
            p = avail;
            avail = avail->link;
            p->data = d;
            p->link = l;
        }
        else {
            p = new ChainNode<T>(d, l);
        }
        return p;
    }

    static void returnNodes(ChainNode<T>* first, ChainNode<T>* last) {
        if (!first || !last) return;
        last->link = avail;
        avail = first;
    }

public:
    typedef ChainIterator<T> iterator;

    Chain() {
        header = new ChainNode<T>(T(), nullptr);
        header->link = header;
    }

    Chain(const Chain<T>& other) {
        header = new ChainNode<T>(T(), nullptr);
        header->link = header;
        ChainNode<T>* tail = header;
        for (ChainNode<T>* p = other.header->link; p != other.header; p = p->link) {
            tail->link = getNode(p->data, header);
            tail = tail->link;
        }
    }

    ~Chain() {
        clear();
        delete header;
    }

    Chain<T>& operator=(const Chain<T>& other) {
        if (this == &other) return *this;
        clear();
        ChainNode<T>* tail = header;
        for (ChainNode<T>* p = other.header->link; p != other.header; p = p->link) {
            tail->link = getNode(p->data, header);
            tail = tail->link;
        }
        return *this;
    }

    void clear() {
        if (header->link != header) {
            ChainNode<T>* first = header->link;
            ChainNode<T>* last = first;
            while (last->link != header) {
                last = last->link;
            }
            returnNodes(first, last);
            header->link = header;
        }
    }

    void append(const T& d) {
        ChainNode<T>* last = header;
        while (last->link != header) {
            last = last->link;
        }
        last->link = getNode(d, header);
    }

    iterator Begin() {
        return iterator(header->link, header);
    }

    iterator End() {
        return iterator(header, header);
    }

    iterator Begin() const {
        return iterator(header->link, header);
    }

    iterator End() const {
        return iterator(header, header);
    }

    static void freeAvail() {
        while (avail) {
            ChainNode<T>* next = avail->link;
            delete avail;
            avail = next;
        }
    }
};

template <class T>
ChainNode<T>* Chain<T>::avail = nullptr;

class Polynomial {
private:
    Chain<Term> poly;

    void insertTerm(int c, int e) {
        if (c == 0) return;
        Chain<Term> temp;
        bool inserted = false;

        for (Chain<Term>::iterator it = poly.Begin(); it != poly.End(); ++it) {
            if (!inserted && it->exp < e) {
                temp.append(Term(c, e, nullptr));
                inserted = true;
            }
            if (it->exp == e) {
                int newCoef = it->coef + c;
                if (newCoef != 0) {
                    temp.append(Term(newCoef, e, nullptr));
                }
                inserted = true;
            }
            else {
                temp.append(Term(it->coef, it->exp, nullptr));
            }
        }
        if (!inserted) {
            temp.append(Term(c, e, nullptr));
        }
        poly = temp;
    }

public:
    Polynomial() {}

    // (c) Copy Constructor
    Polynomial(const Polynomial& a) : poly(a.poly) {}

    // (e) Destructor
    ~Polynomial() {}

    // (d) Assignment Operator
    const Polynomial& operator=(const Polynomial& a) {
        if (this != &a) {
            poly = a.poly;
        }
        return *this;
    }

    // (a) Input: n, c1, e1, c2, e2, ...
    friend istream& operator>>(istream& is, Polynomial& x) {
        x.poly.clear();
        int n;
        if (!(is >> n)) return is;
        for (int i = 0; i < n; ++i) {
            int c, e;
            is >> c >> e;
            if (c != 0) {
                x.poly.append(Term(c, e, nullptr));
            }
        }
        return is;
    }

    // (b) Output: n, c1, e1, c2, e2, ...
    friend ostream& operator<<(ostream& os, const Polynomial& x) {
        int count = 0;
        for (Chain<Term>::iterator it = x.poly.Begin(); it != x.poly.End(); ++it) {
            ++count;
        }
        os << count;
        for (Chain<Term>::iterator it = x.poly.Begin(); it != x.poly.End(); ++it) {
            os << " " << it->coef << " " << it->exp;
        }
        return os;
    }

    // (f) Addition
    Polynomial operator+(const Polynomial& b) const {
        Polynomial res;
        Chain<Term>::iterator p = poly.Begin();
        Chain<Term>::iterator q = b.poly.Begin();

        while (p != poly.End() && q != b.poly.End()) {
            if (p->exp > q->exp) {
                res.poly.append(Term(p->coef, p->exp, nullptr));
                ++p;
            }
            else if (p->exp < q->exp) {
                res.poly.append(Term(q->coef, q->exp, nullptr));
                ++q;
            }
            else {
                int sum = p->coef + q->coef;
                if (sum != 0) {
                    res.poly.append(Term(sum, p->exp, nullptr));
                }
                ++p;
                ++q;
            }
        }
        while (p != poly.End()) {
            res.poly.append(Term(p->coef, p->exp, nullptr));
            ++p;
        }
        while (q != b.poly.End()) {
            res.poly.append(Term(q->coef, q->exp, nullptr));
            ++q;
        }
        return res;
    }

    // (g) Subtraction
    Polynomial operator-(const Polynomial& b) const {
        Polynomial res;
        Chain<Term>::iterator p = poly.Begin();
        Chain<Term>::iterator q = b.poly.Begin();

        while (p != poly.End() && q != b.poly.End()) {
            if (p->exp > q->exp) {
                res.poly.append(Term(p->coef, p->exp, nullptr));
                ++p;
            }
            else if (p->exp < q->exp) {
                res.poly.append(Term(-q->coef, q->exp, nullptr));
                ++q;
            }
            else {
                int diff = p->coef - q->coef;
                if (diff != 0) {
                    res.poly.append(Term(diff, p->exp, nullptr));
                }
                ++p;
                ++q;
            }
        }
        while (p != poly.End()) {
            res.poly.append(Term(p->coef, p->exp, nullptr));
            ++p;
        }
        while (q != b.poly.End()) {
            res.poly.append(Term(-q->coef, q->exp, nullptr));
            ++q;
        }
        return res;
    }

    // (h) Multiplication
    Polynomial operator*(const Polynomial& b) const {
        Polynomial res;
        for (Chain<Term>::iterator p = poly.Begin(); p != poly.End(); ++p) {
            for (Chain<Term>::iterator q = b.poly.Begin(); q != b.poly.End(); ++q) {
                res.insertTerm(p->coef * q->coef, p->exp + q->exp);
            }
        }
        return res;
    }

    // (i) Evaluate
    float Evaluate(float x) const {
        float sum = 0.0f;
        for (Chain<Term>::iterator it = poly.Begin(); it != poly.End(); ++it) {
            sum += static_cast<float>(it->coef) * pow(x, it->exp);
        }
        return sum;
    }

    static void freeAvail() {
        Chain<Term>::freeAvail();
    }
};

int main() {
    Polynomial p1, p2;
    cout << "輸入 p1 (格式: n c1 e1 c2 e2 ...): ";
    cin >> p1;
    cout << "輸入 p2 (格式: n c1 e1 c2 e2 ...): ";
    cin >> p2;

    int choice;
    while (true) {
        cout << "\n========== 多項式功能選單 ==========\n";
        cout << "1. 顯示 p1 與 p2 (operator<<)\n";
        cout << "2. 測試複製建構子與指派運算子\n";
        cout << "3. 加法 p1 + p2\n";
        cout << "4. 減法 p1 - p2\n";
        cout << "5. 乘法 p1 * p2\n";
        cout << "6. 帶入 x 計算 p1 與 p2 的值 (Evaluate)\n";
        cout << "0. 離開程式\n";
        cout << "請選擇功能: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "輸入無效，請輸入數字！\n";
            continue;
        }

        switch (choice) {
        case 1:
            cout << "p1: " << p1 << "\n";
            cout << "p2: " << p2 << "\n";
            break;
        case 2: {
            Polynomial copyP1(p1);
            Polynomial assignP2;
            assignP2 = p2;
            cout << "複製建構 copyP1(p1): " << copyP1 << "\n";
            cout << "指派運算 assignP2 = p2: " << assignP2 << "\n";
            break;
        }
        case 3:
            cout << "p1 + p2 = " << (p1 + p2) << "\n";
            break;
        case 4:
            cout << "p1 - p2 = " << (p1 - p2) << "\n";
            break;
        case 5:
            cout << "p1 * p2 = " << (p1 * p2) << "\n";
            break;
        case 6: {
            float x;
            cout << "輸入 x 的值: ";
            cin >> x;
            cout << "p1(" << x << ") = " << p1.Evaluate(x) << "\n";
            cout << "p2(" << x << ") = " << p2.Evaluate(x) << "\n";
            break;
        }
        case 0:
            cout << "結束程式，回收可用空間...\n";
            Polynomial::freeAvail();
            return 0;
        default:
            cout << "沒有這個選項，請重新選擇！\n";
            break;
        }
    }
}