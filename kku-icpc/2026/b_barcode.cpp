#include "iostream"
#include <algorithm>
#include <string>
#include <utility>
#include <vector>

using namespace std;

int main() {
    int T;
    cin >> T;
    for (int i = 0; i < T; i++) {
        int listed_voters,observed_ballots;
        cin >> listed_voters;
        cin >> observed_ballots;
        vector<pair<int, int>> vote;
        vector<string> voters;
        pair<int, int> wangs_order;
        for (int ii = 0; ii < listed_voters; ii++) {
            string name;
            cin >> name;
            if (name == "wang") {
                wangs_order.first = ii;
            }
            voters.push_back(name);
        }
        for (int ij = 0; ij < observed_ballots+1; ij++) {
            string vote_id;
            int vote_num;
            cin >> vote_id;
            cin >> vote_num;
            int vote_id_base10 = stoull(vote_id, nullptr, 16);
            if (ij == wangs_order.first) {
                wangs_order.second = vote_id_base10;
            }
            vote.push_back(make_pair(vote_id_base10, vote_num));
        }
        
        // print
        //for (pair p: vote) {
        //    cout << p.first << " " << p.second;
        //    cout << "\n";
        //}
        //cout << wangs_order.first << " " << wangs_order.second << "\n";
        struct NameEntry {
            int idx;
            string name;
            int offset;
        };

        vector<NameEntry> offset;
        for (int k = 0; k < observed_ballots + 1; k++) {
            // 1. Calculate the ID offset (difference in hex values)
            int pre_offset = vote[k].first - wangs_order.second;

            if (pre_offset != 0) {
                // 2. Map this offset back to where this person *should* be in the voter list
                // If their ID is lower than Wang's, pre_offset is negative, moving them left of Wang.
                int expected_voter_idx = wangs_order.first + pre_offset;
        
                if (expected_voter_idx >= 0 && expected_voter_idx < listed_voters && (pre_offset >= 2 || pre_offset <= -2)) {
                    //offset.push_back(make_pair(k, pre_offset));
                    offset.push_back(NameEntry{k, voters[wangs_order.first + pre_offset], pre_offset});
                }
            }
        }

        offset.push_back(NameEntry{wangs_order.first, "wang", 0});
        sort(offset.begin(), offset.end(), [](const NameEntry& a, const NameEntry& b) {
            return a.name < b.name; 
        });

        cout << offset.size() << "\n";
        for (NameEntry ki: offset) {
            string voter_name = voters[wangs_order.first + ki.offset];
            int candidate_num = vote[ki.idx].second;
    
            cout << voter_name << " " << candidate_num << "\n";
        }
    }
}