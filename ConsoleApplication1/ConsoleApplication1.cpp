#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Pub {
public:
    string title; int year;
    Pub(string t, int y) : title(t), year(y) {}
    virtual void print(int now) = 0;
    virtual ~Pub() {}
};

class Book : public Pub {
public:
    string author; int pages;
    Book(string t, int y, string a, int p) : Pub(t, y), author(a), pages(p) {}
    void print(int now) override {
        int age = now - year;
        cout << "Book: " << title << ", " << year << ", " << author << ", " << pages
            << ", Age: " << age << ", Rest: " << (age > 50 ? "Yes" : "No") << "\n";
    }
};

class Journal : public Pub {
public:
    int issue;
    Journal(string t, int y, int i) : Pub(t, y), issue(i) {}
    void print(int now) override {
        int age = now - year;
        cout << "Journal: " << title << ", " << year << ", Issue " << issue
            << ", Age: " << age << ", Rest: " << (age > 50 ? "Yes" : "No") << "\n";
    }
};

class Newspaper : public Pub {
public:
    string date;
    Newspaper(string t, int y, string d) : Pub(t, y), date(d) {}
    void print(int now) override {
        int age = now - year;
        cout << "Newspaper: " << title << ", " << year << ", " << date
            << ", Age: " << age << ", Rest: " << (age > 50 ? "Yes" : "No") << "\n";
    }
};

int main() {
    int now;
    cout << "Enter current year: ";
    cin >> now;

    vector<Pub*> lib;
    string type;
    while (cin >> type) {
        if (type == "Book") {
            string t, a; int y, p;
            cin.ignore(); getline(cin, t); cin >> y; cin.ignore();
            getline(cin, a); cin >> p; cin.ignore();
            lib.push_back(new Book(t, y, a, p));
        }
        else if (type == "Journal") {
            string t; int y, i;
            cin.ignore(); getline(cin, t); cin >> y >> i; cin.ignore();
            lib.push_back(new Journal(t, y, i));
        }
        else if (type == "Newspaper") {
            string t, d; int y;
            cin.ignore(); getline(cin, t); cin >> y; cin.ignore(); getline(cin, d);
            lib.push_back(new Newspaper(t, y, d));
        }
    }

    for (auto p : lib) p->print(now);
    for (auto p : lib) delete p;
}

class Operation {
public:
    virtual void input() = 0;
    virtual void compute() = 0;
    virtual void print() = 0;
    virtual string toString() = 0;
    virtual ~Operation() {}
};

class NumOp : public Operation {
    double* ops;
    int n;
    double res;
public:
    NumOp(int size) : n(size) { ops = new double[n]; }
    void input() override {
        cout << "Enter " << n << " numbers: ";
        for (int i = 0; i < n; i++) cin >> ops[i];
    }
    void compute() override {
        res = ops[0];
        for (int i = 1; i < n; i++) res += ops[i]; // просто додавання
    }
    void print() override {
        cout << "Result: " << res << "\n";
    }
    string toString() override {
        string s = "Num: ";
        for (int i = 0; i < n; i++) s += to_string(ops[i]) + " ";
        s += "= " + to_string(res);
        return s;
    }
    ~NumOp() { delete[] ops; }
};

class StrOp : public Operation {
    string* ops;
    int n;
    string res;
public:
    StrOp(int size) : n(size) { ops = new string[n]; }
    void input() override {
        cout << "Enter " << n << " strings:\n";
        for (int i = 0; i < n; i++) cin >> ops[i];
    }
    void compute() override {
        res = "";
        for (int i = 0; i < n; i++) res += ops[i];
    }
    void print() override {
        cout << "Result: " << res << "\n";
    }
    string toString() override {
        string s = "Str: ";
        for (int i = 0; i < n; i++) s += ops[i] + " ";
        s += "= " + res;
        return s;
    }
    ~StrOp() { delete[] ops; }
};

class MatOp : public Operation {
    int rows, cols;
    double** a;
    double** b;
    double** res;
public:
    MatOp(int r, int c) : rows(r), cols(c) {
        a = new double* [rows]; b = new double* [rows]; res = new double* [rows];
        for (int i = 0; i < rows; i++) {
            a[i] = new double[cols]; b[i] = new double[cols]; res[i] = new double[cols];
        }
    }
    void input() override {
        cout << "Matrix A:\n";
        for (int i = 0; i < rows; i++) for (int j = 0; j < cols; j++) cin >> a[i][j];
        cout << "Matrix B:\n";
        for (int i = 0; i < rows; i++) for (int j = 0; j < cols; j++) cin >> b[i][j];
    }
    void compute() override {
        for (int i = 0; i < rows; i++)
            for (int j = 0; j < cols; j++)
                res[i][j] = a[i][j] + b[i][j]; // просто додавання
    }
    void print() override {
        cout << "Result:\n";
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) cout << res[i][j] << " ";
            cout << "\n";
        }
    }
    string toString() override {
        string s = "Mat:\n";
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) s += to_string(res[i][j]) + " ";
            s += "\n";
        }
        return s;
    }
    ~MatOp() {
        for (int i = 0; i < rows; i++) { delete[] a[i]; delete[] b[i]; delete[] res[i]; }
        delete[] a; delete[] b; delete[] res;
    }
};

class Op {
public:
    virtual void in() = 0;
    virtual void calc() = 0;
    virtual void pr() = 0;
    virtual ~Op() {}
};

class Num : public Op {
    double* n;
    int s;
    double r;
public:
    Num(int x) { s = x; n = new double[s]; }
    void in() override {
        for (int i = 0; i < s; i++) cin >> n[i];
    }
    void calc() override {
        r = n[0];
        for (int i = 1; i < s; i++) r += n[i];
    }
    void pr() override { cout << r << "\n"; }
    ~Num() { delete[] n; }
};

class Str : public Op {
    string* n;
    int s;
    string r;
public:
    Str(int x) { s = x; n = new string[s]; }
    void in() override { for (int i = 0; i < s; i++) cin >> n[i]; }
    void calc() override { r = ""; for (int i = 0; i < s; i++) r += n[i]; }
    void pr() override { cout << r << "\n"; }
    ~Str() { delete[] n; }
};

class Mat : public Op {
    double** a; double** b; double** c;
    int r, cx;
public:
    Mat(int x, int y) { r = x; cx = y; a = new double* [r]; b = new double* [r]; c = new double* [r]; for (int i = 0; i < r; i++) { a[i] = new double[cx]; b[i] = new double[cx]; c[i] = new double[cx]; } }
    void in() override {
        for (int i = 0; i < r; i++) for (int j = 0; j < cx; j++) cin >> a[i][j];
        for (int i = 0; i < r; i++) for (int j = 0; j < cx; j++) cin >> b[i][j];
    }
    void calc() override { for (int i = 0; i < r; i++) for (int j = 0; j < cx; j++) c[i][j] = a[i][j] + b[i][j]; }
    void pr() override { for (int i = 0; i < r; i++) { for (int j = 0; j < cx; j++) cout << c[i][j] << " "; cout << "\n"; } }
    ~Mat() { for (int i = 0; i < r; i++) { delete[] a[i]; delete[] b[i]; delete[] c[i]; } delete[] a; delete[] b; delete[] c; }
};

class Transport {
protected:
    double load;
public:
    Transport(double l) : load(l) {}
    virtual void move() = 0;
    virtual bool canLoad(double w) = 0;
    virtual double capacity() = 0;
    virtual void print() = 0;
    virtual ~Transport() {}
};

class Truck : public Transport {
    double maxLoad;
public:
    Truck(double m, double l) : Transport(l), maxLoad(m) {}
    void move() override { cout << "Truck drives\n"; }
    bool canLoad(double w) override { return load + w <= maxLoad; }
    double capacity() override { return maxLoad; }
    void print() override { cout << "Truck: " << load << "/" << maxLoad << "\n"; }
};

class Plane : public Transport {
    double maxHeight, maxLoad;
public:
    Plane(double h, double m, double l) : Transport(l), maxHeight(h), maxLoad(m) {}
    void move() override { cout << "Plane flies\n"; }
    bool canLoad(double w) override { return load + w <= maxLoad; }
    double capacity() override { return maxLoad; }
    void print() override { cout << "Plane: " << load << "/" << maxLoad << " at " << maxHeight << "m\n"; }
};

class Ship : public Transport {
    double tonnage, maxLoad;
public:
    Ship(double t, double m, double l) : Transport(l), tonnage(t), maxLoad(m) {}
    void move() override { cout << "Ship sails\n"; }
    bool canLoad(double w) override { return load + w <= maxLoad; }
    double capacity() override { return maxLoad; }
    void print() override { cout << "Ship: " << load << "/" << maxLoad << " tons\n"; }
};