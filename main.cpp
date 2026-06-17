#include <SFML/Graphics.hpp>
#include <optional>
#include <iostream>

struct vel {
    float x = 10.f;
    float y = 2.f;
};

void eventPollRequired(sf::RenderWindow &window) {
    while (const std::optional<sf::Event> event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window.close();
        }
    }
}

float randMinMax(float ball_vel,int rand_max, float min_v, float max_v) {
    auto rand = std::max(std::rand() % rand_max, 1);

    auto signo = ball_vel>0 ? 1: -1;
    signo *= rand % 2 == 0 ? 1 : -1;

    ball_vel *= (0.1 * rand);

    ball_vel = std::clamp(ball_vel,min_v,max_v);

    return ball_vel * signo;
}

sf::Color colorScale(int vida) {
    switch (vida) {
        case 1:
            return sf::Color::Red;
        case 2:
            return sf::Color::Yellow;
        case 3:
            return sf::Color::White;
        default:
            return sf::Color::Black;
    }
}

int main()
{
    int p1_vida = 3;
    int p2_vida = 3;
    int width = 800;
    int height = 600;

    float rect_width = 25.f;
    float rect_height = 100.f;
    float ball_rad = 25.f;

    float offset = 20.f;
    float velocidad = 10.f;

    vel ball_vel;

    sf::Vector2f rect_size = sf::Vector2f(rect_width, rect_height);

    sf::Font font;
    if (!font.openFromFile("test_assets/arial.TTF")) {
        std::cout << "Error al cargar la fuente";
        return 0;
    };
    sf::Text winText(font);
    winText.setCharacterSize(75);
    winText.setFillColor(sf::Color::Black);

    static sf::VideoMode videoMode(sf::VideoMode::getDesktopMode());
    videoMode.size = sf::Vector2u(width, height);
    sf::String title = sf::String("2 PLAYERS PONG");

    sf::RenderWindow window(videoMode, title);
    window.setFramerateLimit(60);
    window.setVerticalSyncEnabled(false);

    sf::CircleShape Ball(ball_rad);
    Ball.setFillColor(sf::Color::White);
    Ball.setPosition(sf::Vector2f(static_cast<float>(window.getSize().x)/2, 0.f));

    sf::RectangleShape Player1(rect_size);
    Player1.setFillColor(sf::Color::White);
    Player1.setPosition(sf::Vector2f(offset, 0.f));

    sf::RectangleShape Player2(rect_size);
    Player2.setFillColor(sf::Color::White);
    Player2.setPosition(sf::Vector2f(static_cast<float>(window.getSize().x)-rect_width-offset, window.getSize().y-rect_height));


    while (window.isOpen()) {
        eventPollRequired(window);
        float window_x = static_cast<float>(window.getSize().x);
        float window_y = static_cast<float>(window.getSize().y);

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Escape)) {
            window.close();
        }

        sf::Vector2f ball_position = Ball.getPosition();
        ball_position.x = std::max(ball_position.x-ball_vel.x,0.f);
        ball_position.y = std::max(ball_position.y-ball_vel.y,0.f);
        Ball.setPosition(ball_position);



        window.clear(sf::Color::Black);

        window.draw(Player1);
        window.draw(Player2);
        window.draw(Ball);


        sf::Vector2f position = Player1.getPosition();

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) {
            position.y = std::min(position.y+velocidad,window_y-rect_height);
            Player1.setPosition(position);
        }
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) {
            position.y = std::max(position.y-velocidad,0.f);
            Player1.setPosition(position);
        }

        sf::Vector2f position2 = Player2.getPosition();

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down)) {
            position2.y = std::min(position2.y+velocidad,window_y-rect_height);
            Player2.setPosition(position2);
        }
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)) {
            position2.y = std::max(position2.y-velocidad,0.f);
            Player2.setPosition(position2);
        }

        if (Player1.getGlobalBounds().findIntersection(Ball.getGlobalBounds()) || Player2.getGlobalBounds().findIntersection(Ball.getGlobalBounds())) {
            ball_vel.x *= -1.005;
            ball_vel.y = randMinMax(ball_vel.y,8,2.f,velocidad);
        }

        if (ball_position.x <= 0) {
            p1_vida--;
            Player1.setFillColor(colorScale(p1_vida));
            ball_vel.x *= -1;
        }
        if (ball_position.x+(Ball.getGlobalBounds().size.x) >= window_x) {
            p2_vida--;
            Player2.setFillColor(colorScale(p2_vida));
            ball_vel.x *= -1;
        }

        sf::String winner_name;
        bool ended = false;
        if (p2_vida <= 0) {
            winner_name = "Player 1 ";
            ended = true;
        }
        if (p1_vida <= 0) {
            winner_name = "Player 2 ";
            ended = true;
        }

        if (ended) {
            winText.setString(winner_name + " WINS!!");
            window.draw(winText);
            winText.setOrigin({winText.getLocalBounds().getCenter().x,0});
            auto size = window.getSize();
            winText.setPosition({
                size.x / 2.f,
                0
            });
            winText.setFillColor(sf::Color::White);


            ball_vel.x = 0;
            ball_vel.y = 0;
            velocidad = 0;
        }

        if (ball_position.y <= 0 || ball_position.y +(ball_rad*1.5f) >= window_y) {
            ball_vel.y = randMinMax(ball_vel.y,4,2.f,velocidad);
        }

        window.display();
    }

    return 0;
}