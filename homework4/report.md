# 41443106

作業四

## 解題說明

1. 實作稀疏矩陣 Matrix 類別，每個節點包含 row、col、value、rowLink、colLink。
2. 完成題目要求的運算子多載、輸入輸出、加減乘與轉置功能。

### 解題策略

1. 先建立一個類別`MatrixNode`，包含`row`、`col`、`value`跟指標`rowlink`、`collink`。
2. 建立 `Matrix`類別，使用標頭節點`head`紀錄(`row`,`col`)，並分別以`rowlink`串接列、以`collink`串接行。
3. 建立 `insertNode`，在插入新節點時同步維護列串列與行串列，若已存在則插入至下個位置。
4. 以`operator>>` 與 `operator<<` 處理輸入輸出。
5. 使用複製建構子、指派運算子和解構子，讓矩陣不會用到同個節點。
6. 加法`operator+`、減法`operator-`與乘法`operator*`，依矩陣對應位置互相加減乘。
7. 轉置 `Transpose` 交換節點 `row` 與 `col`。
8. 寫出一個選單系統，可以方便的選用功能。

## 程式實作

以下為主要程式碼：

```cpp
#include <iostream>
using namespace std;

struct MatrixNode {
    int row;
    int col;
    int value;
    MatrixNode* rowLink; // right (同列下一個)
    MatrixNode* colLink; // down  (同行下一個)
    MatrixNode(int r = 0, int c = 0, int v = 0, MatrixNode* rl = nullptr, MatrixNode* cl = nullptr)
        : row(r), col(c), value(v), rowLink(rl), colLink(cl) {}
};

class Matrix {
private:
    int rows;
    int cols;
    MatrixNode* head;

    void initEmpty(int r = 0, int c = 0) {
        rows = r;
        cols = c;
        head = new MatrixNode(rows, cols, 0, nullptr, nullptr);
        head->rowLink = head;
        head->colLink = head;
    }

    void insertNode(int r, int c, int v) {
        if (v == 0) return;

        MatrixNode* prevR = head;
        MatrixNode* curR = head->rowLink;
        while (curR != head && (curR->row < r || (curR->row == r && curR->col < c))) {
            prevR = curR;
            curR = curR->rowLink;
        }
        if (curR != head && curR->row == r && curR->col == c) {
            curR->value += v;
            return;
        }

        MatrixNode* prevC = head;
        MatrixNode* curC = head->colLink;
        while (curC != head && (curC->col < c || (curC->col == c && curC->row < r))) {
            prevC = curC;
            curC = curC->colLink;
        }

        MatrixNode* node = new MatrixNode(r, c, v, curR, curC);
        prevR->rowLink = node;
        prevC->colLink = node;
    }

    void clearNodes() {
        if (!head) return;
        MatrixNode* cur = head->rowLink;
        while (cur != head) {
            MatrixNode* next = cur->rowLink;
            delete cur;
            cur = next;
        }
        head->rowLink = head;
        head->colLink = head;
    }

    Matrix addOrSub(const Matrix& b, int sign) const {
        Matrix res;
        if (rows != b.rows || cols != b.cols) {
            cout << "維度不合，無法進行加減法！\n";
            res.initEmpty(0, 0);
            return res;
        }

        res.initEmpty(rows, cols);
        MatrixNode* p = head->rowLink;
        MatrixNode* q = b.head->rowLink;

        while (p != head && q != b.head) {
            if (p->row < q->row || (p->row == q->row && p->col < q->col)) {
                res.insertNode(p->row, p->col, p->value);
                p = p->rowLink;
            }
            else if (q->row < p->row || (p->row == q->row && q->col < p->col)) {
                res.insertNode(q->row, q->col, sign * q->value);
                q = q->rowLink;
            }
            else {
                int sum = p->value + sign * q->value;
                if (sum != 0) {
                    res.insertNode(p->row, p->col, sum);
                }
                p = p->rowLink;
                q = q->rowLink;
            }
        }
        while (p != head) {
            res.insertNode(p->row, p->col, p->value);
            p = p->rowLink;
        }
        while (q != b.head) {
            res.insertNode(q->row, q->col, sign * q->value);
            q = q->rowLink;
        }
        return res;
    }

public:
    Matrix() {
        initEmpty(0, 0);
    }

    // (c) Copy Constructor
    Matrix(const Matrix& a) {
        initEmpty(a.rows, a.cols);
        for (MatrixNode* p = a.head->rowLink; p != a.head; p = p->rowLink) {
            insertNode(p->row, p->col, p->value);
        }
    }

    // (e) Destructor
    ~Matrix() {
        clearNodes();
        delete head;
        head = nullptr;
    }

    // (d) Assignment Operator
    const Matrix& operator=(const Matrix& a) {
        if (this != &a) {
            clearNodes();
            rows = a.rows;
            cols = a.cols;
            head->row = rows;
            head->col = cols;
            for (MatrixNode* p = a.head->rowLink; p != a.head; p = p->rowLink) {
                insertNode(p->row, p->col, p->value);
            }
        }
        return *this;
    }

    // (a) Input
    friend istream& operator>>(istream& is, Matrix& m) {
        int r, c, n;
        if (!(is >> r >> c >> n)) return is;

        m.clearNodes();
        m.rows = r;
        m.cols = c;
        m.head->row = r;
        m.head->col = c;

        for (int i = 0; i < n; ++i) {
            int row, col, val;
            is >> row >> col >> val;
            if (row < 0 || row >= r || col < 0 || col >= c) {
                cout << "索引超出範圍，已略過該筆資料！\n";
                continue;
            }
            if (val != 0) {
                m.insertNode(row, col, val);
            }
        }
        return is;
    }

    // (b) Output
    friend ostream& operator<<(ostream& os, const Matrix& m) {
        int count = 0;
        for (MatrixNode* p = m.head->rowLink; p != m.head; p = p->rowLink) {
            ++count;
        }
        os << m.rows << " " << m.cols << " " << count << "\n";
        for (MatrixNode* p = m.head->rowLink; p != m.head; p = p->rowLink) {
            os << p->row << " " << p->col << " " << p->value << "\n";
        }
        return os;
    }

    // (f) Addition
    Matrix operator+(const Matrix& b) const {
        return addOrSub(b, +1);
    }

    // (g) Subtraction
    Matrix operator-(const Matrix& b) const {
        return addOrSub(b, -1);
    }

    // (h) Multiplication
    Matrix operator*(const Matrix& b) const {
        Matrix res;
        if (cols != b.rows) {
            cout << "維度不合，無法進行乘法！\n";
            res.initEmpty(0, 0);
            return res;
        }

        res.initEmpty(rows, b.cols);
        for (MatrixNode* p = head->rowLink; p != head; p = p->rowLink) {
            for (MatrixNode* q = b.head->rowLink; q != b.head; q = q->rowLink) {
                if (p->col == q->row) {
                    res.insertNode(p->row, q->col, p->value * q->value);
                }
            }
        }
        return res;
    }

    // (i) Transpose
    Matrix Transpose() const {
        Matrix res;
        res.initEmpty(cols, rows);
        for (MatrixNode* p = head->rowLink; p != head; p = p->rowLink) {
            res.insertNode(p->col, p->row, p->value);
        }
        return res;
    }

    void printTranspose() const {
        const Matrix t = Transpose(); // 呼叫原有的 const Transpose()
        cout << "Transpose:\n";
        t.printDense();
    }


    void printDense() const {
        if (rows == 0 || cols == 0) return;
        MatrixNode* p = head->rowLink;
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j) {
                if (p != head && p->row == i && p->col == j) {
                    cout << p->value << (j + 1 == cols ? "" : " ");
                    p = p->rowLink;
                }
                else {
                    cout << 0 << (j + 1 == cols ? "" : " ");
                }
            }
            cout << "\n";
        }
    }
};

int main() {
    Matrix A, B;

    cout << "Matrix A:\n";
    cin >> A;
    cout << "Matrix B:\n";
    cin >> B;

    int choice;
    while (true) {
        cout << "\n1. (A + B)\n";
        cout << "2. (A - B)\n";
        cout << "3. (A * B)\n";
        cout << "4. Transpose\n";
        cout << "5. Show A and B\n";
        cout << "0. Exit\n";
        cout << "Choose: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "輸入無效，請輸入數字！\n";
            continue;
        }

        switch (choice) {
        case 1:
            cout << "(A + B):\n";
            (A + B).printDense();
            break;
        case 2:
            cout << "(A - B):\n";
            (A - B).printDense();
            break;
        case 3:
            cout << "(A * B):\n";
            (A * B).printDense();
            break;
        case 4:
            cout << "Transpose A:\n";
            A.printTranspose();
            cout << "Transpose B:\n";
            B.printTranspose();
            break;
        case 5:
            cout << "\nMatrix A:\n";
            A.printDense();
            cout << "Matrix B:\n";
            B.printDense();
            break;
        case 0:
            cout << "Exit\n";
            return 0;
        default:
            cout << "沒有這個選項！\n";
            break;
        }
    }
}
```

## 效能分析

**時間複雜度**：

1. MatrixNode: $O(1)$，僅配置 `row`、`col`、`value` 與 `rowlink`、`collink`。
2. initEmpty(int r, int c): $O(1)$，配置 1 個 head 節點並將 `rowLink` 與 `colLink` 指回自己。
3. insertNode(int r, int c, int v): $O(t)$，需分別沿 `rowLink` 與 `colLink` 尋找插入位置並維護排序。
4. clearNodes(): $O(t)$，沿 rowLink 走訪並 delete 全部 $t$ 個非零節點。
5. addOrSub(const Matrix& b, int sign): $O((tA + tB) * t.res)$，雙指標同步走訪兩矩陣，每次呼叫 `insertNode` 插入結果串列。
6. Matrix(): $O(1)$，呼叫 initEmpty(0, 0)。
7. Matrix(const Matrix& a): $O(t^2A)$，走訪 $a$ 的 $tA$ 個節點並逐一呼叫 `insertNode`。
8. ~Matrix(): $O(t)$，呼叫 clearNodes() 後再 delete `head`。
9. operator=(const Matrix& a): $O(t.old + t^2A)$，先清除舊節點再逐一複製 $a$ 的節點。
10. operator>>(istream& is, Matrix& m): $O(t.old + n * t)$，先清除舊節點，再讀入 $n$ 筆三元組並呼叫 `insertNode`。
11. operator<<(ostream& os, const Matrix& m): $O(t)$，走訪串列兩次，一次計算非零項數 count，一次輸出各三元組。
12. operator+(const Matrix& b): $O((tA + tB) * t.res)$，呼叫 addOrSub(b, +1)。
13. operator+(const Matrix& b): $O((tA + tB) * t.res)$，呼叫 addOrSub(b, -1)。
14. operator*(const Matrix& b): $O(tA * tB * t.res)$，雙層迴圈走訪兩矩陣的非零節點，符合 `p->col` == `q->row` 時呼叫 `insertNode` 累加。
15. Transpose(): $O(t^2)$，走訪全部 $t$ 個非零節點，交換 (row, col) 後呼叫 `insertNode`。
16. printDense(): $O(r * c + t)$，以雙層迴圈對應矩陣座標並同步推進指標 p。
17. printTranspose(): $O(t^2 + r * c)$，呼叫 Transpose() 後再執行 printDense()。
18. main(): $O(tA^2 + tB^2 + Q * C.op)$，其中 $Q$ 為選單操作次數、C.op 為該次操作之時間複雜度。
   
**空間複雜度**：

1. MatrixNode: $O(1)$，固定配置節點資料與指標空間。
2. initEmpty(int r, int c): $O(1)$，配置 1 個 head 節點。
3. insertNode(int r, int c, int v): $O(1)$，配置 1 個新節點並使用固定數量的走訪指標。
4. clearNodes(): $O(1)$，僅使用 `cur` 與 `next` 兩個暫存指標釋放節點。
5. addOrSub(const Matrix& b, int sign): $O(tA + tB)$，建立結果矩陣 `res`，最多容納 tA + tB 個非零節點。
6. Matrix(): $O(1)$，配置 1 個標頭節點。
7. Matrix(const Matrix& a): $O(tA)$，配置 tA 個新節點儲存複製內容。
8. ~Matrix(): $O(1)$，釋放原有節點記憶體。
9. operator=(const Matrix& a): $O(tA)$，釋放舊空間後配置 tA 個新節點。
10. operator>>(istream& is, Matrix& m): $O(t.valid)$，依讀入的有效非零筆數。
11. operator<<(ostream& os, const Matrix& m): $O(1)$，使用 count 與走訪指標 p。
12. operator+(const Matrix& b): $O(tA + tB)$，回傳新矩陣物件 `res`。
13. operator-(const Matrix& b): $O(tA + tB)$，回傳新矩陣物件 `res`。
14. operator*(const Matrix& b): $O(tA * tB)$，結果矩陣 `res` 最多容納展開後的非零乘積項。
15. Transpose(): $O(t)$，建立並回傳含 $t$ 個節點的轉置矩陣。
16. printDense(): $O(1)$，使用指標 p 與迴圈變數 i、j。
17. printTranspose(): $O(t)$，函式內建立暫存轉置矩陣 t 並輸出。
18. main(): $O(tA + tB + S.op)$，儲存 A、B 兩矩陣以及單次選單運算產生的暫存矩陣空間 S.op。

## 測試與驗證

### 測試案例

| 測試案例 | 輸入多項式p1 | 輸入多項式p2 | 顯示p1、p2 | 測試複製建構子跟指派運算子 | p1 + p2 | p1 - p2 |p1 * p2 | 計算 p1(x) p2(x)|結束程式|
|---------|-------------|--------------|-----------|--------------------------|---------|---------|--------|----------------|--------|
| 測試一 | 3 3 2 2 1 1 0 | 2 3 4 5 2 | p1: 3 3 2 2 1 1 0 p2: 2 3 4 5 2 | 複製建構 copyP1(p1): 3 3 2 2 1 1 0 指派運算 assignP2 = p2: 2 3 4 5 2 | p1 + p2 = 4 3 4 8 2 2 1 1 0 | p1 - p2 = 4 -3 4 -2 2 2 1 1 0 | p1 * p2 = 5 9 6 6 5 18 4 10 3 5 2 | 輸入 x 的值: 5 p1(5) = 86 p2(5) = 2000 | 結束 |
| 測試二 | 4 3 5 2 3 1 2 6 0 | 1 3 7 | p1: 4 3 5 2 3 1 2 6 0 p2: 1 3 7 | 複製建構 copyP1(p1): 4 3 5 2 3 1 2 6 0 指派運算 assignP2 = p2: 1 3 7 | p1 + p2 = 5 3 7 3 5 2 3 1 2 6 0 | p1 - p2 = 5 -3 7 3 5 2 3 1 2 6 0 | p1 * p2 = 4 9 12 6 10 3 9 18 7 | 輸入 x 的值: 3 p1(3) = 798 p2(3) = 6561 | 結束 |
| 測試三 | 2 3 2 4 5 | 2 4 3 5 6 | p1: 2 3 2 4 5 p2: 2 4 3 5 6 | 複製建構 copyP1(p1): 2 3 2 4 5 指派運算 assignP2 = p2: 2 4 3 5 6 | p1 + p2 = 4 4 3 5 6 3 2 4 5 |  p1 - p2 = 4 -4 3 -5 6 3 2 4 5 | p1 * p2 = 3 20 11 31 8 12 5 | 輸入 x 的值: 5 p1(5) = 12575 p2(5) = 78625 | 結束 |
| 測試四 | 2 56 10 22 8 | 2 83 19 46 8 | p1: 2 56 10 22 8 p2: 2 83 19 46 8 | 複製建構 copyP1(p1): 2 56 10 22 8 指派運算 assignP2 = p2: 2 83 19 46 8 | p1 + p2 = 3 83 19 56 10 68 8 | p1 - p2 = 3 -83 19 56 10 -24 8 | p1 * p2 = 4 4648 29 1826 27 2576 18 1012 16 | 輸入 x 的值: 2 p1(2) = 62976 p2(2) = 4.35277e+07 | 結束 |
| 測試五 | 5 4 4 6 3 7 2 8 1 9 0 | 4 99 3 46 2 13 1 28 0 | p1: 5 4 4 6 3 7 2 8 1 9 0 p2: 4 99 3 46 2 13 1 28 0 | 複製建構 copyP1(p1): 5 4 4 6 3 7 2 8 1 9 0 指派運算 assignP2 = p2: 4 99 3 46 2 13 1 28 0 | p1 + p2 = 5 4 4 105 3 53 2 21 1 37 0 | p1 - p2 = 5 4 4 -93 3 -39 2 -5 1 -19 0 | p1 * p2 = 8 396 7 778 6 1021 5 1304 4 1518 3 714 2 341 1 252 0 | 輸入 x 的值: 17 p1(17) = 365730 p2(17) = 499930 | 結束 |

### 編譯與執行指令

```shell
$ g++ -std=c++17 -o circlelink circlelink.cpp
$ ./circlelink
輸入 p1 (格式: n c1 e1 c2 e2 ...): 2 3 2 4 5
輸入 p2 (格式: n c1 e1 c2 e2 ...): 2 4 3 5 6

========== 多項式功能選單 ==========
1. 顯示 p1 與 p2 (operator<<)
2. 測試複製建構子與指派運算子
3. 加法 p1 + p2
4. 減法 p1 - p2
5. 乘法 p1 * p2
6. 帶入 x 計算 p1 與 p2 的值 (Evaluate)
0. 離開程式
請選擇功能: 1
p1: 2 3 2 4 5
p2: 2 4 3 5 6

========== 多項式功能選單 ==========
1. 顯示 p1 與 p2 (operator<<)
2. 測試複製建構子與指派運算子
3. 加法 p1 + p2
4. 減法 p1 - p2
5. 乘法 p1 * p2
6. 帶入 x 計算 p1 與 p2 的值 (Evaluate)
0. 離開程式
請選擇功能: 2
複製建構 copyP1(p1): 2 3 2 4 5
指派運算 assignP2 = p2: 2 4 3 5 6

========== 多項式功能選單 ==========
1. 顯示 p1 與 p2 (operator<<)
2. 測試複製建構子與指派運算子
3. 加法 p1 + p2
4. 減法 p1 - p2
5. 乘法 p1 * p2
6. 帶入 x 計算 p1 與 p2 的值 (Evaluate)
0. 離開程式
請選擇功能: 3
p1 + p2 = 4 4 3 5 6 3 2 4 5

========== 多項式功能選單 ==========
1. 顯示 p1 與 p2 (operator<<)
2. 測試複製建構子與指派運算子
3. 加法 p1 + p2
4. 減法 p1 - p2
5. 乘法 p1 * p2
6. 帶入 x 計算 p1 與 p2 的值 (Evaluate)
0. 離開程式
請選擇功能: 4
p1 - p2 = 4 -4 3 -5 6 3 2 4 5

========== 多項式功能選單 ==========
1. 顯示 p1 與 p2 (operator<<)
2. 測試複製建構子與指派運算子
3. 加法 p1 + p2
4. 減法 p1 - p2
5. 乘法 p1 * p2
6. 帶入 x 計算 p1 與 p2 的值 (Evaluate)
0. 離開程式
請選擇功能: 5
p1 * p2 = 3 20 11 31 8 12 5

========== 多項式功能選單 ==========
1. 顯示 p1 與 p2 (operator<<)
2. 測試複製建構子與指派運算子
3. 加法 p1 + p2
4. 減法 p1 - p2
5. 乘法 p1 * p2
6. 帶入 x 計算 p1 與 p2 的值 (Evaluate)
0. 離開程式
請選擇功能: 6
輸入 x 的值: 5
p1(5) = 12575
p2(5) = 78625

========== 多項式功能選單 ==========
1. 顯示 p1 與 p2 (operator<<)
2. 測試複製建構子與指派運算子
3. 加法 p1 + p2
4. 減法 p1 - p2
5. 乘法 p1 * p2
6. 帶入 x 計算 p1 與 p2 的值 (Evaluate)
0. 離開程式
請選擇功能: 0
結束程式
```

### 結論

1. 程式能以含標頭節點的環狀鏈結串列實作 ChainNode、Chain、ChainIterator 與 Polynomial，並完成輸入輸出、複製建構子、指派運算子、解構子、加減乘與 Evaluate 功能。
2. 透過 Begin() 與 End() 走訪環狀串列，可以標頭節點作為走訪結束條件。  
3. 輸入多項式時必需依指數遞減順序輸入，不然無法排序，且同類項相加或相減為 0 時會自動略去不列入項數。

## 申論及開發報告

**開發過程:**
1. 本次作業用含標頭節點的環狀鏈結串列，節點建立與回收由 new 與 delete 處理，在 clear() 與解構子中逐一釋放節點並將標頭節點指回自己。
2. 做 ChainIterator 時，搭配 Begin() 與 End()，讓 Polynomial 的輸入輸出、加減乘與求值都可以透過迭代器走訪串列，迭代器也可節省記憶體，不用浪費不必要的空間。
3. 加法、減法與乘法皆處理了同指數合併與係數為 0 就消去，並透過 while 迴圈與 switch 選單讓各項功能可重複測試。

**心得:**
在這之中，我了解到除了使用陣列，還可以用環狀串列來代表一串數字，相較陣列，串列可以直接在中間穿插數字，不需要像陣列一樣在插入或刪除時搬動整排資料，或是陣列不夠大還要擴充。在使用標頭節點並繞成環狀時，雖然不向陣列一樣可以跳著抓資料，但可以更清楚的知道現在是否在最尾部。此外還學習到了使用運算子多載，不用像之前寫C = A.Add(B)，可以直接A+B就好，像是一般在算數學一樣，也可以讓程式碼更精簡。
