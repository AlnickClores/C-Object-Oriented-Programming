#include <iostream>

class Circle {
    private:
    double radius;
    double pi = 3.14159;
    
    public:
    Circle(double radius) {
        this->radius = (radius > 0) ? radius : 0;
    }
    
    void calculateArea() {
        double area = 0;
        
        area = pi * (radius * radius);
        std::cout << "Area: " << area;
    }
    
    void calculateCircumference() {
        double circumference = 0;
        
        circumference = 2 * pi * radius;
        
        std::cout << "Circumference: " << circumference;
    }
};

int main() {
    Circle circle1(4);
    
    circle1.calculateArea();
    std::cout << "\n";
    circle1.calculateCircumference();

    return 0;
}
