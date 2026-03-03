#include <iostream>
#include <vector>
#include "raylib.h"

#include "Network.h"
#include "DisplayNetwork.h"
#include "NetworkTests.h"

int main() {
    const int screenWidth = 1920;
    const int screenHeight = 1080;

    // Створюємо стандартну мережу
    Network net = createNetwork();

    // Налаштування тестів та можлива конфігурація мережі
    NetworkTests tests(net);

    std::cout << "╔═══════════════════════════════════════════════════════════════════╗\n";
    std::cout << "║              СИМУЛЯТОР МЕРЕЖІ ПЕРЕДАЧІ ДАНИХ                      ║\n";
    std::cout << "╚═══════════════════════════════════════════════════════════════════╝\n\n";

    std::cout << "Бажаєте налаштувати параметри мережі/тестування перед запуском? (y/n): ";
    char configChoice;
    std::cin >> configChoice;
    if (configChoice == 'y' || configChoice == 'Y') {
        tests.configurate_test_network();
    }

    // Використовуємо відповідну мережу для відображення
    DisplayNetwork display(tests.get_network());
    display.setup_visual_positions(screenWidth, screenHeight);

    // Виводимо таблиці
    std::cout << "\n═══════════════════════════════════════════════════════════════════\n";
    std::cout << "           ТАБЛИЦІ МАРШРУТИЗАЦІЇ ДЛЯ КОЖНОГО ВУЗЛА               \n";
    std::cout << "═══════════════════════════════════════════════════════════════════\n";

    int numNodes = tests.get_network().get_num_nodes();
    for (int i = 0; i < numNodes; i++) {
        display.print_routing_table(i);
    }

    std::cout << "\n═══════════════════════════════════════════════════════════════════\n";
    std::cout << "              МАРШРУТИ МІЖ РОБОЧИМИ СТАНЦІЯМИ\n";
    std::cout << "═══════════════════════════════════════════════════════════════════\n";

    const auto& workstations = tests.get_network().get_workstations();
    for (int ws : workstations) {
        display.print_all_routes_from_ws(ws);
    }

    // Виводимо тести
    if (!workstations.empty()) {
        int source = workstations[0];
        int dest = workstations[workstations.size() - 1];
        tests.run_all_tests(source, dest);
    }

    SetConfigFlags(FLAG_WINDOW_HIGHDPI | FLAG_MSAA_4X_HINT);
    InitWindow(screenWidth, screenHeight, "Network Simulator");
    SetTargetFPS(1000);

    while (!WindowShouldClose()) {
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            Vector2 mousePos = GetMousePosition();
            display.handle_mouse_click(mousePos);
        }

        if (IsKeyPressed(KEY_M)) {
            display.toggle_route_mode();
        }

        if (IsKeyPressed(KEY_R)) {
            display.reset_selection();
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);

        display.draw(screenWidth, screenHeight);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}