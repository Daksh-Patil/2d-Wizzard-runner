#pragma once
// Browser stand-in for the parts of SFML 2.5 this game uses.
// Drawing goes to an HTML canvas through the imported js_* functions.
#include <chrono>
#include <cstdint>
#include <deque>
#include <string>

#define JS_IMPORT(n) __attribute__((import_module("env"), import_name(#n)))
extern "C" {
JS_IMPORT(js_tex_load) int   js_tex_load(const char* path, int len);
JS_IMPORT(js_tex_w)    int   js_tex_w(int id);
JS_IMPORT(js_tex_h)    int   js_tex_h(int id);
JS_IMPORT(js_sprite)   void  js_sprite(int id, float x, float y, float sx, float sy, float ox, float oy);
JS_IMPORT(js_rect)     void  js_rect(float x, float y, float w, float h, int r, int g, int b, int a);
JS_IMPORT(js_text)     void  js_text(const char* s, int len, float x, float y, int size, int r, int g, int b, int a);
JS_IMPORT(js_text_w)   float js_text_w(const char* s, int len, int size);
JS_IMPORT(js_text_h)   float js_text_h(const char* s, int len, int size);
JS_IMPORT(js_now)      double js_now();
}

namespace sf {
using Uint8 = std::uint8_t; using Uint32 = std::uint32_t;

template <class T> struct Vector2 { T x{}, y{}; Vector2() = default; Vector2(T a, T b) : x(a), y(b) {} };
using Vector2f = Vector2<float>; using Vector2u = Vector2<unsigned>;

struct FloatRect {
    float left = 0, top = 0, width = 0, height = 0;
    FloatRect() = default;
    FloatRect(float l, float t, float w, float h) : left(l), top(t), width(w), height(h) {}
    bool intersects(const FloatRect& o) const {
        return left < o.left + o.width && o.left < left + width &&
               top < o.top + o.height && o.top < top + height;
    }
};

struct Color {
    Uint8 r = 0, g = 0, b = 0, a = 255;
    Color() = default;
    Color(int r_, int g_, int b_, int a_ = 255) : r(r_), g(g_), b(b_), a(a_) {}
    static const Color White;
};
inline const Color Color::White{255, 255, 255};

class Texture {
public:
    int id = 0;
    bool loadFromFile(const std::string& p) { id = js_tex_load(p.data(), (int)p.size()); return id > 0; }
    Vector2u getSize() const { return id ? Vector2u(js_tex_w(id), js_tex_h(id)) : Vector2u(0, 0); }
};

class RenderWindow;

class Transformable {
public:
    void setPosition(float x, float y) { pos = {x, y}; }
    void setOrigin(float x, float y) { org = {x, y}; }
    void setScale(float x, float y) { scl = {x, y}; }
    const Vector2f& getPosition() const { return pos; }
protected:
    Vector2f pos{0, 0}, org{0, 0}, scl{1, 1};
};

class Sprite : public Transformable {
public:
    Sprite() = default;
    explicit Sprite(const Texture& t) { setTexture(t); }
    void setTexture(const Texture& t, bool = false) { tex = t.id; size = t.getSize(); }
    FloatRect getLocalBounds() const { return {0, 0, (float)size.x, (float)size.y}; }
    FloatRect getGlobalBounds() const {
        return {pos.x - org.x * scl.x, pos.y - org.y * scl.y, size.x * scl.x, size.y * scl.y};
    }
    void draw() const { if (tex) js_sprite(tex, pos.x, pos.y, scl.x, scl.y, org.x, org.y); }
private:
    int tex = 0; Vector2u size;
};

class RectangleShape : public Transformable {
public:
    explicit RectangleShape(Vector2f s = {}) : size(s) {}
    void setFillColor(const Color& c) { fill = c; }
    void setOutlineThickness(float t) { thick = t; }
    void setOutlineColor(const Color& c) { line = c; }
    void draw() const {
        float x = pos.x - org.x, y = pos.y - org.y, w = size.x, h = size.y, t = thick;
        js_rect(x, y, w, h, fill.r, fill.g, fill.b, fill.a);
        if (t > 0) {
            js_rect(x - t, y - t, w + 2 * t, t, line.r, line.g, line.b, line.a);
            js_rect(x - t, y + h, w + 2 * t, t, line.r, line.g, line.b, line.a);
            js_rect(x - t, y, t, h, line.r, line.g, line.b, line.a);
            js_rect(x + w, y, t, h, line.r, line.g, line.b, line.a);
        }
    }
private:
    Vector2f size; Color fill{255, 255, 255}, line{255, 255, 255}; float thick = 0;
};

class Font { public: bool loadFromFile(const std::string&) { return true; } };

class Text : public Transformable {
public:
    void setFont(const Font&) {}
    void setCharacterSize(unsigned s) { size = (int)s; }
    void setFillColor(const Color& c) { col = c; }
    void setString(const std::string& s) { str = s; }
    FloatRect getLocalBounds() const {
        return {0, 0, js_text_w(str.data(), (int)str.size(), size), js_text_h(str.data(), (int)str.size(), size)};
    }
    void draw() const {
        js_text(str.data(), (int)str.size(), pos.x - org.x, pos.y - org.y, size, col.r, col.g, col.b, col.a);
    }
private:
    std::string str; int size = 30; Color col{255, 255, 255};
};

struct Keyboard {
    enum Key {
        Unknown = -1, A = 0, D = 3, H = 7, R = 17, W = 22, X = 23,
        Num0 = 26, Num1, Num2, Num3, Num4, Num5,
        Escape = 36, Space = 57, Enter = 58, Left = 71, Right, Up, Down,
        Numpad0 = 75, Numpad1, Numpad2, Numpad3, Numpad4, Numpad5, KeyCount = 101
    };
    static inline bool down[KeyCount] = {};
    static bool isKeyPressed(Key k) { return down[k]; }
};

struct Mouse {
    enum Button { Left, Right };
    static inline bool down[2] = {};
    static bool isButtonPressed(Button b) { return down[b]; }
};

struct Event {
    enum EventType { Closed, KeyPressed };
    struct KeyEvent { Keyboard::Key code; };
    EventType type; KeyEvent key;
};

struct VideoMode { VideoMode(unsigned, unsigned) {} };
namespace Style { enum { Titlebar = 1, Close = 4 }; }

class RenderWindow {
public:
    static inline std::deque<Event> events;
    RenderWindow(VideoMode, const std::string&, unsigned) {}
    void setFramerateLimit(unsigned) {}
    bool isOpen() const { return true; }
    void close() {}                       // a browser tab closes itself
    bool pollEvent(Event& e) {
        if (events.empty()) return false;
        e = events.front(); events.pop_front(); return true;
    }
    void clear(const Color& c) { js_rect(0, 0, 1280, 720, c.r, c.g, c.b, 255); }
    template <class T> void draw(const T& d) { d.draw(); }
    void display() {}
};

struct Time { float s; float asSeconds() const { return s; } };
class Clock {
    double t = js_now();
public:
    Time restart() { double n = js_now(); Time r{(float)((n - t) / 1000.0)}; t = n; return r; }
};
}  // namespace sf
