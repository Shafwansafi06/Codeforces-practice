#include <iostream>
#include <algorithm>
using namespace std;

int main() {
    int t;
    cin >> t;
    while (t--) {
        long long n, rK, cK, rD, cD;
        cin >> n >> rK >> cK >> rD >> cD;
        long long steps_row = 0;
        if (rK < rD) {
            steps_row = rK;
        } else if (rK > rD) {
            steps_row = n - rK;
        }
        long long steps_col = 0;
        if (cK < cD) {
            steps_col = cK;
        } else if (cK > cD) {
            steps_col = n - cK;
        }
        long long d = max(abs(rK - rD), abs(cK - cD));
        long long answer = steps_row + steps_col;
        if (d == 1) {
            answer++;
        }
        cout << answer << endl;
    }
    return 0;
}