#include "edu_turtle.hpp"

#include <cmath>
#include <stdexcept>
#include <utility>
#include <vector>

#include "raylib.h"

namespace edu {

    namespace {

        const double kPi = 3.14159265358979323846;

        double deg_to_rad(double degrees) {
            return degrees * kPi / 180.0;
        }

        ::Color to_raylib_color(const edu::Color& c) {
            ::Color rc;
            rc.r = c.r;
            rc.g = c.g;
            rc.b = c.b;
            rc.a = c.a;
            return rc;
        }

        struct Command {
            enum Type {
                Line,
                Dot,
                Circle,
                Text
            };

            Type type;

            double x1;
            double y1;
            double x2;
            double y2;
            float radius;
            float width;
            edu::Color color;
            std::string text;
            int font_size;
            double speed;

            Command()
                : type(Line),
                x1(0.0), y1(0.0), x2(0.0), y2(0.0),
                radius(0.0f), width(1.0f),
                color(),
                text(),
                font_size(20),
                speed(0.0) {
            }
        };

    }  // namespace

    // -------------------- Color --------------------

    Color::Color() : r(0), g(0), b(0), a(255) {}

    Color::Color(unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha)
        : r(red), g(green), b(blue), a(alpha) {
    }

    Color Color::Black() { return Color(0, 0, 0); }
    Color Color::White() { return Color(255, 255, 255); }
    Color Color::Red() { return Color(230, 41, 55); }
    Color Color::Green() { return Color(0, 228, 48); }
    Color Color::Blue() { return Color(0, 121, 241); }
    Color Color::Yellow() { return Color(253, 249, 0); }
    Color Color::Orange() { return Color(255, 161, 0); }
    Color Color::Purple() { return Color(200, 122, 255); }
    Color Color::Gray() { return Color(130, 130, 130); }

    Color rgb(int r, int g, int b, int a) {
        if (r < 0) r = 0; if (r > 255) r = 255;
        if (g < 0) g = 0; if (g > 255) g = 255;
        if (b < 0) b = 0; if (b > 255) b = 255;
        if (a < 0) a = 0; if (a > 255) a = 255;
        return Color(static_cast<unsigned char>(r),
            static_cast<unsigned char>(g),
            static_cast<unsigned char>(b),
            static_cast<unsigned char>(a));
    }

    // -------------------- Canvas internals --------------------

    struct Canvas::Impl {
        int width;
        int height;
        std::string title;
        edu::Color background;
        std::vector<Command> commands;

        Impl(int w, int h, const std::string& t)
            : width(w), height(h), title(t), background(edu::Color::White()), commands() {
        }

        int screen_x(double x) const {
            return static_cast<int>(std::lround(width / 2.0 + x));
        }

        int screen_y(double y) const {
            return static_cast<int>(std::lround(height / 2.0 - y));
        }

        void draw_one(const Command& cmd) const {
            switch (cmd.type) {
            case Command::Line:
                DrawLineEx(
                    Vector2{ static_cast<float>(screen_x(cmd.x1)), static_cast<float>(screen_y(cmd.y1)) },
                    Vector2{ static_cast<float>(screen_x(cmd.x2)), static_cast<float>(screen_y(cmd.y2)) },
                    cmd.width,
                    to_raylib_color(cmd.color)
                );
                break;

            case Command::Dot:
                DrawCircle(
                    screen_x(cmd.x1),
                    screen_y(cmd.y1),
                    cmd.radius,
                    to_raylib_color(cmd.color)
                );
                break;

            case Command::Circle:
                DrawCircleLines(
                    screen_x(cmd.x1),
                    screen_y(cmd.y1),
                    cmd.radius,
                    to_raylib_color(cmd.color)
                );
                if (cmd.width > 1.0f) {
                    // Простое утолщение: несколько концентрических окружностей
                    for (int i = 1; i < static_cast<int>(cmd.width); ++i) {
                        DrawCircleLines(
                            screen_x(cmd.x1),
                            screen_y(cmd.y1),
                            cmd.radius + static_cast<float>(i) * 0.5f,
                            to_raylib_color(cmd.color)
                        );
                    }
                }
                break;

            case Command::Text:
                DrawText(
                    cmd.text.c_str(),
                    screen_x(cmd.x1),
                    screen_y(cmd.y1),
                    cmd.font_size,
                    to_raylib_color(cmd.color)
                );
                break;
            }
        }
    };

    // -------------------- Canvas public --------------------

    Canvas::Canvas(int width, int height, const std::string& title)
        : impl_() {
        if (width <= 0 || height <= 0) {
            throw std::invalid_argument("Canvas width and height must be positive");
        }
        impl_.reset(new Impl(width, height, title));
    }

    Canvas::~Canvas() {}

    Canvas::Canvas(Canvas&& other) noexcept
        : impl_(std::move(other.impl_)) {
    }

    Canvas& Canvas::operator=(Canvas&& other) noexcept {
        if (this != &other) {
            impl_ = std::move(other.impl_);
        }
        return *this;
    }

    void Canvas::set_background(Color color) {
        impl_->background = color;
    }

    void Canvas::clear() {
        impl_->commands.clear();
    }

    void Canvas::add_line(double x1, double y1, double x2, double y2, Color color, float width, double speed) {
        Command cmd;
        cmd.type = Command::Line;
        cmd.x1 = x1;
        cmd.y1 = y1;
        cmd.x2 = x2;
        cmd.y2 = y2;
        cmd.color = color;
        cmd.width = width;
        cmd.speed = speed;
        impl_->commands.push_back(cmd);
    }

    void Canvas::add_dot(double x, double y, float radius, Color color, double speed) {
        Command cmd;
        cmd.type = Command::Dot;
        cmd.x1 = x;
        cmd.y1 = y;
        cmd.radius = radius;
        cmd.color = color;
        cmd.speed = speed;
        impl_->commands.push_back(cmd);
    }

    void Canvas::add_circle(double x, double y, float radius, Color color, float width, double speed) {
        Command cmd;
        cmd.type = Command::Circle;
        cmd.x1 = x;
        cmd.y1 = y;
        cmd.radius = radius;
        cmd.color = color;
        cmd.width = width;
        cmd.speed = speed;
        impl_->commands.push_back(cmd);
    }

    void Canvas::add_text(double x, double y, const std::string& text, int font_size, Color color, double speed) {
        Command cmd;
        cmd.type = Command::Text;
        cmd.x1 = x;
        cmd.y1 = y;
        cmd.text = text;
        cmd.font_size = font_size;
        cmd.color = color;
        cmd.speed = speed;
        impl_->commands.push_back(cmd);
    }

    void Canvas::wait_until_close() {
        InitWindow(impl_->width, impl_->height, impl_->title.c_str());
        SetTargetFPS(60);

        std::size_t visible_count = 0;
        double accumulator = 0.0;

        while (!WindowShouldClose()) {
            double dt = GetFrameTime();

            if (visible_count < impl_->commands.size()) {
                const double current_speed = impl_->commands[visible_count].speed;

                if (current_speed <= 0.0) {
                    visible_count = impl_->commands.size();
                }
                else {
                    accumulator += dt;
                    const double interval = 1.0 / current_speed;

                    while (visible_count < impl_->commands.size() && accumulator >= interval) {
                        accumulator -= interval;
                        ++visible_count;

                        if (visible_count < impl_->commands.size()) {
                            const double next_speed = impl_->commands[visible_count].speed;
                            if (std::fabs(next_speed - current_speed) > 1e-9) {
                                break;
                            }
                        }
                    }
                }
            }

            BeginDrawing();
            ClearBackground(to_raylib_color(impl_->background));

            for (std::size_t i = 0; i < visible_count; ++i) {
                impl_->draw_one(impl_->commands[i]);
            }

            EndDrawing();
        }

        CloseWindow();
    }

    // -------------------- Turtle --------------------

    Turtle::Turtle(Canvas& canvas)
        : canvas_(&canvas),
        x_(0.0),
        y_(0.0),
        heading_deg_(0.0),
        pen_is_down_(true),
        pen_color_(Color::Black()),
        pen_width_(2.0f),
        speed_(0.0) {
    }

    void Turtle::forward(double distance) {
        const double rad = deg_to_rad(heading_deg_);
        const double new_x = x_ + std::cos(rad) * distance;
        const double new_y = y_ + std::sin(rad) * distance;

        if (pen_is_down_) {
            canvas_->add_line(x_, y_, new_x, new_y, pen_color_, pen_width_, speed_);
        }

        x_ = new_x;
        y_ = new_y;
    }

    void Turtle::backward(double distance) {
        forward(-distance);
    }

    void Turtle::left(double degrees) {
        heading_deg_ += degrees;
    }

    void Turtle::right(double degrees) {
        heading_deg_ -= degrees;
    }

    void Turtle::pen_up() {
        pen_is_down_ = false;
    }

    void Turtle::pen_down() {
        pen_is_down_ = true;
    }

    void Turtle::go_to(double x, double y) {
        if (pen_is_down_) {
            canvas_->add_line(x_, y_, x, y, pen_color_, pen_width_, speed_);
        }

        x_ = x;
        y_ = y;
    }

    void Turtle::set_heading(double degrees) {
        heading_deg_ = degrees;
    }

    void Turtle::home() {
        go_to(0.0, 0.0);
        heading_deg_ = 0.0;
    }

    void Turtle::color(Color color_value) {
        pen_color_ = color_value;
    }

    void Turtle::width(float pixels) {
        if (pixels <= 0.0f) {
            throw std::invalid_argument("Pen width must be positive");
        }
        pen_width_ = pixels;
    }

    void Turtle::speed(double commands_per_second) {
        if (commands_per_second < 0.0) {
            throw std::invalid_argument("Speed must be >= 0");
        }
        speed_ = commands_per_second;
    }

    void Turtle::dot(float radius) {
        if (radius <= 0.0f) {
            throw std::invalid_argument("Dot radius must be positive");
        }
        canvas_->add_dot(x_, y_, radius, pen_color_, speed_);
    }

    void Turtle::circle(double radius) {
        if (radius <= 0.0) {
            throw std::invalid_argument("Circle radius must be positive");
        }
        canvas_->add_circle(x_, y_, static_cast<float>(radius), pen_color_, pen_width_, speed_);
    }

    void Turtle::write(const std::string& text, int font_size) {
        if (font_size <= 0) {
            throw std::invalid_argument("Font size must be positive");
        }
        canvas_->add_text(x_, y_, text, font_size, pen_color_, speed_);
    }

    double Turtle::x() const {
        return x_;
    }

    double Turtle::y() const {
        return y_;
    }

    double Turtle::heading() const {
        return heading_deg_;
    }

}  // namespace edu