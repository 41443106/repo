# 41443106

作業三

## 解題說明

1. 實作 Polynomial 類別及其抽象資料型別，並改以含標頭檔的環狀串列表示此多項式。
2. 依序實作 ChainNode、Chain、ChainIterator 與 Polynomial 類別模板，並完成題目要求的輸入輸出、複製建構子、指派運算子、解構子、加減乘與求值功能。

### 解題策略

1. 先建立一個類別`Term`，包含`coef`、`exp`跟指標`link`。
2. 建立 `ChainNode<T>` 、`ChainIterator<T>` 與 `Chain<T>`，並使用標頭節點`header`變成環狀串列。
3. `Begin`代表頭，`End`代表尾，用迭代走訪每個串列。
4. 以`operator>>` 與 `operator<<` 處理輸入輸出
5. 使用複製建構子、指派運算子和解構子，讓多項式不會用到同個節點。
6. 加法`operator+`、減法`operator-`與乘法`operator*`，加減法依指數大小同步走訪並合併同類項（係數為 0 則不保留）；乘法將兩多項式各項相乘後插入結果串列並合併同類項。
7. Eval計算x帶進去之後的值為多少，再相加起來。
8. 寫出一個選單系統，可以方便的選用功能。

## 程式實作

以下為主要程式碼：

```cpp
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
            tail->link = new ChainNode<T>(p->data, header);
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
            tail->link = new ChainNode<T>(p->data, header);
            tail = tail->link;
        }
        return *this;
    }

    void clear() {
        ChainNode<T>* curr = header->link;
        while (curr != header) {
            ChainNode<T>* next = curr->link;
            delete curr;
            curr = next;
        }
        header->link = header;
    }

    void append(const T& d) {
        ChainNode<T>* last = header;
        while (last->link != header) {
            last = last->link;
        }
        last->link = new ChainNode<T>(d, header);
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
};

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
            cout << "結束程式\n";
            return 0;
        default:
            cout << "沒有這個選項，請重新選擇！\n";
            break;
        }
    }
}
```

## 效能分析

**時間複雜度**：

1. Term: $O(1)$ 不包含任何演算法或迴圈，只有在被建立時配置記憶體。
2. ChainNode(const T& d = T(), ChainNode<T>* l = nullptr): $O(1)$ 配置 data 與 link 記憶體。
3. ChainIterator(ChainNode<T>* curr = nullptr, ChainNode<T>* hdr = nullptr): $O(1)$ 配置 current 跟 header 記憶體。
4. operator*() const: $O(1)$ 直接回傳 current->data 。
5. operator->() const: $O(1)$ 直接回傳 &(current->data)。
6. operator++(): $O(1)$ 指標往前移一步。
7. operator++(int): $O(1)$ 指標往前移一步。
8. operator==(const ChainIterator<T>& rhs) const: $O(1)$ 直接回傳判斷`current == rhs.current`。
9. operator!=(const ChainIterator<T>& rhs) const: $O(1)$ 直接回傳判斷`current != rhs.current`。
10. Chain(): $O(1)$ 配置一個 header 節點並指向自己。
11. Chain(const Chain<T>& other): $O(m)$ 走訪 other 的 m 個節點並逐一 new 複製。
12. ~Chain(): $O(n)$ 呼叫 clear() 釋放 n 個節點，再加上 delete header。
13. operator=(const Chain<T>& other): $O(n + m)$ 先 clear() 釋放原本 $n$ 個節點，再複製 other 的 $m$ 個節點。
14. clear(): $O(n)$ 走訪並 delete 串列中全部 n 個有效節點。
15. append(const T& d): $O(n)$ 每次需從 header 走到目前尾端再接上新節點。
16. Begin() 跟 Begin() const: $O(1)$
17. End() 跟 End() const: $O(1)$
18. insertTerm(int c, int e)： $O(k)$ 需走訪目前結果串列 k 個節點建立 temp，最後再透過 poly = temp 複製回來。
19. Polynomial(): $O(1)$ 呼叫 `Chain<Term>`()。
20. Polynomial(const Polynomial& a): $O(m)$ 呼叫 `Chain<Term>(a.poly)` 複製 m 項。
21. ~Polynomial(): $O(n)$ 呼叫 `~Chain<Term>()` 釋放 n 個節點與標頭節點。
22. operator=(const Polynomial& a): $O(n + m)$ 呼叫 poly = a.poly。
23. operator>>(istream& is, Polynomial& x): $O(n.old + N)$ 其中 n_old 為原本串列項數、N 為輸入項數，先 clear() 舊資料，再讀入 N 項並逐一append。
24. operator<<(ostream& os, const Polynomial& x): $O(n)$ 走訪串列兩次：第一次算項數，第二次輸出每項 coef 與 exp。
25. operator+(const Polynomial& b) const: $O(n + m)$ 雙迭代器同步走訪 *this 與 b 各一次，加上剩餘項次走訪。
26. operator-(const Polynomial& b) const: $O(n + m)$ 與加法相同，同步走訪兩串列各一次。
27. operator*(const Polynomial& b) const: $O(n * m * k)$ 雙層迴圈共 n * m 次，每次呼叫 insertTerm 需走訪約k個節點並重建結果串列。
28. Evaluate(float x) const: $O(n * log |exp.max|)$ 或 $O(n)$ 視 std::pow 實作而定，走訪 n 個項次並累加。
29. main(): $O(nA + nB + Q * C.op)$ nA、n_B 為初始輸入項數，Q 為選單操作次數，C.op 為每次所選功能的時間複雜度。
   
**空間複雜度**：
1. Term: $O(1)$ 固定配置 coef、exp 與 link 指標的記憶體空間，不隨資料量增加。
2. ChainNode(const T& d = T(), ChainNode* l = nullptr): $O(1)$ 單一節點只配置 data 與 link 的空間。
3. ChainIterator(ChainNode* curr = nullptr, ChainNode* hdr = nullptr): $O(1)$ 配置 current 與 header 記憶體。
4. operator*() const: $O(1)$ 直接回傳參考。
5. operator->() const: $O(1)$ 直接回傳指標。
6. operator++(): $O(1)$ 修改原有指標位置，無使用額外記憶體。
7. operator++(int): $O(1)$ 建立一份暫存迭代器 temp 回傳，佔用常數空間。
8. operator==(const ChainIterator& rhs) const: $O(1)$ 回傳布林比較結果。
9. operator!=(const ChainIterator& rhs) const: $O(1)$ 回傳布林比較結果。
10. Chain(): $O(1)$ 配置 1 個 header 標頭節點的固定空間。
11. Chain(const Chain& other): $O(m)$ 需額外配置 m 個新節點來複製 other 的內容。
12. ~Chain(): $O(1)$ 使用 curr 與 next 兩個刪除原有數字。
13. operator=(const Chain& other): $O(m)$ 釋放舊節點後需重新配置 m 個新節點儲存複製資料。
14. clear(): $O(1)$ 僅使用 curr 與 next 兩個暫存指標走訪並釋放記憶體。
15. append(const T& d): $O(1)$ 每次宣告 1 new 新節點與使用 1 個走訪指標 last。
16. Begin() 跟 Begin() const: $O(1)$ 回傳 1 物件。
17. End() 跟 End() const: $O(1)$ 回傳 1 物件。
18. insertTerm(int c, int e): $O(k)$ 需建立暫存串列 temp 存放約 k 個節點，再 poly=temp 。
19. Polynomial(): $O(1)$ 呼叫 `Chain<Term>()`，配置 1 標頭節點空間。
20. Polynomial(const Polynomial& a): $O(m)$ 呼叫 `Chain<Term>(a.poly)`，配置 m 個節點複製多項式項次。
21. ~Polynomial(): $O(1)$ 呼叫 `~Chain<Term>()` 釋放原有記憶體。
22. operator=(const Polynomial& a): $O(m)$ 呼叫 poly = a.poly，需配置 m 個節點儲存複製的多項式。
23. operator>>(istream& is, Polynomial& x): $O(N.valid)$ 依讀入的係數非零有效項數 N.valid 配置對應數量的串列節點。
24. operator<<(ostream& os, const Polynomial& x): $O(1)$ 使用計數變數 count 與迭代器走訪輸出，無額外配置節點。
25. operator+(const Polynomial& b) const: $O(n + m)$ 需建立新多項式物件 res 儲存相加結果，最多包含 n + m 個非零節點。
26. operator-(const Polynomial& b) const: $O(n + m)$ 需建立新多項式物件 res 儲存相減結果，最多包含 n + m 個非零節點。
27. operator*(const Polynomial& b) const: $O(n * m)$ 結果多項式 res 與內部暫存串列最多需容納展開後的各乘積項節點。

## 測試與驗證

### 測試案例

| 測試案例 | 輸入多項式A | 輸入多項式B | 顯示A、B | A + B | A * B | 計算 A(x)| 計算 B(x)|結束程式|
|---------|------------|------------|----------|-------|-------|----------|---------|--------|
| 測試一 | 3 3 2 2 1 1 0 | 2 3 3 2 1 | A=3x^2+2x+1 B=3x^3+2x | A + B =3x^3+3x^2+4x+1 | A * B =9x^5+6x^4+9x^3+4x^2+2x | 輸入x:3 A(3)=34 | 輸入x:4 A(4)=200 | 結束 |
| 測試二 | 4 4 4 3 2 8 1 3 0 | 2 9 4 7 1 | A=4x^4+3x^2+8x+3 B=9x^4+7x | A + B =13x^4+3x^2+15x+3 | A * B =36x^8+27x^6+100x^5+27x^4+21x^3+56x^2+21x| 輸入x:3 A(3)=378 | 輸入x:6 A(6)=11706 | 結束 |
| 測試三 | 2 3 5 9 4 | 3 4 8 9 5 6 4    | A=3x^5+9x^4 B=4x^8+9x^5+6x^4 | A + B =4x^8+12x^5+15x^4 | A * B =12x^13+36x^12+27x^10+99x^9+54x^8 | 輸入x:6 A(6)=34992 | 輸入x:4 A(4)=272896 | 結束 |
| 測試四 | 3 6 2 8 1 4 0 | 3 2 6 1 8 0 4 | A=6x^2+8x+4 B=2x^6+1x^8 | A + B =2x^6+1x^8+6x^2+8x+4 | A * B =6x^10+8x^9+16x^8+16x^7+8x^6 | 輸入x:2 A(2)=44 | 輸入x:4 A(4)=73728 | 結束 |
| 測試五 | 3 3 2 2 1 1 0 | 3 1 0 2 1 3 2 | A=3x^2+2x+1 B=1+2x+3x^2 | A + B =3x^2+2x+2+2x+3x^2 | A * B =9x^4+12x^3+10x^2+4x+1 | 輸入x:5 A(5)=86 | 輸入x:4 A(4)=57|   結束|

### 編譯與執行指令

```shell
$ g++ -std=c++17 -o polynomial polynomial.cpp
$ ./polynomial
輸入格式:項數 係數 指數 係數 指數..
ex: 3x^2 + 2x + 1: 3 3 2 2 1 1 0
輸入A多項式: 3 3 2 2 1 1 0
輸入B多項式: 2 3 3 2 1
============ Polynomial 選單 ============
1. 顯示A、B
2. A + B
3. A * B
4. 計算 A(x)
5. 計算 B(x)
0. 結束程式
選擇:1
A =3x^2+2x+1
B =3x^3+2x
============ Polynomial 選單 ============
1. 顯示A、B
2. A + B
3. A * B
4. 計算 A(x)
5. 計算 B(x)
0. 結束程式
選擇:2
A + B =3x^3+3x^2+4x+1
============ Polynomial 選單 ============
1. 顯示A、B
2. A + B
3. A * B
4. 計算 A(x)
5. 計算 B(x)
0. 結束程式
選擇:3
A * B =9x^5+6x^4+9x^3+4x^2+2x
============ Polynomial 選單 ============
1. 顯示A、B
2. A + B
3. A * B
4. 計算 A(x)
5. 計算 B(x)
0. 結束程式
選擇:4
輸入x:3
A(3) =34
============ Polynomial 選單 ============
1. 顯示A、B
2. A + B
3. A * B
4. 計算 A(x)
5. 計算 B(x)
0. 結束程式
選擇:5
輸入x:4
A(4) =200
============ Polynomial 選單 ============
1. 顯示A、B
2. A + B
3. A * B
4. 計算 A(x)
5. 計算 B(x)
0. 結束程式
選擇:0
結束程式
```

### 結論

1. 程式能顯示A和B跟算出A和B的加、乘和計算x帶進去的數。  
2. 在A、B多項式都是降冪的情況下，程式會成功的算出值;但是是升冪，就沒辦粉順利執行Add。  
3. 測試案例涵蓋了多種情況(升冪與降冪)，驗證程式還是有些問題。

## 申論及開發報告

**開發過程:**
1. 陣列一開始沒使用動態陣列，導致一開始就預設很大，如果只使用四五個空間，就會很浪費記憶體空間，又或是長度超過原本的陣列，就會需要擴大陣列的空間，所以我使用了動態擴大陣列的寫法，並且把資料一起複製過去。
2. 在加法的部分，必須同個指數加同個指數，如果遇到零項的指數，就須要跳過他，還要把另一個多項式沒加到的數放到加完之後的多項式裡，這樣才能輸出正確的結果。
3. 乘法是使用雙迴圈，可以跑遍整個多項式，以防漏掉，也直接使用Add函數，把同樣的指數加在一起。

**心得:**
在這之中，我了解了如何使用建構子跟類別的使用方法，並且在宣告時就直接完成初始的容量配置，之後如果需要更大的空間，在進行擴建。同時使用frined，讓polynomial也擁有coef跟exp。
面對不確定的項數，透過手動放大兩倍`(capacity *= 2)`，在釋放記憶體`(delete [])`，就可以有效的節省記憶體空間。
