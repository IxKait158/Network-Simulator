#ifndef DISPLAYNETWORK_H
#define DISPLAYNETWORK_H

#include <vector>
#include "raylib.h"

#include "Network.h"

// Структура для візуального представлення вузла
struct NodeVisual {
    Vector2 position;
    int id;
    bool isWorkstation;

    NodeVisual(float x, float y, int nodeId, bool ws);
};

class DisplayNetwork : public Network {
public:
    DisplayNetwork(const Network& net);
    ~DisplayNetwork() = default;

    // Встановити візуальні позиції вузлів
    void setup_visual_positions(int screenWidth, int screenHeight);

    // Малювання мережі
    void draw(int screenWidth, int screenHeight);

    // Обробка кліків миші
    void handle_mouse_click(Vector2 mousePos);
    // Оновлення підсвіченого шляху
    void update_highlighted_path();
    // Переключення режиму відображення
    void toggle_route_mode();
    // Скидання вибору
    void reset_selection();

    // Вивід таблиці маршрутизації
    void print_routing_table(int nodeId);
    // Вивід маршрутів від робочої станції
    void print_all_routes_from_ws(int wsNodeId);

private:
    std::vector<NodeVisual> nodeVisuals;        // Візуальне представлення вузлів

    int selectedNode1;                          // Перший обраний вузол
    int selectedNode2;                          // Другий обраний вузол

    std::vector<int> highlightedPath;           // Підсвічений шлях
    bool showMetricRoutes;                      // true - показувати за метрикою, false - за переходами
};

#endif //DISPLAYNETWORK_H