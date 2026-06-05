#include <iostream>
#include <vector>
#include <map>
#include <set>
#include <sstream>
#include <algorithm>
using namespace std;

string toLower(string s) {
    transform(s.begin(), s.end(), s.begin(), ::tolower);
    return s;
}

int main() {
    int num_of_state, num_of_input;

    cout << "Masukkan jumlah state : ";
    cin >> num_of_state;
    cout << "Masukkan jumlah simbol input: ";
    cin >> num_of_input;

    vector<string> state(num_of_state);
    vector<string> input(num_of_input);

    cout << "Masukkan nama-nama state: ";
    for (int i = 0; i < num_of_state; i++) {
        string s;
        cin >> s;
        s = toLower(s);
        bool duplicate = false;
        for (int k = 0; k < i; k++) {
            if (state[k] == s) {
                duplicate = true;
                break;
            }
        }
        if (duplicate) {
            cout << "  '" << s << "' sudah ada! State: ";
            i--;
            continue;
        }
        state[i] = s;
    }

    cout << "Masukkan simbol input (gunakan 'eps' untuk epsilon): ";
    for (int i = 0; i < num_of_input; i++) {
        string s;
        cin >> s;
        s = toLower(s);
        bool duplicate = false;
        for (int k = 0; k < i; k++) {
            if (input[k] == s) {
                duplicate = true;
                break;
            }
        }
        if (duplicate) {
            cout << "  '" << s << "' sudah ada! Input: ";
            i--;
            continue;
        }
        input[i] = s;
    }

    set<string> validStates(state.begin(), state.end());

    map<string, map<string, set<string>>> transitionTable;

    cin.ignore();
    cout << "\n--- Transition Table ---\n";
    cout << "(Masukkan state tujuan dipisah dengan spasi, atau enter untuk set kosong)\n\n";

    for (int i = 0; i < num_of_state; i++) {
        for (int j = 0; j < num_of_input; j++) {
            cout << "d(" << state[i] << ", " << input[j] << ") = ";
            string line;
            getline(cin, line);

            set<string> hasil;
            istringstream iss(line);
            string token;
            bool valid = true;

            while (iss >> token) {
                token = toLower(token);
                if (validStates.count(token) == 0 && token != "eps") {
                    cout << "  '" << token << "' tidak dikenali! Ulangi.\n";
                    valid = false;
                    break;
                }
                hasil.insert(token);
            }

            if (!valid) {
                j--;
                continue;
            }

            transitionTable[state[i]][input[j]] = hasil;
        }
    }

    bool hasEpsilon = false, hasMultiple = false, hasEmpty = false;

    for (int i = 0; i < num_of_state; i++) {
        for (int j = 0; j < num_of_input; j++) {
            string st  = state[i];
            string sym = input[j];
            set<string> destinations = transitionTable[st][sym];

            if (sym == "eps" && destinations.size() > 0) {
                hasEpsilon = true;
            }
            if (destinations.size() > 1) {
                hasMultiple = true;
            }
            if (destinations.size() == 0) {
                hasEmpty = true;
            }
        }
    }

    cout << "\nHasil Akhir: ";
    if (hasEpsilon) {
        cout << "e-NFA\n";
    } else if (hasMultiple || hasEmpty) {
        cout << "NFA\n";
    } else {
        cout << "DFA\n";
    }

    return 0;
}