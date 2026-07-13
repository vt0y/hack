#include "iostream"
#include <map>
#include <queue>
#include <set>
#include <vector>

using namespace std;

int main() {
    int T;
    cin >> T;
    for (int i = 0; i < T; i++) {
        int num_roads, num_rules, num_floods;
        cin >> num_roads;
        cin >> num_rules;
        cin >> num_floods;


        vector<int> instant_flood_roads;
        for (int j = 0; j < num_floods; j++) {
            int road_flood;
            cin >> road_flood;
            instant_flood_roads.push_back(road_flood);
        }

        map<int, vector<int>> road_flood_effects;

        for (int k = 0; k < num_rules; k++) {
            int main_road;
            int domino_road;
            cin >> main_road;
            cin >> domino_road;
            road_flood_effects[main_road].push_back(domino_road);
        }

        int max_dry_roads = 0;
        for (int immune_road = 1; immune_road <= num_roads; immune_road++) {
            set<int> flooded_roads;
            queue<int> q;
    
            for (int road : instant_flood_roads) {
                if (road != immune_road) {
                    flooded_roads.insert(road);
                    q.push(road);
                }
            }
            // BFS
            while(!q.empty()) {
                int current  = q.front();
                q.pop(); // FIFO

                    if (road_flood_effects.find(current) != road_flood_effects.end()) {
                    for (int neighbor : road_flood_effects[current]) {
                        if (neighbor != immune_road && flooded_roads.find(neighbor) == flooded_roads.end()) {
                            flooded_roads.insert(neighbor);
                            q.push(neighbor); // push neighbours to queue to find inheritance
                        }
                    }
                }
            }
            int dry_count = num_roads - flooded_roads.size();
            max_dry_roads = max(max_dry_roads, dry_count);
        }
        cout << max_dry_roads<< "\n";
    }
}