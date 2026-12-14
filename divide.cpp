#include <bits/stdc++.h>
#include "json.hpp"
using namespace std;
using json = nlohmann::json;

struct point{
    int x,y;
}; 

struct Rect {
    double x, y, w, h; 
};



bool isPointInHex(double px, double py, double cx, double cy, double a) {
    double dx = abs(px - cx);
    double dy = abs(py - cy);
    double sqrt3 = sqrt(3.0);
    if (dx > a || dy > (sqrt3 / 2.0) * a) return false;

    
    return (sqrt3 * dx + dy) <= (sqrt3 * a + 1e-9);
}

//hex intersect rectangle

bool hexIntersectsRect(double cx, double cy, double a, const Rect& r) {
    double sqrt3 = sqrt(3.0);
    double halfH = (sqrt3 / 2.0) * a;

    //base 
    if (cx + a < r.x || cx - a > r.x + r.w || cy + halfH < r.y || cy - halfH > r.y + r.h) {
        return false;
    }

    //  Hexagon center inside rectangle
    if (cx >= r.x && cx <= r.x + r.w && cy >= r.y && cy <= r.y + r.h) return true;

    //  Rectangle corners inside hexagon
    double rx[2] = {r.x, r.x + r.w};
    double ry[2] = {r.y, r.y + r.h};
    for (double x : rx) {
        for (double y : ry) {
            if (isPointInHex(x, y, cx, cy, a)) return true;
        }
    }

    //  hex vertices inside rectangle
    double vx[6] = {cx - a, cx - 0.5 * a, cx + 0.5 * a, cx + a, cx + 0.5 * a, cx - 0.5 * a};
    double vy[6] = {cy, cy + halfH, cy + halfH, cy, cy - halfH, cy - halfH};
    for (int i = 0; i < 6; ++i) {
        if (vx[i] >= r.x && vx[i] <= r.x + r.w && vy[i] >= r.y && vy[i] <= r.y + r.h) return true;
    }

   
    return false;
}




int main() {
    ifstream file("Milestone1_input.json");
    if (!file.is_open()) {
        cerr << "Failed to open file\n";
        return 1;
    }

    json input;
    file >> input;

    json allCasesOutput = json::array();
    double sqrt3 = sqrt(3.0);

    for (const auto& testCase : input) {
        double a = testCase["side"];
        vector<Rect> careAreas;

        double minX = 1e18, minY = 1e18;
        double maxX = -1e18, maxY = -1e18;


        for (const auto& rectangle: testCase["care_areas"]) {
            double x=rectangle[0];
            double y=rectangle[1];
            double w=rectangle[2];
            double h=rectangle[3];
           
            Rect r = {rectangle[0], rectangle[1], rectangle[2], rectangle[3]};
            careAreas.push_back(r);
             
            minX = std::min(minX, r.x);
            minY = std::min(minY, r.y);
            maxX = std::max(maxX, r.x + r.w);
            maxY = std::max(maxY, r.y + r.h);
        }
        
        double stepX = 1.5 * a;
        double stepY = sqrt3 * a;
        double halfH = stepY / 2.0;

        //  first hexagon's leftmost , bottom edge 
        double startX = minX + a;
        double startY = minY + halfH;
        
        json caseShots = json::array();

        //spread top and right
        for (int col = 0; startX + col * stepX - a <= maxX; ++col) {
            double cx = startX + col * stepX;
            double yOffset = (col % 2 == 1) ? halfH : 0.0;

            //  1 row less cuz shifted up
            int startRow = (col % 2 == 1) ? -1 : 0;

            for (int row = startRow; startY + row * stepY + yOffset - halfH <= maxY; ++row) {
                double cy = startY + row * stepY + yOffset;

                for (const auto& r : careAreas) {
                    if (hexIntersectsRect(cx, cy, a, r)) {
                        caseShots.push_back({
                            round(cx * 1e6) / 1e6,
                            round(cy * 1e6) / 1e6
                        });
                        break;
                    }
                }
            }
        }

        allCasesOutput.push_back(caseShots);
        cout<<"done";
    }
    ofstream outFile("m1out.json");
    outFile << fixed << setprecision(6) << allCasesOutput.dump(2) << endl;
    return 0;
}




            

             



    