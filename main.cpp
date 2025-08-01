#include <SFML/Graphics.hpp>
#include <vector>
using namespace sf;

int main() {
    RenderWindow window(VideoMode(960, 660), "SFML Test");
    window.setFramerateLimit(60);

    // Load a font (use any .ttf in your folder, e.g., Arial.ttf)
    Font font;
    if (!font.loadFromFile("assets/arial.ttf")) {
        return -1; // Make sure a TTF font is in the same folder
    }

    std::string message = "SFML SETUP SUCCESSFUL";

    // Create one Text object per character to apply gradient
    std::vector<Text> letters;
    letters.reserve(message.size());

    // Gradient colors (start: Red, end: Blue)
    Color startColor = Color::Red;
    Color endColor = Color::Blue;

    for (size_t i = 0; i < message.size(); ++i) {
        Text letter(std::string(1, message[i]), font, 40);

        // Linear gradient calculation
        float t = static_cast<float>(i) / (message.size() - 1);
        Uint8 r = startColor.r + t * (endColor.r - startColor.r);
        Uint8 g = startColor.g + t * (endColor.g - startColor.g);
        Uint8 b = startColor.b + t * (endColor.b - startColor.b);

        letter.setFillColor(Color(r, g, b));
        letter.setPosition(100 + i * 30, 250); // Spaced horizontally
        letters.push_back(letter);
    }

    while (window.isOpen()) {
        Event event;
        while (window.pollEvent(event)) {
            if (event.type == Event::Closed)
                window.close();
        }

        window.clear(Color::Black);

        // Draw each letter
        for (auto &letter : letters)
            window.draw(letter);

        window.display();
    }

    return 0;
}
