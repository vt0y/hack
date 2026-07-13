#include "iostream"
#include <string>
#include <vector>

using namespace std;

int main() {
    int n;
    cin >> n;

    //VERY Important
    cin.ignore();

    vector<string> arraer;
    for (int i = 0; i < n; i++) {
        string po;
        getline(cin, po); // get the whole line!
        arraer.push_back(po);
    }
    for (int j = 0; j < n; j++) {
        for (int k = 0; k < arraer[j].length(); k++) {
            if (arraer[j][k] == 'e' && arraer[j][k+1] != 'z') {
                cout << arraer[j][k]  << "z";
            } else {
                cout << arraer[j][k] ;
            }
        }
        cout << "\n";
    cout << "\n";
    }
}