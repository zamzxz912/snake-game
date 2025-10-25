#include <SFML/Graphics.hpp>
#include <deque>
#include <cstdlib>
#include <ctime>

const int CELL_SIZE = 20;
const int WIDTH = 800;
const int HEIGHT = 600;
const int COLS = WIDTH / CELL_SIZE;
const int ROWS = HEIGHT / CELL_SIZE;

enum Direction { UP, DOWN, LEFT, RIGHT };

struct SnakeSegment {
    int x, y;
};

int main() {
    sf::RenderWindow window(sf::VideoMode({WIDTH, HEIGHT}), "Snake Game - SFML 3.0.2");
    window.setFramerateLimit(10);

    std::srand(static_cast<unsigned>(std::time(nullptr)));

    std::deque<SnakeSegment> snake;
    snake.push_back({COLS / 2, ROWS / 2});

    Direction dir = RIGHT;
    bool grow = false;
    bool gameOver = false;

    sf::Vector2i food(std::rand() % COLS, std::rand() % ROWS);
    sf::RectangleShape cell({CELL_SIZE - 1.f, CELL_SIZE - 1.f});

    while (window.isOpen()) {
        if (auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up) && dir != DOWN) dir = UP;
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down) && dir != UP) dir = DOWN;
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left) && dir != RIGHT) dir = LEFT;
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right) && dir != LEFT) dir = RIGHT;

        if (!gameOver) {
            SnakeSegment newHead = snake.front();

            switch (dir) {
                case UP: newHead.y--; break;
                case DOWN: newHead.y++; break;
                case LEFT: newHead.x--; break;
                case RIGHT: newHead.x++; break;
            }

            if (newHead.x < 0 || newHead.x >= COLS || newHead.y < 0 || newHead.y >= ROWS)
                gameOver = true;

            for (const auto& s : snake) {
                if (s.x == newHead.x && s.y == newHead.y)
                    gameOver = true;
            }

            if (!gameOver) {
                snake.push_front(newHead);

                if (newHead.x == food.x && newHead.y == food.y) {
                    grow = true;
                    food = {std::rand() % COLS, std::rand() % ROWS};
                }

                if (!grow)
                    snake.pop_back();
                else
                    grow = false;
            }
        } 
        else {
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::R)) {
                snake.clear();
                snake.push_back({COLS / 2, ROWS / 2});
                dir = RIGHT;
                gameOver = false;
                food = {std::rand() % COLS, std::rand() % ROWS};
            }
        }

        window.clear(sf::Color(25, 25, 25));

        cell.setFillColor(sf::Color::Red);
        cell.setPosition({static_cast<float>(food.x * CELL_SIZE), static_cast<float>(food.y * CELL_SIZE)});
        window.draw(cell);

        cell.setFillColor(sf::Color::Green);
        for (const auto& s : snake) {
            cell.setPosition({static_cast<float>(s.x * CELL_SIZE), static_cast<float>(s.y * CELL_SIZE)});
            window.draw(cell);
        }

        if (gameOver) {
            sf::RectangleShape overlay({400.f, 100.f});
            overlay.setPosition({WIDTH / 2.f - 200.f, HEIGHT / 2.f - 50.f});
            overlay.setFillColor(sf::Color(255, 255, 0, 100));
            window.draw(overlay);
        }

        window.display();
    }

    return 0;
}
