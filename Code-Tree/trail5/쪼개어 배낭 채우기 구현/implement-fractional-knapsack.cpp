#include <iostream>
#include <algorithm>
#include <csignal>

using namespace std;
using pdi = pair<double, int>;

int N, M;
int w[100000];
int v[100000];
pdi a[100000];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    cin >> N >> M;

    for (int i = 0; i < N; i++) {
        cin >> w[i] >> v[i];
        double val = (double)v[i] / w[i];
        a[i] = pdi{ val, i };
    }

    sort(a, a + N);

    double valuation = 0.0;
    double space = (double)M;

    for (int i = N - 1; i >= 0; i--) {
        int idx = a[i].second;

        if (space >= w[idx]) {
            valuation += v[idx];
            space -= w[idx];
        }
        else {
            valuation += (a[i].first * space);
            break;
        }
    }

    
    printf("%.3f", valuation);

    return 0;
}