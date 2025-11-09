#include <iostream>
#include <vector>
#include <cmath>
#include <limits>

using namespace std;

const int MAX_VALUE = 1e9;

vector<int> selected;

int maxval(int value, vector<int> &weights, vector<int> &values, int n, vector<vector<int>> &obt) {
    if (obt[n][value] != -1)
        return obt[n][value];
    if (value <= 0) {
        return obt[n][value] = 0;
    }
    if (n == 0 && value > 0) {
        return obt[n][value] = MAX_VALUE;
    }
    int a = maxval(value - values[n - 1], weights, values, n - 1, obt) + weights[n - 1];
    int b = maxval(value, weights, values, n - 1, obt);
    return obt[n][value] = min(a, b);
}

int minval(int value, vector<int> &weights, vector<int> &values, int n, vector<vector<int>> &obt) {
    for (int i = 0; i <= n; i++) {
        for (int j = 0; j <= value; j++) {
            if (j <= 0) {
                obt[i][j] = 0;
            } else if (i == 0 && j > 0) {
                obt[i][j] = MAX_VALUE;
            } else {
                if (j >= values[i - 1]) {
                    obt[i][j] = min(obt[i - 1][j - values[i - 1]] + weights[i - 1], obt[i - 1][j]);
                } else {
                    obt[i][j] = obt[i - 1][j];
                }
            }
        }
    }
    return obt[n][value];
}

void print(vector<int> &selected) {
    cout << "Indices: ";
    for (auto result : selected) {
        cout << result << " ";
    }
    cout << endl;
}

void printsol(vector<vector<int>> &obt, int n, int capacity, int maxval, vector<int> &weights, vector<int> &values) {
    for (int i = maxval - 1; i >= 0; i--) {
        if (obt[n][i] != -1 && obt[n][i] <= capacity) {
            cout << "Answer: " << i << endl;
            cout << "Used Weight: " << obt[n][i] << endl;

            int j = i;

            int counter = obt[n][i];
            for (int i = n; i > 0 && counter > 0; i--) {
                if (obt[i][j] == obt[i - 1][j]) {
                } else {
                    selected.push_back(i);
                    j -= values[i - 1];
                    counter -= weights[i - 1];
                }
            }
            break;
        }
    }
    print(selected);
    cout << endl;
}

void printinstances(int rounded, int capacity, double theta, int maxval, int n, vector<int> &weights, vector<int> &values) {
    
    cout << "Answer of reduced instance: " << rounded << endl;
    cout << "Answer of reduced instance multiplied by theta: " << rounded * theta << endl;

    vector<int> temp = values;
    int maxtemp = 0;
    for (int j = 0; j < values.size(); j++) {
        temp[j] = ceil(values[j] / theta);
        if (temp[j] > maxtemp) {
            maxtemp = temp[j];
        }
    }
    maxtemp = maxtemp * n;
    vector<vector<int>> obt2(n + 1, vector<int>(maxtemp + 1, -1));
    int result = minval(maxtemp, weights, temp, n, obt2);

    for (int x = maxtemp - 1; x >= 0; x--) {
        if (obt2[n][x] != -1 && obt2[n][x] <= capacity) {
            cout << "Answer of original instance (rounded up): " << rounded << endl;
            cout << "Used Weight: " << obt2[n][x] << endl;
            cout << "Ratio : " << x / (rounded * 1.0) << endl;
           // print(selected);
            break;
        }
    }
    cout << endl;
}

int main() {
    int n, c;
    cin >> n >> c;
    vector<int> weights(n);
    vector<int> values(n);
    int val = 0;

    for (int i = 0; i < n; i++) {
        cin >> values[i] >> weights[i];
        if (values[i] > val) {
            val = values[i];
        }
    }

    int maxval = val * n;

    vector<vector<int>> obt(n + 1, vector<int>(maxval + 1, -1));
    int result = minval(maxval, weights, values, n, obt);

    printsol(obt, n, c, maxval, weights, values);

    double epsilon[] = {0.5, 0.2, 0.1, 0.05};
    for (int i = 0; i < 4; i++) {
        cout << "Rounded Instance with Eps: " << epsilon[i] << endl;
        double theta = epsilon[i] * ((double)maxval / (2 * n * n));
        cout << "Theta: " << theta << endl;

        int maxround = 0;
        for (int j = 0; j < values.size(); j++) {
            int roundval = ceil(values[j] / theta);
            values[j] = roundval;
            if (roundval > maxround) {
                maxround = roundval;
            }
        }

        maxround = maxround * n;
        selected.clear();
        printinstances(maxround, c, theta, maxval, n, weights, values);
    }

    return 0;
}
