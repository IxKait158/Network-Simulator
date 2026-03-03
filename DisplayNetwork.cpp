#include "DisplayNetwork.h"
#include <cmath>
#include <algorithm>
#include <iomanip>
#include <string>

NodeVisual::NodeVisual(float x, float y, int nodeId, bool ws)
    : position({x, y}), id(nodeId), isWorkstation(ws) {}

DisplayNetwork::DisplayNetwork(const Network& net)
    : Network(net), selectedNode1(-1), selectedNode2(-1), showMetricRoutes(true) {}


void DisplayNetwork::setup_visual_positions(int screenWidth, int screenHeight) {
    nodeVisuals.clear();

    int totalNodes = get_num_nodes();
    int nodesInNet1 = (totalNodes + 1) / 2;
    int nodesInNet2 = totalNodes - nodesInNet1;

    // Розраховуємо оптимальні параметри для відображення
    int padding = 100;
    int availableWidth = screenWidth - 2 * padding;
    int availableHeight = screenHeight - 2 * padding;

    // Визначаємо центри та радіуси для двох мереж
    int centerX1 = padding + availableWidth / 4;
    int centerX2 = padding + 3 * availableWidth / 4;
    int centerY = screenHeight / 2;

    // Динамічний радіус залежно від кількості вузлів
    int maxRadius = std::min(availableWidth / 3, availableHeight / 2) - 50;
    int radius1 = std::min(maxRadius, (int)(nodesInNet1 * 30));
    int radius2 = std::min(maxRadius, (int)(nodesInNet2 * 30));

    // Перша регіональна мережа
    for (int i = 0; i < nodesInNet1; i++) {
        float angle = i * 2 * PI / nodesInNet1 - PI / 2;
        float x = centerX1 + radius1 * cos(angle);
        float y = centerY + radius1 * sin(angle);
        bool isWS = std::find(get_workstations().begin(), get_workstations().end(), i) != get_workstations().end();
        nodeVisuals.push_back(NodeVisual(x, y, i, isWS));
    }

    // Друга регіональна мережа
    for (int i = nodesInNet1; i < totalNodes; i++) {
        int nodeIndexInNet2 = i - nodesInNet1;
        float angle = nodeIndexInNet2 * 2 * PI / nodesInNet2 - PI / 2;
        float x = centerX2 + radius2 * cos(angle);
        float y = centerY + radius2 * sin(angle);
        bool isWS = std::find(get_workstations().begin(), get_workstations().end(), i) != get_workstations().end();
        nodeVisuals.push_back(NodeVisual(x, y, i, isWS));
    }
}

void DisplayNetwork::draw(int screenWidth, int screenHeight) {
    const int nodeRadius = 25;
    const int wsRadius = 35;

    // Малюємо канали
    for (int i = 0; i < get_num_nodes(); i++) {
        for (const Channel& ch : get_adjacency_list()[i]) {
            if (i > ch.destination) continue;

            Vector2 start = nodeVisuals[i].position;
            Vector2 end = nodeVisuals[ch.destination].position;

            bool isInPath = false;
            if (highlightedPath.size() >= 2) {
                for (size_t p = 0; p < highlightedPath.size() - 1; p++) {
                    if ((highlightedPath[p] == i && highlightedPath[p + 1] == ch.destination) ||
                        (highlightedPath[p] == ch.destination && highlightedPath[p + 1] == i)) {
                        isInPath = true;
                        break;
                    }
                }
            }

            Color lineColor = isInPath ? GOLD : DARKGRAY;
            float thickness = isInPath ? 4.0f : 2.0f;

            if (ch.isDuplex) {
                lineColor = isInPath ? GOLD : BLACK;
                thickness = isInPath ? 4.0f : 3.0f;
            }

            DrawLineEx(start, end, thickness, lineColor);

            if (!ch.isDuplex) {
                Vector2 direction = {end.x - start.x, end.y - start.y};
                float length = sqrt(direction.x * direction.x + direction.y * direction.y);
                direction.x /= length;
                direction.y /= length;

                Vector2 arrowPos = {
                    end.x - direction.x * nodeRadius,
                    end.y - direction.y * nodeRadius
                };

                Vector2 perpendicular = {-direction.y, direction.x};
                Vector2 p1 = arrowPos;
                Vector2 p2 = {
                    arrowPos.x - direction.x * 10 + perpendicular.x * 5,
                    arrowPos.y - direction.y * 10 + perpendicular.y * 5
                };
                Vector2 p3 = {
                    arrowPos.x - direction.x * 10 - perpendicular.x * 5,
                    arrowPos.y - direction.y * 10 - perpendicular.y * 5
                };

                DrawTriangle(p1, p2, p3, lineColor);
            }

            Vector2 midPoint = {(start.x + end.x) / 2, (start.y + end.y) / 2};
            DrawText(TextFormat("%d", ch.weight), midPoint.x - 10, midPoint.y - 10, 16, BLUE);
        }
    }

    // Малюємо вузли
    for (const NodeVisual& node : nodeVisuals) {
        int radius = node.isWorkstation ? wsRadius : nodeRadius;
        Color nodeColor;

        if (node.id == selectedNode1) {
            nodeColor = RED; // Колір першого вузла
        }
        else if (node.id == selectedNode2) {
            nodeColor = PURPLE; // Колір другого вузла
        }
        else if (find(highlightedPath.begin(), highlightedPath.end(), node.id) != highlightedPath.end()) {
            nodeColor = ORANGE;
        }
        else if (node.isWorkstation) {
            nodeColor = GREEN;
        }
        else {
            nodeColor = SKYBLUE;
        }

        DrawCircleV(node.position, radius, nodeColor);
        DrawCircleLines(node.position.x, node.position.y, radius, BLACK);

        const char* text = TextFormat("%d", node.id);
        int textWidth = MeasureText(text, 20);
        DrawText(text, node.position.x - textWidth / 2, node.position.y - 10, 20, BLACK);

        if (node.isWorkstation) {
            DrawText("WS", node.position.x - 12, node.position.y + 15, 12, DARKGREEN);
        }
    }

    // Інформаційна панель
    DrawRectangle(10, 10, 380, 180, Fade(WHITE, 0.9f));
    DrawRectangleLines(10, 10, 380, 180, BLACK);

    DrawText("NETWORK SIMULATOR", 20, 20, 16, BLACK);
    DrawText("--------------------------------------------------", 20, 35, 14, DARKGRAY);

    DrawText(TextFormat("Nodes: %d (2 regional networks)", get_num_nodes()), 20, 55, 14, DARKGRAY);

    std::string wsText = "Workstations: ";
    const auto& stations = get_workstations();
    for (size_t i = 0; i < stations.size(); i++) {
        wsText += std::to_string(stations[i]);
        if (i < stations.size() - 1) wsText += ", ";
    }
    DrawText(wsText.c_str(), 20, 75, 14, DARKGREEN);
    DrawText("--------------------------------------------------", 20, 95, 14, DARKGRAY);

    if (selectedNode1 == -1) {
        DrawText("Click on the START node...", 20, 115, 14, DARKGRAY);
    } else if (selectedNode2 == -1) {
        DrawText(TextFormat("Start node: %d", selectedNode1), 20, 115, 14, RED);
        DrawText("Click on the END node...", 20, 135, 14, DARKGRAY);
    } else {
        DrawText(TextFormat("Path: %d -> %d", selectedNode1, selectedNode2), 20, 115, 14, PURPLE);
        DrawText(showMetricRoutes ? "Mode: By metric (channel weight)" : "Mode: By hops (minimum hop count)", 20, 135, 14, BLUE);
    }

    DrawText("M - change mode", 20, 155, 12, DARKBLUE);
    DrawText("R - reset selection", 20, 170, 12, DARKBLUE);

    // Легенда
    int legendX = screenWidth - 250;
    int legendY = 10;
    DrawRectangle(legendX, legendY, 240, 170, Fade(WHITE, 0.9f));
    DrawRectangleLines(legendX, legendY, 240, 170, BLACK);

    DrawText("Legend", legendX + 10, legendY + 10, 16, BLACK);
    DrawText("----------------", legendX + 10, legendY + 25, 14, DARKGRAY);

    DrawCircle(legendX + 25, legendY + 55, 15, SKYBLUE);
    DrawText("- Communication node", legendX + 45, legendY + 45, 14, BLACK);

    DrawCircle(legendX + 25, legendY + 85, 15, GREEN);
    DrawText("- Workstation", legendX + 45, legendY + 75, 14, BLACK);

    DrawCircle(legendX + 25, legendY + 115, 15, RED);
    DrawText("- Selected node", legendX + 45, legendY + 105, 14, BLACK);

    DrawLineEx({(float)legendX + 15, (float)legendY + 145}, {(float)legendX + 75, (float)legendY + 145}, 3, GOLD);
    DrawText("- Active route", legendX + 85, legendY + 135, 14, BLACK);
}

void DisplayNetwork::handle_mouse_click(Vector2 mousePos) {
    const int clickRadius = 35;

    for (const NodeVisual& node : nodeVisuals) {
        float dx = mousePos.x - node.position.x;
        float dy = mousePos.y - node.position.y;
        float distance = sqrt(dx * dx + dy * dy);

        if (distance <= clickRadius) {

            if (selectedNode1 == -1) {
                selectedNode1 = node.id;
            } else if (selectedNode2 == -1) {
                if (node.id == selectedNode1)
                    selectedNode1 = -1;
                else
                    selectedNode2 = node.id;
            } else {
                selectedNode1 = node.id;
                selectedNode2 = -1;
            }

            update_highlighted_path();
            return;
        }
    }
}

void DisplayNetwork::update_highlighted_path() {
    highlightedPath.clear();

    if (selectedNode1 == -1 || selectedNode2 == -1) return;

    if (showMetricRoutes) {
        auto [dist, prev] = dijkstra(selectedNode1);
        highlightedPath = reconstruct_path(selectedNode1, selectedNode2, prev);
    } else {
        auto [hops, prev] = dijkstra_for_hops(selectedNode1);
        highlightedPath = reconstruct_path(selectedNode1, selectedNode2, prev);
    }
}

void DisplayNetwork::toggle_route_mode() {
    showMetricRoutes = !showMetricRoutes;
    update_highlighted_path();
}

void DisplayNetwork::reset_selection() {
    selectedNode1 = -1;
    selectedNode2 = -1;
    highlightedPath.clear();
}

void DisplayNetwork::print_routing_table(int nodeId) {
    std::cout << "\n╔══════════════════════════════════════════════════════════════╗\n";
    std::cout << "║               ТАБЛИЦЯ МАРШРУТИЗАЦІЇ ДЛЯ ВУЗЛА " << std::setw(2) << nodeId << "             ║\n";
    std::cout << "╠══════════════════════════════════════════════════════════════╣\n";

    auto [distances, prevNodes] = dijkstra(nodeId);
    auto [hops, prevHops] = dijkstra_for_hops(nodeId);

    std::cout << "║ Призначення │ Відстань │ Переходів │ Наступний вузол         ║\n";
    std::cout << "╠═════════════╪══════════╪═══════════╪═════════════════════════╣\n";

    for (int i = 0; i < get_num_nodes(); i++) {
        if (i == nodeId) continue;

        std::cout << "║      " << std::setw(2) << i << "     │";

        if (distances[i] == INF) {
            std::cout << "    ∞     │";
        }
        else {
            std::cout << std::setw(7) << distances[i] << "   │";
        }

        if (hops[i] == INF) {
            std::cout << "     ∞     │";
        }
        else {
            std::cout << std::setw(7) << hops[i] << "    │";
        }

        if (prevNodes[i] == -1) {
            std::cout << "          -              ║\n";
        }
        else {
            std::vector<int> path = reconstruct_path(nodeId, i, prevNodes);
            if (path.size() > 1) {
                std::cout << "          " << std::setw(2) << path[1] << "             ║\n";
            }
            else {
                std::cout << "          -              ║\n";
            }
        }
    }

    std::cout << "╚═════════════╧══════════╧═══════════╧═════════════════════════╝\n";
}

void DisplayNetwork::print_all_routes_from_ws(int wsNodeId) {
    std::cout << "\n╔══════════════════════════════════════════════════════════════════╗\n";
    std::cout << "║     МАРШРУТИ ВІД РОБОЧОЇ СТАНЦІЇ (вузол " << std::setw(2) << wsNodeId <<
        ") ДО ІНШИХ СТАНЦІЙ     ║\n";
    std::cout << "╚══════════════════════════════════════════════════════════════════╝\n";

    auto [distances, prevNodes] = dijkstra(wsNodeId);
    auto [hops, prevHops] = dijkstra_for_hops(wsNodeId);

    for (int wsId : get_workstations()) {
        if (wsId == wsNodeId) continue;

        std::cout << "\n┌─ До робочої станції (вузол " << std::setw(2) << wsId << ") ─────────────────────\n";

        std::vector<int> pathByMetric = reconstruct_path(wsNodeId, wsId, prevNodes);
        std::cout << "│ За мінімальною метрикою (відстань = " << distances[wsId] << "):\n│   ";
        if (pathByMetric.empty()) {
            std::cout << "Маршрут не існує\n";
        }
        else {
            for (size_t i = 0; i < pathByMetric.size(); i++) {
                std::cout << pathByMetric[i];
                if (i < pathByMetric.size() - 1) std::cout << " → ";
            }
            std::cout << "\n";
        }

        std::vector<int> pathByHops = reconstruct_path(wsNodeId, wsId, prevHops);
        std::cout << "│ За мінімальною кількістю переходів (" << hops[wsId] << " переходів):\n│   ";
        if (pathByHops.empty()) {
            std::cout << "Маршрут не існує\n";
        }
        else {
            for (size_t i = 0; i < pathByHops.size(); i++) {
                std::cout << pathByHops[i];
                if (i < pathByHops.size() - 1) std::cout << " → ";
            }
            std::cout << "\n";
        }

        if (!pathByMetric.empty() && !pathByHops.empty() && pathByMetric != pathByHops) {
            std::cout << "│ УВАГА: Оптимальні маршрути відрізняються!\n";
        }

        std::cout << "└────────────────────────────────────────────────────────────\n";
    }
}