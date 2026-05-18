#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <chrono>
#include <algorithm>

using namespace std;

// Global variables
string text = "";
int comparisons = 0;

// ─────────────────────────────────────────
// Utility: highlight matches in text
// ─────────────────────────────────────────
void printHighlighted(const string& text, const vector<int>& positions, int patLen) {
    // Mark which indices are inside a match
    vector<bool> inMatch(text.size(), false);
    for (int pos : positions)
        for (int i = pos; i < pos + patLen && i < (int)text.size(); i++)
            inMatch[i] = true;

    bool insideMatch = false;
    for (int i = 0; i < (int)text.size(); i++) {
        if (inMatch[i] && !insideMatch) { cout << "["; insideMatch = true; }
        if (!inMatch[i] && insideMatch) { cout << "]"; insideMatch = false; }
        cout << text[i];
    }
    if (insideMatch) cout << "]";
    cout << "\n";
}

// ─────────────────────────────────────────
// Statistics
// ─────────────────────────────────────────
void printStatistics(const string& algo, int matches, int comps, double ms) {
    cout << "\n--- Statistics ---\n";
    cout << "Algorithm   : " << algo << "\n";
    cout << "Matches     : " << matches << "\n";
    cout << "Comparisons : " << comps << "\n";
    cout << "Time (ms)   : " << ms << "\n";
}

// ─────────────────────────────────────────
// Boyer-Moore (bad character rule only)
// ─────────────────────────────────────────
vector<int> boyerMoore(const string& text, const string& pat, int& comps) {
    vector<int> positions;
    int n = text.size(), m = pat.size();
    if (m == 0 || n == 0) return positions;

    // Bad character table
    int bad[256];
    fill(bad, bad + 256, -1);
    for (int i = 0; i < m; i++)
        bad[(unsigned char)pat[i]] = i;

    int s = 0;
    while (s <= n - m) {
        int j = m - 1;
        while (j >= 0) {
            comps++;
            if (pat[j] != text[s + j]) break;
            j--;
        }
        if (j < 0) {
            positions.push_back(s);
            // Shift by 1 to support overlapping
            s++;
        } else {
            int bc = bad[(unsigned char)text[s + j]];
            int shift = j - bc;
            s += (shift > 1) ? shift : 1;
        }
    }
    return positions;
}

// ─────────────────────────────────────────
// Rabin-Karp
// ─────────────────────────────────────────
vector<int> rabinKarp(const string& text, const string& pat, int& comps) {
    vector<int> positions;
    int n = text.size(), m = pat.size();
    if (m == 0 || n == 0) return positions;

    const int BASE = 256, MOD = 101;
    int hPat = 0, hTxt = 0, h = 1;

    for (int i = 0; i < m - 1; i++) h = (h * BASE) % MOD;
    for (int i = 0; i < m; i++) {
        hPat = (BASE * hPat + pat[i]) % MOD;
        hTxt = (BASE * hTxt + text[i]) % MOD;
    }

    for (int i = 0; i <= n - m; i++) {
        comps++;
        if (hPat == hTxt) {
            // Verify character by character
            bool match = true;
            for (int j = 0; j < m; j++) {
                comps++;
                if (text[i + j] != pat[j]) { match = false; break; }
            }
            if (match) positions.push_back(i);
        }
        if (i < n - m) {
            hTxt = (BASE * (hTxt - text[i] * h) + text[i + m]) % MOD;
            if (hTxt < 0) hTxt += MOD;
        }
    }
    return positions;
}

// ─────────────────────────────────────────
// Menu handlers
// ─────────────────────────────────────────
void loadFile() {
    string filename;
    cout << "Enter file name: ";
    cin >> filename;
    ifstream f(filename);
    if (!f) { cout << "Error: Cannot open file.\n"; return; }
    text = string(istreambuf_iterator<char>(f), istreambuf_iterator<char>());
    cout << "File loaded. (" << text.size() << " characters)\n";
}

void manualInput() {
    cout << "Enter text: ";
    cin.ignore();
    getline(cin, text);
    cout << "Text saved.\n";
}

void boyerMooreSearch() {
    if (text.empty()) { cout << "No text loaded.\n"; return; }
    string pat;
    cout << "Enter pattern: ";
    cin >> pat;

    int comps = 0;
    auto t1 = chrono::high_resolution_clock::now();
    vector<int> res = boyerMoore(text, pat, comps);
    auto t2 = chrono::high_resolution_clock::now();
    double ms = chrono::duration<double, milli>(t2 - t1).count();

    if (res.empty()) {
        cout << "No match found.\n";
    } else {
        cout << "Match positions: ";
        for (int p : res) cout << p << " ";
        cout << "\n";
        printHighlighted(text, res, pat.size());
    }
    printStatistics("Boyer-Moore", res.size(), comps, ms);
}

void rabinKarpSearch() {
    if (text.empty()) { cout << "No text loaded.\n"; return; }
    string pat;
    cout << "Enter pattern: ";
    cin >> pat;

    int comps = 0;
    auto t1 = chrono::high_resolution_clock::now();
    vector<int> res = rabinKarp(text, pat, comps);
    auto t2 = chrono::high_resolution_clock::now();
    double ms = chrono::duration<double, milli>(t2 - t1).count();

    if (res.empty()) {
        cout << "No match found.\n";
    } else {
        cout << "Match positions: ";
        for (int p : res) cout << p << " ";
        cout << "\n";
        printHighlighted(text, res, pat.size());
    }
    printStatistics("Rabin-Karp", res.size(), comps, ms);
}

void compareAlgorithms() {
    if (text.empty()) { cout << "No text loaded.\n"; return; }
    string pat;
    cout << "Enter pattern: ";
    cin >> pat;

    int c1 = 0, c2 = 0;

    auto t1 = chrono::high_resolution_clock::now();
    vector<int> r1 = boyerMoore(text, pat, c1);
    auto t2 = chrono::high_resolution_clock::now();
    double ms1 = chrono::duration<double, milli>(t2 - t1).count();

    auto t3 = chrono::high_resolution_clock::now();
    vector<int> r2 = rabinKarp(text, pat, c2);
    auto t4 = chrono::high_resolution_clock::now();
    double ms2 = chrono::duration<double, milli>(t4 - t3).count();

    cout << "\n--- Comparison ---\n";
    cout << "              Boyer-Moore   Rabin-Karp\n";
    cout << "Matches     : " << r1.size() << "            " << r2.size() << "\n";
    cout << "Comparisons : " << c1 << "           " << c2 << "\n";
    cout << "Time (ms)   : " << ms1 << "         " << ms2 << "\n";
}

// ─────────────────────────────────────────
// Main
// ─────────────────────────────────────────
int main() {
    // Auto-load input.txt at startup
    ifstream f("input.txt");
    if (f) {
        text = string(istreambuf_iterator<char>(f), istreambuf_iterator<char>());
        cout << "input.txt loaded automatically. (" << text.size() << " characters)\n";
    } else {
        cout << "Warning: input.txt not found. Place input.txt in the same folder and restart.\n";
    }

    int choice;
    do {
        cout << "\n====== String Matching ======\n";
        cout << "1. Search Using Boyer-Moore\n";
        cout << "2. Search Using Rabin-Karp\n";
        cout << "3. Compare Algorithms\n";
        cout << "4. Exit\n";
        cout << "Choice: ";
        cin >> choice;

        switch (choice) {
            case 1: boyerMooreSearch(); break;
            case 2: rabinKarpSearch(); break;
            case 3: compareAlgorithms(); break;
            case 4: cout << "Goodbye!\n"; break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 4);

    return 0;
}