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
double hexagonarea(double s)
{
    return ((3 * sqrt(3) * 
            (s * s)) / 2);     
}
double rectarea(double w,double l){
    return w*l;
}

int main() {
    ifstream file("Milestone1.json");
    if (!file.is_open()) {
        cerr << "Failed to open input.json\n";
        return 1;
    }

    json input;
    file >> input;

    json allCasesOutput = json::array();
    double sqrt3 = sqrt(3.0);

    for (const auto& testCase : input) {
        double a = testCase["side"];
        vector<Rect> careAreas;

         

        //double globalMinX = 1e18, globalMinY = 1e18;
        //double globalMaxX = -1e18, globalMaxY = -1e18;

        for (const auto& rectangle: testCase["care_areas"]) {

            Rect r = {rectangle[0], rectangle[1], rectangle[2], rectangle[3]};
            careAreas.push_back(r);


            globalMinX = std::min(globalMinX, r.x);
            globalMinY = std::min(globalMinY, r.y);
            globalMaxX = std::max(globalMaxX, r.x + r.w);
            globalMaxY = std::max(globalMaxY, r.y + r.h);
        }
    }