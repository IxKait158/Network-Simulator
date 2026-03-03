#include "Network.h"
#include <vector>
#include <queue>
#include <algorithm>
#include <random>
#include <iomanip>
#include <numeric>

Channel::Channel(int dest, int w, bool duplex, double err, int bw)
    : destination(dest), weight(w), isDuplex(duplex), errorProb(err), bandwidth(bw) {}

Network::Network(int n) : numNodes(n) {
    adjacencyList.resize(n);
}

void Network::add_channel(int from, int to, int w, bool duplex, double err, int bw) {
    adjacencyList[from].push_back(Channel(to, w, duplex, err, bw));
    adjacencyList[to].push_back(Channel(from, w, duplex, err, bw));
}

void Network::add_workstation(int nodeId) {
    workstations.push_back(nodeId);
}

std::pair<std::vector<int>, std::vector<int>> Network::dijkstra(int source) const {
    std::vector<int> dist(numNodes, INF);        // Відстані від джерела
    std::vector<int> prev(numNodes, -1);         // Попередні вузли в шляху
    std::vector<bool> visited(numNodes, false);  // Відвідані вузли

    std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>, std::greater<std::pair<int, int>>> pq;

    dist[source] = 0;
    pq.push({0, source});

    while (!pq.empty()) {
        int u = pq.top().second;
        pq.pop();

        if (visited[u]) continue;
        visited[u] = true;

        // Перевіряємо всіх сусідів поточного вузла
        for (const Channel& ch : adjacencyList[u]) {
            int v = ch.destination;
            int newDist = dist[u] + ch.weight;

            // Якщо знайдено коротший шлях, оновлюємо
            if (newDist < dist[v]) {
                dist[v] = newDist;
                prev[v] = u;
                pq.push({newDist, v});
            }
        }
    }

    return {dist, prev};
}

std::pair<std::vector<int>, std::vector<int>> Network::dijkstra_for_hops(int source) const {
    std::vector<int> dist(numNodes, INF);
    std::vector<int> prev(numNodes, -1);
    std::vector<bool> visited(numNodes, false);

    std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>, std::greater<std::pair<int, int>>> pq;

    dist[source] = 0;
    pq.push({0, source});

    while (!pq.empty()) {
        int u = pq.top().second;
        pq.pop();

        if (visited[u]) continue;
        visited[u] = true;

        // Перевіряємо всіх сусідів поточного вузла
        for (const Channel& ch : adjacencyList[u]) {
            int v = ch.destination;
            // Замість `ch.weight`, ми додаємо 1.
            // Кожен перехід (транзитна ділянка) тепер має вагу 1.
            int newDist = dist[u] + 1;

            // Якщо знайдено коротший шлях, оновлюємо
            if (newDist < dist[v]) {
                dist[v] = newDist;
                prev[v] = u;
                pq.push({newDist, v});
            }
        }
    }

    return {dist, prev};
}

std::vector<int> Network::reconstruct_path(int source, int destination, const std::vector<int>& prev) const {
    std::vector<int> path;

    if (prev[destination] == -1 && source != destination) {
        return path; // Шлях не існує
    }

    for (int v = destination; v != -1; v = prev[v]) {
        path.push_back(v);
    }

    reverse(path.begin(), path.end());
    return path;
}

void Network::configure_network_topology() {
    std::cout << "\n╔═══════════════════════════════════════════════════════════════════╗\n";
    std::cout << "║              КОНФІГУРАЦІЯ ТОПОЛОГІЇ МЕРЕЖІ                        ║\n";
    std::cout << "╚═══════════════════════════════════════════════════════════════════╝\n\n";

    std::cout << "Оберіть спосіб конфігурації мережі:\n";
    std::cout << "  1 - Рандомна генерація мережі\n";
    std::cout << "  2 - Налаштувати мережу вручну\n";
    std::cout << "  3 - Залишити поточну мережу\n";
    std::cout << "\nВаш вибір (1-3): ";

    int choice;
    std::cin >> choice;

    if (choice == 1) {
        generate_random_network();
    } else if (choice == 2) {
        configure_manual_network();
    } else {
        std::cout << "\nПоточна мережа залишається без змін.\n";
    }
}

void Network::generate_random_network() {
    std::cout << "\n=== ГЕНЕРАЦІЯ РАНДОМНОЇ МЕРЕЖІ ===\n\n";

    std::random_device rd;
    std::mt19937 gen(rd());

    // Параметри мережі
    std::cout << "Скільки вузлів у першій регіональній мережі? (12-20): ";
    int nodes1;
    std::cin >> nodes1;
    nodes1 = std::max(12, std::min(20, nodes1));

    std::cout << "Скільки вузлів у другій регіональній мережі? (12-20): ";
    int nodes2;
    std::cin >> nodes2;
    nodes2 = std::max(12, std::min(20, nodes2));

    int totalNodes = nodes1 + nodes2;

    this->numNodes = totalNodes;
    this->adjacencyList.clear();
    this->adjacencyList.resize(totalNodes);
    this->workstations.clear();

    std::cout << "\nПараметри генерації:\n";
    std::cout << "  Вузлів у мережі 1: " << nodes1 << "\n";
    std::cout << "  Вузлів у мережі 2: " << nodes2 << "\n";
    std::cout << "  Всього вузлів: " << totalNodes << "\n";

    // Діапазони для рандомних значень
    std::uniform_int_distribution<size_t> weightDist(0, weights.size() - 1);
    std::uniform_real_distribution<> errorDist(0.001, 0.01);
    std::uniform_int_distribution<> bwDist(500000, 2000000);
    std::uniform_int_distribution<> duplexDist(0, 1);

    // Додаємо робочі станції
    std::cout << "\nРобочі станції: ";
    for (int i = 0; i < totalNodes; i += 3) {
        add_workstation(i);
        std::cout << i << " ";
    }
    std::cout << "\n\n";

    // Генеруємо канали для першої мережі
    std::cout << "Генерація каналів для мережі 1...\n";

    // Реалізуємо середню ступінь ~3
    int channels1_goal = nodes1 * 3 / 2;

    int guaranteed_channels1 = 0;

    // Створюємо список вузлів [0 - nodes1-1]
    std::vector<int> net1_nodes(nodes1);
    std::iota(net1_nodes.begin(), net1_nodes.end(), 0);
    std::shuffle(net1_nodes.begin(), net1_nodes.end(), gen);

    std::cout << "  Створення гарантованого шляху (щоб не було ізольованих вузлів)...\n";
    // Гарантований шлях (витрачає 'nodes1 - 1' каналів)
    for (int i = 0; i < nodes1 - 1; i++) {
        int from = net1_nodes[i];
        int to = net1_nodes[i + 1];

        bool exists = false;
        for (const auto& chan : adjacencyList[from]) {
            if (chan.destination == to) {
                exists = true;
                break;
            }
        }
        if (exists) continue;

        add_channel(from, to, weights[weightDist(gen)], duplexDist(gen) == 1, errorDist(gen), bwDist(gen));
        guaranteed_channels1++;
    }

    // Додаємо решту випадкових каналів, щоб досягти 'channels1_goal'
    int remaining_channels1 = channels1_goal - guaranteed_channels1;
    std::cout << "  Додавання " << remaining_channels1 << " випадкових каналів...\n";
    std::uniform_int_distribution<int> nodeDist1(0, nodes1 - 1);

    for (int i = 0; i < remaining_channels1; i++) {
        int from = nodeDist1(gen);
        int to = nodeDist1(gen);

        if (from == to) { i--; continue; } // Уникаємо петель
        bool exists = false;
        for (const auto& chan : adjacencyList[from]) {
            if (chan.destination == to) {
                exists = true;
                break;
            }
        }
        if (exists) { i--; continue; } // Не додаємо дублікати

        add_channel(from, to, weights[weightDist(gen)], duplexDist(gen) == 1, errorDist(gen), bwDist(gen));
    }

    // Генеруємо канали для другої мережі
    std::cout << "\nГенерація каналів для мережі 2...\n";

    int channels2_goal = nodes2 * 3 / 2;

    int guaranteed_channels2 = 0;

    std::vector<int> net2_nodes(nodes2);
    std::iota(net2_nodes.begin(), net2_nodes.end(), nodes1);
    std::shuffle(net2_nodes.begin(), net2_nodes.end(), gen);

    std::cout << "  Створення гарантованого шляху (щоб не було ізольованих вузлів)...\n";
    for (int i = 0; i < nodes2 - 1; i++) {
        int from = net2_nodes[i];
        int to = net2_nodes[i + 1];

        bool exists = false;
        for (const auto& chan : adjacencyList[from]) {
            if (chan.destination == to) {
                exists = true;
                break;
            }
        }
        if (exists) continue;

        add_channel(from, to, weights[weightDist(gen)], duplexDist(gen) == 1, errorDist(gen), bwDist(gen));
        guaranteed_channels2++;
    }

    // Додаємо решту випадкових каналів
    int remaining_channels2 = channels2_goal - guaranteed_channels2;
    std::cout << "  Додавання " << remaining_channels2 << " випадкових каналів...\n";
    std::uniform_int_distribution<int> nodeDist2(nodes1, totalNodes - 1);

    for (int i = 0; i < remaining_channels2; i++) {
        int from = nodeDist2(gen);
        int to = nodeDist2(gen);

        if (from == to) { i--; continue; }

        bool exists = false;
        for (const auto& chan : adjacencyList[from]) {
            if (chan.destination == to) {
                exists = true;
                break;
            }
        }
        if (exists) { i--; continue; }

        add_channel(from, to, weights[weightDist(gen)], duplexDist(gen) == 1, errorDist(gen), bwDist(gen));
    }

    // Міжмережеві канали
    std::cout << "\nГенерація міжмережевих каналів (2 канали)...\n";
    std::uniform_int_distribution<> net1Dist(0, nodes1 - 1);
    std::uniform_int_distribution<> net2Dist(nodes1, totalNodes - 1);
    std::uniform_int_distribution<size_t> weightSatellite(6, weights.size() - 1); // Довші канали між мережами

    for (int i = 0; i < 2; i++) {
        int from = net1Dist(gen);
        int to = net2Dist(gen);
        int weight = weights[weightSatellite(gen)];
        bool duplex = true; // Міжмережеві завжди дуплексні
        double error = errorDist(gen);
        int bw = bwDist(gen);

        add_channel(from, to, weight, duplex, error, bw);
        std::cout << "  Міжмережевий канал " << from << " <-> " << to
                 << " | Вага: " << weight
                 << " | Дуплекс"
                 << " | Помилки: " << std::fixed << std::setprecision(4) << error << "\n";
    }

    std::cout << "\nРандомна мережа успішно згенерована!\n";
}

void Network::configure_manual_network() {
    std::cout << "\n=== РУЧНА КОНФІГУРАЦІЯ МЕРЕЖІ ===\n\n";

    std::cout << "Скільки вузлів буде в першій регіональній мережі? (6-20): ";
    int nodes1;
    std::cin >> nodes1;
    nodes1 = std::max(6, std::min(20, nodes1));

    std::cout << "Скільки вузлів буде в другій регіональній мережі? (6-20): ";
    int nodes2;
    std::cin >> nodes2;
    nodes2 = std::max(6, std::min(20, nodes2));

    int totalNodes = nodes1 + nodes2;

    this->numNodes = totalNodes;
    this->adjacencyList.clear();
    this->adjacencyList.resize(totalNodes);
    this->workstations.clear();

    // Налаштування робочих станцій
    std::cout << "\n=== РОБОЧІ СТАНЦІЇ ===\n";
    std::cout << "Скільки робочих станцій ви хочете додати? (1-" << totalNodes << "): ";
    int numWS;
    std::cin >> numWS;
    numWS = std::max(1, std::min(totalNodes, numWS));

    std::cout << "Введіть номери вузлів для робочих станцій (0-" << totalNodes - 1 << "):\n";
    for (int i = 0; i < numWS; i++) {
        int wsNode;
        std::cout << "  Робоча станція " << (i + 1) << ": ";
        std::cin >> wsNode;
        if (wsNode >= 0 && wsNode < totalNodes) {
            add_workstation(wsNode);
        } else {
            std::cout << "    Невірний номер вузла, пропускаємо...\n";
            i--;
        }
    }

    // Налаштування каналів
    std::cout << "\n=== КАНАЛИ ЗВ'ЯЗКУ ===\n";
    std::cout << "Скільки каналів ви хочете додати? (мінімум " << totalNodes - 1 << " для зв'язності): ";
    int numChannels;
    std::cin >> numChannels;

    std::cout << "\nВведіть параметри каналів:\n";
    for (int i = 0; i < numChannels; i++) {
        std::cout << "\n--- Канал " << (i + 1) << " ---\n";

        int from, to, weight, bw;
        bool duplex;
        double error;
        char duplexChoice;

        std::cout << "  Вузол FROM (0-" << totalNodes - 1 << "): ";
        std::cin >> from;

        std::cout << "  Вузол TO (0-" << totalNodes - 1 << "): ";
        std::cin >> to;

        if (from < 0 || from >= totalNodes || to < 0 || to >= totalNodes || from == to) {
            std::cout << "  Невірні вузли, пропускаємо канал...\n";
            i--;
            continue;
        }

        std::cout << "  Вага каналу (мс, 1-100): ";
        std::cin >> weight;
        weight = std::max(1, std::min(100, weight));

        std::cout << "  Дуплексний? (y/n): ";
        std::cin >> duplexChoice;
        duplex = (duplexChoice == 'y' || duplexChoice == 'Y');

        std::cout << "  Ймовірність помилки (0.0001-0.1): ";
        std::cin >> error;
        error = std::max(0.0001, std::min(0.1, error));

        std::cout << "  Пропускна здатність (біт/с, 100000-10000000): ";
        std::cin >> bw;
        bw = std::max(100000, std::min(10000000, bw));

        add_channel(from, to, weight, duplex, error, bw);
        std::cout << "  ✓ Канал " << from << " <-> " << to << " додано!\n";
    }

    std::cout << "\nМережа успішно налаштована вручну!\n";
}

const Channel* Network::get_channel(int from, int to) const {
    for (const Channel& ch : adjacencyList[from]) {
        if (ch.destination == to) return &ch;
    }
    return nullptr;
}

int Network::get_num_nodes() const {
    return numNodes;
}

const std::vector<int>& Network::get_workstations() const {
    return workstations;
}

const std::vector<std::vector<Channel>>& Network::get_adjacency_list() const {
    return adjacencyList;
}


Network createNetwork() {
    // 2 регіональні мережі, кожна мін. 12 вузлів.
    // Разом = 24 вузли.
    // Канали: 3, 5, 6, 8, 10, 12, 17, 20, 25, 27
    // Робочі станції на кожному 3-му вузлі (0, 3, 6, 9, 12, 15, 18, 21)

    Network net(24);

    // Додаємо робочі станції
    for (int i = 0; i < 24; i += 3) {
        net.add_workstation(i);
    }

    // Перша регіональна мережа (вузли 0-11)
    // Ступінь ~3. (12 вузлів * 3) / 2 = ~18 каналів
    net.add_channel(0, 1, 3, true, 0.001);
    net.add_channel(0, 4, 5, true, 0.002);
    net.add_channel(0, 11, 8, false, 0.003);

    net.add_channel(1, 2, 6, true, 0.001);
    net.add_channel(1, 5, 10, true, 0.002);

    net.add_channel(2, 3, 12, true, 0.002);
    net.add_channel(2, 6, 17, false, 0.004);

    net.add_channel(3, 4, 20, true, 0.003);
    net.add_channel(3, 7, 25, true, 0.005);

    net.add_channel(4, 5, 27, true, 0.003);
    net.add_channel(4, 8, 3, true, 0.001);

    net.add_channel(5, 9, 5, true, 0.002);

    net.add_channel(6, 7, 6, false, 0.003);
    net.add_channel(6, 10, 8, true, 0.001);

    net.add_channel(7, 11, 10, true, 0.002);

    net.add_channel(8, 9, 12, true, 0.003);
    net.add_channel(8, 11, 17, true, 0.004);

    net.add_channel(9, 10, 20, false, 0.005);

    net.add_channel(10, 11, 25, true, 0.001);


    // Друга регіональна мережа (вузли 12-23)
    // Ступінь ~3. (12 вузлів * 3) / 2 = ~18 каналів
    net.add_channel(12, 13, 3, true, 0.001);
    net.add_channel(12, 16, 5, true, 0.002);
    net.add_channel(12, 23, 8, false, 0.003);

    net.add_channel(13, 14, 6, true, 0.001);
    net.add_channel(13, 17, 10, true, 0.002);

    net.add_channel(14, 15, 12, true, 0.002);
    net.add_channel(14, 18, 17, false, 0.004);

    net.add_channel(15, 16, 20, true, 0.003);
    net.add_channel(15, 19, 25, true, 0.005);

    net.add_channel(16, 17, 27, true, 0.003);
    net.add_channel(16, 20, 3, true, 0.001);

    net.add_channel(17, 21, 5, true, 0.002);

    net.add_channel(18, 19, 6, false, 0.003);
    net.add_channel(18, 22, 8, true, 0.001);

    net.add_channel(19, 23, 10, true, 0.002);

    net.add_channel(20, 21, 12, true, 0.003);
    net.add_channel(20, 23, 17, true, 0.004);

    net.add_channel(21, 22, 20, false, 0.005);

    net.add_channel(22, 23, 25, true, 0.001);


    // Канали між регіональними мережами (супутникові) - 2 канали
    net.add_channel(11, 12, 25, true, 0.001);
    net.add_channel(5, 18, 27, true, 0.006);

    return net;
}