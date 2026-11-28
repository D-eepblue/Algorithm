#include <iostream>

using namespace std;

int n, k;
int coins[10];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    cin >> n >> k;
    for (int i = 0; i < n; i++) {
        cin >> coins[i];
    }

    int cnt = 0;
    int coin_idx = n - 1;

    while(k > 0){
        int coin = coins[coin_idx];

        if(coin > k){
            coin_idx--;
            continue;
        }
        
        k-=coin;
        cnt++;
    }

    cout << cnt;

    return 0;
}
