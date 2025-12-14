#include <iostream>
#include <vector>
#include <string>
#include <random>
#include <queue>
#include <utility>
#include <clocale>
#include <windows.h>
using namespace std;

struct Cell {
    bool visited = false;
};

int main() {
    const int H = 10;   // высота лабиринта (в ячейках)
    const int W = 20;   // ширина лабиринта (в ячейках)

    const int HH = 2 * H + 1;   // отображаемая высота (со стенами)
    const int WW = 2 * W + 1;   // отображаемая ширина

    vector<vector<Cell>> cells(H, vector<Cell>(W));
    vector<string> grid(HH, string(WW, '#'));

    // ----------------------------
    // 1. Создание базовой сетки
    // ----------------------------
    for (int i = 0; i < H; ++i) {
        for (int j = 0; j < W; ++j) {
            int gi = 2 * i + 1;
            int gj = 2 * j + 1;
            grid[gi][gj] = ' ';
        }
    }

    // ----------------------------
    // 2. Генерация лабиринта (DFS)
    // ----------------------------
    vector<pair<int,int>> st;

    random_device rd;
    mt19937 gen(rd());

    int si = 0, sj = 0;
    cells[si][sj].visited = true;
    st.push_back(make_pair(si, sj));

    auto inside = [&](int i, int j){
        return i >= 0 && i < H && j >= 0 && j < W;
    };

    while (!st.empty()) {
        pair<int,int> cur = st.back();
        int ci = cur.first;
        int cj = cur.second;

        vector<pair<int,int>> neigh;
        const int di[4] = {-1, 1, 0, 0};
        const int dj[4] = {0, 0, -1, 1};

        for (int k = 0; k < 4; ++k) {
            int ni = ci + di[k];
            int nj = cj + dj[k];
            if (inside(ni, nj) && !cells[ni][nj].visited) {
                neigh.push_back(make_pair(ni, nj));
            }
        }

        if (neigh.empty()) {
            st.pop_back();
            continue;
        }

        uniform_int_distribution<int> dist(0, neigh.size() - 1);
        pair<int,int> nxt = neigh[dist(gen)];
        int ni = nxt.first;
        int nj = nxt.second;

        int gi1 = 2 * ci + 1;
        int gj1 = 2 * cj + 1;
        int gi2 = 2 * ni + 1;
        int gj2 = 2 * nj + 1;

        int gmid_i = (gi1 + gi2) / 2;
        int gmid_j = (gj1 + gj2) / 2;

        grid[gmid_i][gmid_j] = ' ';
        cells[ni][nj].visited = true;
        st.push_back(make_pair(ni, nj));
    }

    // Вход и выход в лабиринт
    grid[1][0] = ' ';
    grid[HH - 2][WW - 1] = ' ';

    // ----------------------------
    // 3. BFS — поиск кратчайшего пути
    // ----------------------------
    vector<vector<int>> dist(H, vector<int>(W, -1));
    vector<vector<pair<int,int>>> parent(H, vector<pair<int,int>>(W, make_pair(-1, -1)));

    queue<pair<int,int>> q;
    dist[0][0] = 0;
    q.push(make_pair(0, 0));

    while (!q.empty()) {
        pair<int,int> cur = q.front();
        q.pop();
        int ci = cur.first;
        int cj = cur.second;

        const int di[4] = {-1, 1, 0, 0};
        const int dj[4] = {0, 0, -1, 1};

        for (int k = 0; k < 4; ++k) {
            int ni = ci + di[k];
            int nj = cj + dj[k];

            if (!inside(ni, nj)) continue;

            int gi1 = 2 * ci + 1;
            int gj1 = 2 * cj + 1;
            int gi2 = 2 * ni + 1;
            int gj2 = 2 * nj + 1;

            int gmid_i = (gi1 + gi2) / 2;
            int gmid_j = (gj1 + gj2) / 2;

            if (grid[gmid_i][gmid_j] == '#') continue;
            if (dist[ni][nj] != -1) continue;

            dist[ni][nj] = dist[ci][cj] + 1;
            parent[ni][nj] = make_pair(ci, cj);
            q.push(make_pair(ni, nj));
        }
    }

        // ----------------------------
    // 4. Восстановление пути (улучшенный вариант)
    // ----------------------------
    int ti = H - 1, tj = W - 1;

    if (dist[ti][tj] != -1) {
        vector<pair<int,int>> path;

        int ci = ti, cj = tj;
        while (!(ci == 0 && cj == 0)) {
            path.push_back(make_pair(ci, cj));
            pair<int,int> p = parent[ci][cj];
            ci = p.first;
            cj = p.second;
        }
        path.push_back(make_pair(0, 0));

        reverse(path.begin(), path.end());

        // 1) Каждую клетку отмечаем '.'
        for (size_t i = 0; i < path.size(); ++i) {
            int pi = path[i].first;
            int pj = path[i].second;
            int gi = 2 * pi + 1;
            int gj = 2 * pj + 1;
            grid[gi][gj] = '.';
        }

        // 2) Между клетками ставим направленные символы
        for (size_t i = 1; i < path.size(); ++i) {
            int ci1 = path[i - 1].first;
            int cj1 = path[i - 1].second;
            int ci2 = path[i].first;
            int cj2 = path[i].second;

            // проверка соседства
            if (abs(ci1 - ci2) + abs(cj1 - cj2) != 1)
                continue;

            int gi1 = 2 * ci1 + 1;
            int gj1 = 2 * cj1 + 1;
            int gi2 = 2 * ci2 + 1;
            int gj2 = 2 * cj2 + 1;

            int mid_i = (gi1 + gi2) / 2;
            int mid_j = (gj1 + gj2) / 2;

            // Горизонтальное движение
            if (ci1 == ci2)
                grid[mid_i][mid_j] = '.';

            // Вертикальное движение
            else if (cj1 == cj2)
                grid[mid_i][mid_j] = '.';
        }
    }


    // ----------------------------
    // 5. Печать результата
    // ----------------------------
    wcout << "Сгенерированный лабиринт с кратчайшим путем (.):\n";
    for (int i = 0; i < HH; ++i) {
        cout << grid[i] << '\n';
    }

    return 0;
}
