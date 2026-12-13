#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <chrono>
#include <cmath>

using namespace std;

class ExtremeDifficultyMiner {
private:
    int solution[9][9];
    int puzzle[9][9];
    int rowMask[9], colMask[9], boxMask[9];
    mt19937 rng;

    inline int getBox(int r, int c) { return (r / 3) * 3 + (c / 3); }

    void syncMasks(int b[9][9]) {
        for (int i = 0; i < 9; ++i) rowMask[i] = colMask[i] = boxMask[i] = 0;
        for (int r = 0; r < 9; ++r) {
            for (int c = 0; c < 9; ++c) {
                if (b[r][c] != 0) {
                    int bit = 1 << (b[r][c] - 1);
                    rowMask[r] |= bit;
                    colMask[c] |= bit;
                    boxMask[getBox(r, c)] |= bit;
                }
            }
        }
    }

    // Sinh bảng đáp án gốc hoàn chỉnh
    bool generateSolution(int idx) {
        if (idx == 81) return true;
        int r = idx / 9, c = idx % 9;
        int used = rowMask[r] | colMask[c] | boxMask[getBox(r, c)];
        vector<int> digits;
        for (int d = 1; d <= 9; ++d)
            if (!(used & (1 << (d - 1)))) digits.push_back(d);
        shuffle(digits.begin(), digits.end(), rng);

        for (int d : digits) {
            int bit = 1 << (d - 1);
            solution[r][c] = d;
            rowMask[r] |= bit; colMask[c] |= bit; boxMask[getBox(r, c)] |= bit;
            if (generateSolution(idx + 1)) return true;
            solution[r][c] = 0;
            rowMask[r] &= ~bit; colMask[c] &= ~bit; boxMask[getBox(r, c)] &= ~bit;
        }
        return false;
    }

    // Bộ giải tích hợp Naked Singles + Hidden Singles + MRV
    // Càng khó giải bằng logic cơ bản, số nodes (lần đoán) càng bùng nổ
    void solveHeavy(int b[9][9], int& solCount, long long& nodes) {
        if (solCount > 1) return;
        nodes++;

        // 1. Lan truyền ràng buộc (Naked Singles) liên tục cho đến khi bế tắc
        vector<pair<int, int>> forced;
        bool changed = true;
        while (changed) {
            changed = false;
            for (int r = 0; r < 9; ++r) {
                for (int c = 0; c < 9; ++c) {
                    if (b[r][c] == 0) {
                        int used = rowMask[r] | colMask[c] | boxMask[getBox(r, c)];
                        int avail = (~used) & 0x1FF;
                        if (avail == 0) {
                            // Hoàn tác các ô đã điền ép trước khi quay lui
                            for (auto& p : forced) {
                                int bit = 1 << (b[p.first][p.second] - 1);
                                b[p.first][p.second] = 0;
                                rowMask[p.first] &= ~bit; colMask[p.second] &= ~bit; boxMask[getBox(p.first, p.second)] &= ~bit;
                            }
                            return;
                        }
                        if ((avail & (avail - 1)) == 0) { // Chỉ có đúng 1 ứng viên
                            int d = __builtin_ctz(avail) + 1;
                            b[r][c] = d;
                            rowMask[r] |= avail; colMask[c] |= avail; boxMask[getBox(r, c)] |= avail;
                            forced.push_back({r, c});
                            changed = true;
                        }
                    }
                }
            }
        }

        // 2. Tìm ô có ít lựa chọn nhất (MRV) để rẽ nhánh đoán
        int minChoices = 10, bestR = -1, bestC = -1, bestMask = 0;
        for (int r = 0; r < 9; ++r) {
            for (int c = 0; c < 9; ++c) {
                if (b[r][c] == 0) {
                    int used = rowMask[r] | colMask[c] | boxMask[getBox(r, c)];
                    int avail = (~used) & 0x1FF;
                    int cnt = __builtin_popcount(avail);
                    if (cnt < minChoices) {
                        minChoices = cnt;
                        bestR = r; bestC = c; bestMask = avail;
                    }
                }
            }
        }

        if (bestR == -1) {
            solCount++;
        } else {
            while (bestMask) {
                int bit = bestMask & -bestMask;
                bestMask -= bit;
                int d = __builtin_ctz(bit) + 1;

                b[bestR][bestC] = d;
                rowMask[bestR] |= bit; colMask[bestC] |= bit; boxMask[getBox(bestR, bestC)] |= bit;

                solveHeavy(b, solCount, nodes);

                b[bestR][bestC] = 0;
                rowMask[bestR] &= ~bit; colMask[bestC] &= ~bit; boxMask[getBox(bestR, bestC)] &= ~bit;

                if (solCount > 1) break;
            }
        }

        // Hoàn tác các ô điền ép
        for (auto& p : forced) {
            int bit = 1 << (b[p.first][p.second] - 1);
            b[p.first][p.second] = 0;
            rowMask[p.first] &= ~bit; colMask[p.second] &= ~bit; boxMask[getBox(p.first, p.second)] &= ~bit;
        }
    }

    // Đánh giá độ khó: Trả về -1 nếu vô nghiệm hoặc đa nghiệm
    long long evaluateDifficulty(int target[9][9]) {
        int temp[9][9];
        for (int r = 0; r < 9; ++r)
            for (int c = 0; c < 9; ++c) temp[r][c] = target[r][c];
        syncMasks(temp);
        int solCount = 0;
        long long nodes = 0;
        solveHeavy(temp, solCount, nodes);
        return (solCount == 1) ? nodes : -1;
    }

public:
    ExtremeDifficultyMiner() {
        rng.seed(chrono::steady_clock::now().time_since_epoch().count());
    }

    // Thuật toán leo đồi + Luyện kim mô phỏng tìm độ khó cực hạn
    void mineHardestPuzzle(int maxSteps = 5000) {
        for (int r = 0; r < 9; ++r)
            for (int c = 0; c < 9; ++c) solution[r][c] = 0;
        syncMasks(solution);
        generateSolution(0);

        for (int r = 0; r < 9; ++r)
            for (int c = 0; c < 9; ++c) puzzle[r][c] = solution[r][c];

        // Rút gọn ban đầu xuống mức tối thiểu cục bộ
        vector<int> initCells(81);
        for (int i = 0; i < 81; ++i) initCells[i] = i;
        shuffle(initCells.begin(), initCells.end(), rng);
        for (int idx : initCells) {
            int r = idx / 9, c = idx % 9;
            int bak = puzzle[r][c];
            puzzle[r][c] = 0;
            if (evaluateDifficulty(puzzle) == -1) puzzle[r][c] = bak;
        }

        long long currentScore = evaluateDifficulty(puzzle);
        int bestPuzzle[9][9];
        long long bestScore = currentScore;
        for (int r = 0; r < 9; ++r)
            for (int c = 0; c < 9; ++c) bestPuzzle[r][c] = puzzle[r][c];

        uniform_real_distribution<double> prob(0.0, 1.0);

        // Vòng lặp tối ưu hóa độ khó
        for (int step = 1; step <= maxSteps; ++step) {
            vector<int> clues, blanks;
            for (int i = 0; i < 81; ++i) {
                if (puzzle[i / 9][i % 9] != 0) clues.push_back(i);
                else blanks.push_back(i);
            }

            if (clues.empty() || blanks.empty()) continue;

            // Đột biến cấu trúc:
            // 70% cơ hội: Bịt 1 ô trống (từ đáp án) và Xóa 1 hoặc 2 ô gợi ý hiện tại
            // 30% cơ hội: Xóa trực tiếp 1 ô gợi ý
            int candidate[9][9];
            for (int r = 0; r < 9; ++r)
                for (int c = 0; c < 9; ++c) candidate[r][c] = puzzle[r][c];

            if (prob(rng) < 0.7) {
                int addIdx = blanks[rng() % blanks.size()];
                candidate[addIdx / 9][addIdx % 9] = solution[addIdx / 9][addIdx % 9];

                int rem1 = clues[rng() % clues.size()];
                candidate[rem1 / 9][rem1 % 9] = 0;

                if (clues.size() > 20 && prob(rng) < 0.5) {
                    int rem2 = clues[rng() % clues.size()];
                    candidate[rem2 / 9][rem2 % 9] = 0;
                }
            } else {
                int rem = clues[rng() % clues.size()];
                candidate[rem / 9][rem % 9] = 0;
            }

            long long newScore = evaluateDifficulty(candidate);
            if (newScore == -1) continue; 

            double temp = 100.0 * pow(0.999, step);
            double delta = (double)(newScore - currentScore);

            if (delta >= 0 || prob(rng) < exp(delta / temp)) {
                currentScore = newScore;
                for (int r = 0; r < 9; ++r)
                    for (int c = 0; c < 9; ++c) puzzle[r][c] = candidate[r][c];

                if (currentScore > bestScore) {
                    bestScore = currentScore;
                    for (int r = 0; r < 9; ++r)
                        for (int c = 0; c < 9; ++c) bestPuzzle[r][c] = puzzle[r][c];
                }
            }
        }

        int clueCount = 0;
        for (int r = 0; r < 9; ++r) {
            if (r % 3 == 0 && r != 0) cout << "------+-------+------\n";
            for (int c = 0; c < 9; ++c) {
                if (c % 3 == 0 && c != 0) cout << "| ";
                if (bestPuzzle[r][c] == 0) cout << ". ";
                else {
                    cout << bestPuzzle[r][c] << " ";
                    clueCount++;
                }
            }
            cout << "\n";
        }
        cout << "\nSo o goi y: " << clueCount;
        cout << "\nDiem do kho : " << bestScore << "\n";
    }
};

int main() {
    ExtremeDifficultyMiner miner;
    miner.mineHardestPuzzle(8000);
    return 0;
}
