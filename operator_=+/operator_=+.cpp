#include <iostream>
#include <cmath>
using namespace std;

class Point {
    int x, y;
public:
    Point() : x(0), y(0) {}
    Point(int x, int y) : x(x), y(y) {}
    Point(const Point& other) : x(other.x), y(other.y) {}
    Point(Point&& other) noexcept : x(other.x), y(other.y) { other.x = 0; other.y = 0; }
    Point& operator=(const Point& other) {
        if (this != &other) { x = other.x; y = other.y; }
        return *this;
    }
    Point& operator=(Point&& other) noexcept {
        if (this != &other) { x = other.x; y = other.y; other.x = 0; other.y = 0; }
        return *this;
    }
    Point& operator++() { ++x; ++y; return *this; }
    Point operator++(int) { Point tmp(*this); ++(*this); return tmp; }
    Point& operator--() { --x; --y; return *this; }
    Point operator--(int) { Point tmp(*this); --(*this); return tmp; }
    bool operator<(const Point& other) const { return distance() < other.distance(); }
    bool operator>(const Point& other) const { return distance() > other.distance(); }
    bool operator!() { x = -x; y = -y; return true; }
    double distance() const { return sqrt(x * x + y * y); }
    void Print() const { cout << "(" << x << ", " << y << ")"; }
};

class Vector {
    Point* points;
    int countPoint;
public:
    Vector() : points(nullptr), countPoint(0) {}
    Vector(const Vector& other) : countPoint(other.countPoint) {
        points = new Point[countPoint];
        for (int i = 0; i < countPoint; i++) points[i] = other.points[i];
    }
    Vector(Vector&& other) noexcept : points(other.points), countPoint(other.countPoint) {
        other.points = nullptr; other.countPoint = 0;
    }
    ~Vector() { delete[] points; }
    Vector& operator=(const Vector& other) {
        if (this != &other) {
            delete[] points;
            countPoint = other.countPoint;
            points = new Point[countPoint];
            for (int i = 0; i < countPoint; i++) points[i] = other.points[i];
        }
        return *this;
    }
    Vector& operator=(Vector&& other) noexcept {
        if (this != &other) {
            delete[] points;
            points = other.points;
            countPoint = other.countPoint;
            other.points = nullptr; other.countPoint = 0;
        }
        return *this;
    }
    void Add(const Point& p) {
        Point* newArr = new Point[countPoint + 1];
        for (int i = 0; i < countPoint; i++) newArr[i] = points[i];
        newArr[countPoint] = p;
        delete[] points;
        points = newArr;
        countPoint++;
    }
    void Print() const {
        cout << "Vector contains " << countPoint << " points:\n";
        for (int i = 0; i < countPoint; i++) {
            points[i].Print();
            cout << "\n";
        }
    }
};

int main() {
    Point p1(3, 4), p2(1, 1);
    ++p1; p2--; !p2;
    Vector v;
    v.Add(p1);
    v.Add(p2);
    v.Print();
    Vector v2 = v;
    v2.Print();
    Vector v3 = move(v);
    v3.Print();
}