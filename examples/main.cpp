#include "edu_turtle.hpp"

using namespace edu;

int main() {
    Canvas c(1000, 700, "edu_turtle demo");
    c.set_background(rgb(245, 247, 250));

    Turtle t(c);
    t.speed(25);
    t.color(Color::Blue());
    t.width(3);

    for (int i = 0; i < 4; ++i) {
        t.forward(150);
        t.right(90);
    }

    t.pen_up();
    t.go_to(-250, 180);
    t.pen_down();

    t.color(Color::Red());
    for (int i = 0; i < 36; ++i) {
        t.forward(120);
        t.right(170);
    }

    t.pen_up();
    t.go_to(-150, -220);
    t.pen_down();
    t.color(Color::Green());
    t.write("Hello from C++ turtle", 30);

    c.wait_until_close();
    return 0;
}