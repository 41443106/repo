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

| 測試案例 | 輸入矩陣A | 輸入矩陣B | A + B | A - B | A * B | 顯示A、B | 轉置矩陣 |結束程式|
|---------|----------|-----------|-------|-------|-------|---------|---------|--------|
| 測試一 | 3 3 3 1 0 3 0 2 4 1 2 8 | 3 3 4 0 1 1 2 0 9 1 1 10 2 1 3 | (A + B): 0 1 4 3 10 8 9 3 0 | (A - B): 0 -1 4 3 -10 8 -9 -3 0 | (A * B): 36 12 0 72 27 0 0 0 0 | Transpose A: Transpose: 0 3 0 0 0 0 4 8 0 Transpose B: Transpose: 0 0 9 1 10 3 0 0 0 | Matrix A: 0 0 4 3 0 8 0 0 0 Matrix B: 0 1 0 0 10 0 9  3 0 | 結束 |
| 測試二 | 2 3 3 0 0 1 0 2 2 1 1 3 | 3 2 3 0 1 4 1 0 5 2 1 1 | (A + B): 維度不合，無法進行加減法！ | (A - B): 維度不合，無法進行加減法！ | (A * B): 0 6 15 0 | Transpose A: Transpose: 1 0 0 3 2 0 Transpose B: Transpose: 0 5 0 4 0 1 | Matrix A: 1 0 2 0 3 0 Matrix B: 0 4 5 0 0 1 | 結束 |
| 測試三 | 3 3 2 0 1 5 2 0 -3 | 3 3 2 0 1 -5 1 2 4 | (A + B): 0 0 0 0 0 4 -3 0 0 | (A - B): 0 10 0 0 0 -4 -3 0 0 | (A * B): 0 0 20 0 0 0 0 15 0 | Transpose A: Transpose: 0 0 -3 5 0 0 0 0 0 Transpose B: Transpose: 0 0 0 -5 0 0 0 4 0 | Matrix A: 0 5 0 0 0 0 -3 0 0 Matrix B: 0 -5 0 0 0 4 0 0 0 | 結束 |
| 測試四 | 3 3 3 0 0 1 1 1 2 2 2 3 | 3 3 2 0 0 4 1 1 -2 | (A + B): 5 0 0 0 0 0 0 0 3 | (A - B): -3 0 0 0 4 0 0 0 3 | (A * B): 4 0 0 0 -4 0 0 0 0 | Transpose A:
Transpose: 1 0 0 0 2 0 0 0 3 Transpose B: Transpose: 4 0 0 0 -2 0 0 0 0 | Matrix A: 1 0 0 0 2 0 0 0 3 Matrix B: 4 0 0 0 -2 0 0 0 0 | 結束 |
| 測試五 | 4 4 4 3 2 9 1 3 6 2 1 4 0 3 2 | 4 4 5 3 1 7 2 3 6 0 2 9 1 3 6 2 1 3 | (A + B): 0 0 9 2 0 0 0 12 0 7 0 6 0 7 9 0 | (A - B): 0 0 -9 2 0 0 0 0 0 1 0 -6 0 -7 9 0 | (A * B): 0 14 0 0 0 42 0 0 0 0 0 24 0 27 0 54 | Transpose A: Transpose: 0 0 0 0 0 0 4 0 0 0 0 9 2 6 0 0 Transpose B: Transpose: 0 0 0 0 0 0 3 7 9 0 0 0 0 6 6 0 | Matrix A: 0 0 0 2 0 0 0 6 0 4 0 0 0 0 9 0 Matrix B: 0 0 9 0 0 0 0 6 0 3 0 6 0 7 0 0 | 結束 |

### 編譯與執行指令

```shell
$ g++ -std=c++17 -o sparse_matrix sparse_matrix.cpp
$ ./sparse_matrix
Matrix A:
4 4 4
3 2 9
1 3 6
2 1 4
0 3 2
Matrix B:
4 4 5
3 1 7
2 3 6
0 2 9
1 3 6
2 1 3

1. (A + B)
2. (A - B)
3. (A * B)
4. Transpose
5. Show A and B
0. Exit
Choose: 1
(A + B):
0 0 9 2
0 0 0 12
0 7 0 6
0 7 9 0

1. (A + B)
2. (A - B)
3. (A * B)
4. Transpose
5. Show A and B
0. Exit
Choose: 2
(A - B):
0 0 -9 2
0 0 0 0
0 1 0 -6
0 -7 9 0

1. (A + B)
2. (A - B)
3. (A * B)
4. Transpose
5. Show A and B
0. Exit
Choose: 3
(A * B):
0 14 0 0
0 42 0 0
0 0 0 24
0 27 0 54

1. (A + B)
2. (A - B)
3. (A * B)
4. Transpose
5. Show A and B
0. Exit
Choose: 4
Transpose A:
Transpose:
0 0 0 0
0 0 4 0
0 0 0 9
2 6 0 0
Transpose B:
Transpose:
0 0 0 0
0 0 3 7
9 0 0 0
0 6 6 0

1. (A + B)
2. (A - B)
3. (A * B)
4. Transpose
5. Show A and B
0. Exit
Choose: 5

Matrix A:
0 0 0 2
0 0 0 6
0 4 0 0
0 0 9 0
Matrix B:
0 0 9 0
0 0 0 6
0 3 0 6
0 7 0 0

1. (A + B)
2. (A - B)
3. (A * B)
4. Transpose
5. Show A and B
0. Exit
Choose: 0
Exit
```

### 結論

1. 程式能以含標頭節點`head`的環狀鏈結串列實作稀疏矩陣`Matrix`，並完成輸入輸出、複製建構子、指派運算子、解構子、加減乘與轉置功能。
2. 透過 rowlink() 與 collink()，在加減中如果有0，會自動省略，不占用位置。  
3. 透過 printDense() 與選單，可以清楚的選擇功能與列出稀疏矩陣。

## 申論及開發報告

**開發過程:**
1. 本次作業每個元件非零元素都透過`new matrix`建立，並在clearNodes()與解構子中一一的`delete`，避免記憶體未回收。
2. 在寫 insertNode() 時，同時維護 `rowLink` 與 `colLink` 兩條環狀串列，讓矩陣無論是依列輸出或是做加減乘運算，都能確保座標順序正確，且同座標的值會自動合併。
3. 在 main() 中保留了輸入 `Matrix A` 與 `Matrix B` 跟選單迴圈，並額外寫了 printDense() 與 const 的 printTranspose()，讓運算結果可以直接以二維矩陣格式印出檢查，方便檢查。

**心得:**
在這之中，我了解到如何用兩個指標 `rowLink` 與 `colLink`）把同一個節點同時串進列串列與行串列裡，相較於一般用二維陣列存整個矩陣，稀疏矩陣用鏈結串列只紀錄非零元素，在矩陣很大但資料很稀疏時能明顯節省記憶體。我也發現鏈結串列雖然省空間且插入彈性高，但在做 operator* 或 printDense() 時需要花比較多時間走訪節點，這讓我更了解資料結構裡 空間換時間 與 時間換空間 的取捨。
