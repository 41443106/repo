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
