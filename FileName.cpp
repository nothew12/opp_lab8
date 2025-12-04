#include <iostream>
#include<Windows.h>
using namespace std;

class Triad {
protected:
    int a, b, c;

public:
    Triad(int a = 0, int b = 0, int c = 0) : a(a), b(b), c(c) {}

    
    virtual void increase() {
        a++; b++; c++;
    }

    virtual void print() const {
        cout << "Triad: " << a << " " << b << " " << c << endl;
    }


    virtual ~Triad() {}
};


class Time : public Triad {
public:
    Time(int h = 0, int m = 0, int s = 0) : Triad(h, m, s) {}


    void increase() override {
        c++;                
        if (c >= 60) { c = 0; b++; }
        if (b >= 60) { b = 0; a++; }
        if (a >= 24) { a = 0; }
    }

    
    void increaseSeconds(int p) {
        c += p;
        b += c / 60;
        c %= 60;
        a += b / 60;
        b %= 60;
        a %= 24;
    }

   
    void increaseMinutes(int p) {
        b += p;
        a += b / 60;
        b %= 60;
        a %= 24;
    }

    void print() const override {
        cout << "Час: "
            << (a < 10 ? "0" : "") << a << ":"
            << (b < 10 ? "0" : "") << b << ":"
            << (c < 10 ? "0" : "") << c << endl;
    }
};


void processTriad(Triad& obj) {
    cout << "Перед збільщенням : ";
    obj.print();

    obj.increase();

    cout << "ПІсля збільщення :  ";
    obj.print();
    cout << endl;
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    Triad t(1, 2, 3);
    Time tm(23, 59, 58);


    cout <<  " Демонстрація на Triad\n";
    processTriad(t);

    cout << " Демонстрація на Time (підстановка)\n";
    processTriad(tm);

    cout << " Додаткові методи Time\n";
    tm.print();
    tm.increaseSeconds(5);
    cout << "Після +5 секунд: ";
    tm.print();

    tm.increaseMinutes(3);
    cout << "Після +3 хвилини: ";
    tm.print();

    return 0;
}
