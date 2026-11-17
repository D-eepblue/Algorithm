#define _CRT_SECURE_NO_WARNINGS
#include<iostream>
#include<vector>
#include<queue>

using namespace std;

#define MAX_GRID_SIZE 30

struct Catapult {
    int pos;
    int beginTime;
    int interval;
    int stoneWeight;
    int flightDist;
    int stoneCount;
};

struct Stone {
    int cRow, cCol, tRow, tCol;
    int weight;
};

struct qItem {
    int row, col, level;
};

int T, N, M, K;
int waveGrid[MAX_GRID_SIZE][MAX_GRID_SIZE];
int levelGrid[MAX_GRID_SIZE][MAX_GRID_SIZE];
int dr[4] = {-1, 0, 1, 0};
int dc[4] = {0, 1, 0, -1};
vector<Catapult> catapults;
queue<Stone> flightQueue;
queue<Stone> fallQueue;

void inital() {
    catapults.clear();
    flightQueue = fallQueue = {};
    for (int r = 0; r < MAX_GRID_SIZE; r++) {
        for (int c = 0; c < MAX_GRID_SIZE; c++) {
            waveGrid[r][c] = levelGrid[r][c] = 0;
        }
    }
}

bool inRange(int row, int col) {
    return row >= 0 && row < N && col >= 0 && col < M;
}

void move() {
    vector<Stone> backup;

    while (!flightQueue.empty()) {
        Stone top = flightQueue.front();
        flightQueue.pop();
        top.cRow -= 1;

        // 위치에 도달한 경우
        if (top.cRow == top.tRow) {
            fallQueue.push(top);
        }
        else backup.push_back(top);
    }
    for (Stone& st : backup) {
        flightQueue.push(st);
    }
}

int fire(int t) {
    int remainCount = 0;

    for (auto& cat : catapults) {
        if (cat.stoneCount > 0) remainCount++;
        int calTime = t - cat.beginTime;
        if (calTime < 0) continue;
        if (cat.stoneCount <= 0) continue;
        if (calTime % cat.interval != 0) continue;

        if (cat.flightDist == 1) {
            fallQueue.push(Stone{ N - 1, cat.pos, N - cat.flightDist, cat.pos, cat.stoneWeight });
        }
        else {
            flightQueue.push(Stone{ N - 1, cat.pos, N - cat.flightDist, cat.pos, cat.stoneWeight });
        }
        cat.stoneCount -= 1;
        if(cat.stoneCount == 0) remainCount--;
    }

    return remainCount;
}

void bfs(int r, int c, int level) {
    bool visited[MAX_GRID_SIZE][MAX_GRID_SIZE] = { false, };
    queue<qItem> q;
    q.push(qItem{ r, c, level });

    while (!q.empty()) {
        qItem top = q.front();
        q.pop();

        if (visited[top.row][top.col]) continue;

        waveGrid[top.row][top.col] += top.level;
        visited[top.row][top.col] = true;

        for (int d = 0; d < 4; d++) {
            int nr = top.row + dr[d];
            int nc = top.col + dc[d];
            int nlevel = top.level - 5;

            if (!inRange(nr, nc)) continue;
            if (nlevel <= 0) continue;

            q.push(qItem{ nr, nc, nlevel });
        }
    }
}

void score() {
    int total = 0;

    for (int r = 0; r < N; r++) {
        for (int c = 0; c < M; c++) {
            total += max(0, waveGrid[r][c] - levelGrid[r][c]);
        }
    }
    cout << total << " ";
}

void decrease() {
    int tmpGrid[MAX_GRID_SIZE][MAX_GRID_SIZE];

    for (int r = 0; r < N; r++) {
        for (int c = 0; c < M; c++) {
            // 네방향 체크
            int decLevel = 1;

            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d];
                int nc = c + dc[d];

                if (!inRange(nr, nc)) {
                    decLevel = 2;
                    break;
                }
                if (levelGrid[nr][nc] == 0) {
                    decLevel = 2;
                    break;
                }
            }
            tmpGrid[r][c] = max(0, levelGrid[r][c] - decLevel);
        }
    }

    // 복사
    for (int r = 0; r < N; r++) {
        for (int c = 0; c < M; c++) {
            levelGrid[r][c] = tmpGrid[r][c];
        }
    }
}

void fall() {
    while (!fallQueue.empty()) {
        Stone top = fallQueue.front();
        fallQueue.pop();
        bfs(top.cRow, top.cCol, 3 * top.weight);
    }
}

void effect() {
    bool visited[MAX_GRID_SIZE][MAX_GRID_SIZE] = { false, };

    for (int r = 0; r < N; r++) {
        for (int c = 0; c < M; c++) {
            if (visited[r][c]) continue;
            if (waveGrid[r][c] == 0) continue;

            vector<qItem> lst;
            queue<qItem> q;
            int total = 0, cnt = 0;
            
            q.push(qItem{ r, c, waveGrid[r][c] });

            while (!q.empty()) {
                qItem top = q.front();
                q.pop();

                if (visited[top.row][top.col]) continue;
                
                visited[top.row][top.col] = true;
                total += top.level;
                cnt++;
                lst.push_back(top);

                for (int d = 0; d < 4; d++) {
                    int nr = top.row + dr[d];
                    int nc = top.col + dc[d];

                    if (!inRange(nr, nc))continue;
                    if (waveGrid[nr][nc] == 0) continue;

                    q.push(qItem{ nr, nc, waveGrid[nr][nc] });
                }
            }

            int addLevel = total / cnt;

            for (auto& item : lst) {
                levelGrid[item.row][item.col] += addLevel;
            }
        }
    }
}

void wave() {
    for (int c = 0; c < M - 1; c++) {
        for (int r = 0; r < N; r++) {
            levelGrid[r][c] = levelGrid[r][c + 1];
        }
    }
    for (int r = 0; r < N; r++) {
        levelGrid[r][M - 1] = 0;
    }
}

int main() {
    cin >> T;

    for (int tc = 1; tc <= T; tc++) {
        cin >> N >> M >> K;

        // inital
        inital();

        for (int i = 0; i < K; i++) {
            int c, s, d, a, h, p;
            cin >> c >> s >> d >> a >> h >> p;
            catapults.push_back(Catapult{ c, s, d, a, h, p });
        }

        cout << "#" << tc << " ";

        for (int t = 1; t <= 50; t++) {
            move();
            int remainCount = fire(t);
            fall();
            score();
            decrease();
            wave();
            effect();

            // 조기 종료
            if (remainCount == 0 && flightQueue.size() == 0) break;

            // wave 초기화
            for (int r = 0; r < N; r++) {
                for (int c = 0; c < M; c++) {
                    waveGrid[r][c] = 0;
                }
            }
        }
        cout << "\n";
    }

    return 0;
}