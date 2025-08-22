#include <bits/stdc++.h>
using namespace std;

long long baseToDecimal(const string &val, int base) {
    long long res = 0;
    for (char c : val) {
        int d = (isdigit(c) ? c - '0' : tolower(c) - 'a' + 10);
        res = res * base + d;
    }
    return res;
}

long long lagrangeAtZero(const vector<pair<long long,long long>> &pts, int k) {
    long double c = 0;
    for (int i = 0; i < k; i++) {
        long double term = pts[i].second;
        for (int j = 0; j < k; j++) if (i != j)
            term *= (0.0 - pts[j].first) / (pts[i].first - pts[j].first);
        c += term;
    }
    return llround(c);
}

long long processFile(const string &filename) {
    ifstream f(filename);
    if (!f.is_open()) {
        cerr << "Error: Cannot open " << filename << endl;
        return -1;
    }
    string s((istreambuf_iterator<char>(f)), {});
    f.close();

    int n=0, k=0;
    vector<pair<long long,long long>> pts;
    smatch m;

    regex_search(s, m, regex("\"n\"\\s*:\\s*(\\d+)")); n = stoi(m[1]);
    regex_search(s, m, regex("\"k\"\\s*:\\s*(\\d+)")); k = stoi(m[1]);

    regex re("\"(\\d+)\"\\s*:\\s*\\{\\s*\"base\"\\s*:\\s*\"(\\d+)\",\\s*\"value\"\\s*:\\s*\"([0-9a-zA-Z]+)\"");
    auto it = sregex_iterator(s.begin(), s.end(), re);
    for (; it != sregex_iterator(); ++it) {
        int x = stoi((*it)[1]);
        int base = stoi((*it)[2]);
        string val = (*it)[3];
        pts.push_back({x, baseToDecimal(val, base)});
    }

    return lagrangeAtZero(pts, k);
}

int main() {
    cout << "Secret from testcase1.json = " << processFile("testcase1.json") << endl;
    cout << "Secret from testcase2.json = " << processFile("testcase2.json") << endl;
    return 0;
}
