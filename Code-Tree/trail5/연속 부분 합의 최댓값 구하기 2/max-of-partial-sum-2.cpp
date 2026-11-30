#include <iostream>

using namespace std;

int n;
int a[100000];

int main() {
    cin >> n;
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    int sum = 0;
    int ret = -1000 * 100000;

    for (int i = 0; i < n; i++) {
        if(sum < 0){
            sum = a[i];
        }
        else{
            sum += a[i];
        }
        ret = max(ret, sum);
    }

    cout << ret;

    return 0;
}
