#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <filesystem>
#include <unordered_set>
#include <iomanip>
#include "json.hpp"

using namespace std;
using json = nlohmann::json;

struct Rect { double x, y, w, h; };

struct PairHash {
    size_t operator()(const pair<long long, long long>& p) const noexcept {
        return hash<long long>{}(p.first) ^ (hash<long long>{}(p.second) << 1);
    }
};

bool isPointInHex(double px, double py, double cx, double cy, double a) {
    double dx = abs(px - cx);
    double dy = abs(py - cy);
    double sqrt3 = sqrt(3.0);
    if (dx > a || dy > (sqrt3 / 2.0) * a) return false;
    return (sqrt3 * dx + dy) <= (sqrt3 * a + 1e-9);
}

bool segmentsIntersect(double p1x, double p1y, double p2x, double p2y,
                       double q1x, double q1y, double q2x, double q2y) {
    auto ccw = [](double ax, double ay, double bx, double by, double cx, double cy) {
        return (cy - ay) * (bx - ax) > (by - ay) * (cx - ax);
    };
    return (ccw(p1x, p1y, q1x, q1y, q2x, q2y) != ccw(p2x, p2y, q1x, q1y, q2x, q2y)) &&
           (ccw(p1x, p1y, p2x, p2y, q1x, q1y) != ccw(p1x, p1y, p2x, p2y, q2x, q2y));
}

bool hexIntersectsRect(double cx, double cy, double a, const Rect& origR) {
    const double eps = 1e-7;
    if (origR.w <= 2 * eps || origR.h <= 2 * eps) return false;

    // Inset rectangle slightly to ignore zero-area edge/vertex grazes
    Rect r = { origR.x + eps, origR.y + eps, origR.w - 2 * eps, origR.h - 2 * eps };

    double sqrt3 = sqrt(3.0);
    double halfH = (sqrt3 / 2.0) * a;

    // 1. Bounding box rejection
    if (cx + a < r.x || cx - a > r.x + r.w || cy + halfH < r.y || cy - halfH > r.y + r.h) {
        return false;
    }
    // 2. Hexagon center inside rectangle
    if (cx >= r.x && cx <= r.x + r.w && cy >= r.y && cy <= r.y + r.h) {
        return true;
    }
    // 3. Rectangle corners inside hexagon
    double rx[4] = {r.x, r.x + r.w, r.x + r.w, r.x};
    double ry[4] = {r.y, r.y, r.y + r.h, r.y + r.h};
    for (int i = 0; i < 4; ++i) {
        if (isPointInHex(rx[i], ry[i], cx, cy, a)) return true;
    }
    // 4. Hexagon vertices inside rectangle
    double vx[6] = {cx - a, cx - 0.5 * a, cx + 0.5 * a, cx + a, cx + 0.5 * a, cx - 0.5 * a};
    double vy[6] = {cy, cy + halfH, cy + halfH, cy, cy - halfH, cy - halfH};
    for (int i = 0; i < 6; ++i) {
        if (vx[i] >= r.x && vx[i] <= r.x + r.w && vy[i] >= r.y && vy[i] <= r.y + r.h) {
            return true;
        }
    }
    // 5. Edge-to-edge intersection
    for (int i = 0; i < 6; ++i) {
        int nextH = (i + 1) % 6;
        for (int j = 0; j < 4; ++j) {
            int nextR = (j + 1) % 4;
            if (segmentsIntersect(vx[i], vy[i], vx[nextH], vy[nextH], rx[j], ry[j], rx[nextR], ry[nextR])) {
                return true;
            }
        }
    }
    return false;
}

vector<pair<double, double>> generateShotsForOffset(
    const vector<Rect>& careAreas, double a, double startX, double startY) {
    
    const double sqrt3 = sqrt(3.0);
    double stepX = 1.5 * a;
    double stepY = sqrt3 * a;
    double halfH = stepY / 2.0;

    unordered_set<pair<long long, long long>, PairHash> visitedHexes;
    vector<pair<long long, long long>> orderedHexes;

    for (const auto& r : careAreas) {
        long long colMin = static_cast<long long>(floor((r.x - a - startX) / stepX));
        long long colMax = static_cast<long long>(ceil((r.x + r.w + a - startX) / stepX));

        for (long long col = colMin; col <= colMax; ++col) {
            double cx = startX + col * stepX;
            // Use bitwise/modulo safe parity check for negative columns
            double yOffset = ((col & 1LL) != 0) ? halfH : 0.0;

            long long rowMin = static_cast<long long>(floor((r.y - halfH - startY - yOffset) / stepY));
            long long rowMax = static_cast<long long>(ceil((r.y + r.h + halfH - startY - yOffset) / stepY));

            for (long long row = rowMin; row <= rowMax; ++row) {
                if (visitedHexes.count({col, row})) continue;
                double cy = startY + row * stepY + yOffset;
                if (hexIntersectsRect(cx, cy, a, r)) {
                    visitedHexes.insert({col, row});
                    orderedHexes.push_back({col, row});
                }
            }
        }
    }

    sort(orderedHexes.begin(), orderedHexes.end());

    vector<pair<double, double>> shots;
    shots.reserve(orderedHexes.size());
    for (const auto& [col, row] : orderedHexes) {
        double cx = startX + col * stepX;
        double yOffset = ((col & 1LL) != 0) ? halfH : 0.0;
        double cy = startY + row * stepY + yOffset;
        shots.push_back({ round(cx * 1e6) / 1e6, round(cy * 1e6) / 1e6 });
    }
    return shots;
}

int main() {
    cerr << "Working directory: " << filesystem::current_path() << "\n";
    ifstream file("Milestone1_input.json");
    if (!file.is_open()) {
        cerr << "Error: Could not find 'Milestone1_input.json'\n";
        return 1;
    }

    try {
        json input;
        file >> input;
        file.close();

        json allCasesOutput = json::array();
        const double sqrt3 = sqrt(3.0);
        const json& cases = input.is_array() ? input : input.at("test_cases");

        for (size_t idx = 0; idx < cases.size(); ++idx) {
            const auto& testCase = cases[idx];
            double a = testCase.at("side").get<double>();
            if (a <= 1e-12) {
                cerr << "Error in test case " << idx << ": 'side' must be positive.\n";
                return 1;
            }

            vector<Rect> careAreas;
            double minX = 1e18, minY = 1e18;
            for (const auto& rectangle : testCase.at("care_areas")) {
                Rect r = {
                    rectangle.at(0).get<double>(),
                    rectangle.at(1).get<double>(),
                    rectangle.at(2).get<double>(),
                    rectangle.at(3).get<double>()
                };
                careAreas.push_back(r);
                minX = min(minX, r.x);
                minY = min(minY, r.y);
            }

            if (careAreas.empty()) {
                allCasesOutput.push_back(json::array());
                continue;
            }

            double stepX = 1.5 * a;
            double stepY = sqrt3 * a;
            double halfH = stepY / 2.0;

            // Search across a 6x6 grid of phase offsets to find the minimum shot count
            vector<pair<double, double>> bestShots;
            const int samples = 6;
            for (int ix = 0; ix < samples; ++ix) {
                for (int iy = 0; iy < samples; ++iy) {
                    double dx = (stepX * ix) / samples;
                    double dy = (stepY * iy) / samples;
                    auto candidate = generateShotsForOffset(
                        careAreas, a, minX + a - dx, minY + halfH - dy);
                    if (bestShots.empty() || candidate.size() < bestShots.size()) {
                        bestShots = move(candidate);
                    }
                }
            }

            json caseShots = json::array();
            for (const auto& [cx, cy] : bestShots) {
                caseShots.push_back({ cx, cy });
            }

            cerr << "Case " << idx << ": generated " << caseShots.size() << " shots.\n";
            allCasesOutput.push_back(caseShots);
        }

        ofstream fout("i.json");
        if (!fout.is_open()) {
            cerr << "Error: Could not open 'i.json' for writing.\n";
            return 1;
        }
        fout << fixed << setprecision(6) << allCasesOutput.dump(2) << endl;
        fout.close();
        cerr << "Success: Generated i.json\n";
    } catch (const exception& e) {
        cerr << "JSON/Runtime Error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
