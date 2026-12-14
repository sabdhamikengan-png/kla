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

double centre(int a,int x,int y){
    int c1=x-acos120;
    int c2=y-acos120;
}
bool hexliesincarearea{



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

         


        for (const auto& rectangle: testCase["care_areas"]) {
            int x=rectangle[0];
            int y=rectangle[1];
            int w=rectangle[2];
            int h=rectangle[3];
            int count=0;

            Rect r = {rectangle[0], rectangle[1], rectangle[2], rectangle[3]};
            careAreas.push_back(r);

            point c=(centre(a,x,y));

            globalMinX = min(globalMinX, r.x);
            globalMinY = min(globalMinY, r.y);
            globalMaxX = max(globalMaxX, r.x + r.w);
            globalMaxY = max(globalMaxY, r.y + r.h);
        }
    }