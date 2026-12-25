// Browser entry point: JavaScript calls these exports.
#include "Game.hpp"

#define EXPORT(n) extern "C" __attribute__((export_name(#n)))
static Game* game = nullptr;

EXPORT(web_init)  void web_init()  { game = new Game(); game->load(); }
EXPORT(web_frame) void web_frame() { game->frame(); }
EXPORT(web_playing) int web_playing() { return game && game->isPlaying(); }

EXPORT(web_key) void web_key(int code, int down) {
    if (code < 0 || code >= sf::Keyboard::KeyCount) return;
    sf::Keyboard::down[code] = down;
    if (down) sf::RenderWindow::events.push_back({sf::Event::KeyPressed, {static_cast<sf::Keyboard::Key>(code)}});
}
EXPORT(web_mouse) void web_mouse(int button, int down) { sf::Mouse::down[button ? 1 : 0] = down; }
EXPORT(web_release_all) void web_release_all() {
    for (bool& k : sf::Keyboard::down) k = false;
    sf::Mouse::down[0] = sf::Mouse::down[1] = false;
}
