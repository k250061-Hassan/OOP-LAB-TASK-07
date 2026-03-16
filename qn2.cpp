#include <iostream>
#include <cmath>

using namespace std;

class Shape {
protected:
    string position;
    string color;
    double borderThickness;

public:
    Shape(string pos, string col, double border)
        : position(pos), color(col), borderThickness(border) {}

    virtual void draw() {
        cout << "Drawing a generic shape\n";
    }

    virtual double calculateArea() {
        return 0;
    }

    virtual double calculatePerimeter() {
        return 0;
    }
};


class Circle : public Shape {
private:
    double radius;

public:
    Circle(string pos, string col, double border, double r)
        : Shape(pos, col, border), radius(r) {}

    void draw() override {
        cout << "Drawing Circle at " << position << " with color " << color << endl;
    }

    double calculateArea() override {
        return 3.1416 * radius * radius;
    }

    double calculatePerimeter() override {
        return 2 * 3.1416 * radius;
    }
};


class Rectangle : public Shape {
private:
    double width, height;

public:
    Rectangle(string pos, string col, double border, double w, double h)
        : Shape(pos, col, border), width(w), height(h) {}

    void draw() override {
        cout << "Drawing Rectangle at " << position << " with color " << color << endl;
    }

    double calculateArea() override {
        return width * height;
    }

    double calculatePerimeter() override {
        return 2 * (width + height);
    }
};


class Triangle : public Shape {
private:
    double a, b, c;

public:
    Triangle(string pos, string col, double border, double s1, double s2, double s3)
        : Shape(pos, col, border), a(s1), b(s2), c(s3) {}

    void draw() override {
        cout << "Drawing Triangle at " << position << " with color " << color << endl;
    }

    double calculatePerimeter() override {
        return a + b + c;
    }

    double calculateArea() override {
        double s = calculatePerimeter() / 2;
        return sqrt(s * (s - a) * (s - b) * (s - c));  // Heron's Formula
    }
};

class Polygon : public Shape {
private:
    int sides;
    double sideLength;

public:
    Polygon(string pos, string col, double border, int s, double len)
        : Shape(pos, col, border), sides(s), sideLength(len) {}

    void draw() override {
        cout << "Drawing Polygon with " << sides << " sides at " << position << endl;
    }

    double calculatePerimeter() override {
        return sides * sideLength;
    }

    double calculateArea() override {
        cout << "Area formula depends on polygon type\n";
        return 0;
    }
};

int main() {

    Circle c("Center(5,5)", "Red", 2, 7);
    Rectangle r("TopLeft(0,0)", "Blue", 1.5, 10, 5);
    Triangle t("Point(2,3)", "Green", 1, 3, 4, 5);
    Polygon p("Origin", "Yellow", 1, 6, 4);

    cout << "\n--- Circle ---\n";
    c.draw();
    cout << "Area: " << c.calculateArea() << endl;
    cout << "Perimeter: " << c.calculatePerimeter() << endl;

    cout << "\n--- Rectangle ---\n";
    r.draw();
    cout << "Area: " << r.calculateArea() << endl;
    cout << "Perimeter: " << r.calculatePerimeter() << endl;

    cout << "\n--- Triangle ---\n";
    t.draw();
    cout << "Area: " << t.calculateArea() << endl;
    cout << "Perimeter: " << t.calculatePerimeter() << endl;

    cout << "\n--- Polygon ---\n";
    p.draw();
    cout << "Area: " << p.calculateArea() << endl;
    cout << "Perimeter: " << p.calculatePerimeter() << endl;

    return 0;
}