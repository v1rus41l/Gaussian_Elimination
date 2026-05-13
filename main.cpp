#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <stdexcept>
#include <iomanip>

using namespace std;

template <typename T>
class Matrix : public vector<vector<T>> {
public:
    Matrix (int n, int m):
        vector<vector<T>>(n, vector<T>(m, T(0))) {};
    

    void print() {
        for (int i = 0; i < this->size(); i++) {
            for (int j = 0; j < (*this)[0].size(); j++) {
                cout << setw(5) << (*this)[i][j] << " ";
            }
            cout << std::endl;
        }
    }

    void read() {
        for (int i = 0; i < this->size(); i++) {
            for (int j = 0; j < (*this)[0].size(); j++) {
                cin >> (*this)[i][j];
            }
        }
    }

    vector<T> solve() {
        int m = this->size();
        int n =(*this)[0].size();
        const double eps = 1e-9;
        int unknowns = n - 1;

        int row = 0;
        vector<int> pivot_col(m, -1);

        for (int col = 0; col < unknowns && row < m; col++) {
            int max_elem = row;
            for (int k = row + 1; k < m; k++) {
                if (abs((*this)[k][col]) > abs((*this)[max_elem][col])) {
                    max_elem = k;
                }
            }

            if (abs((*this)[max_elem][col]) < eps) {
                continue;
            }

            if (max_elem != row) {
                swap((*this)[row], (*this)[max_elem]);
            }

            pivot_col[row] = col;

            T pivot = (*this)[row][col];
            for (int j = col; j < n; j++) {
                (*this)[row][j] /= pivot;
            }

            for (int k = 0; k < m; k++) {
                if (k == row) {
                    continue;
                }
                T a = (*this)[k][col];
                for (int j = col; j < n; j++) {
                    (*this)[k][j] -= a * (*this)[row][j];
                }
            }
            row++;

        }

        for (int k = 0; k < m; k++) {
            if (pivot_col[k] == -1) {
                if (abs((*this)[k][n - 1]) > eps) {
                    throw runtime_error("Несовместна");
                }
            }
        }

        vector<bool> is_free(unknowns, true);
        for (int k = 0; k < m; k++) {
            if (pivot_col[k] != -1) {
                is_free[pivot_col[k]] = false;
            }
        }

        int free_count = 0;
        for (int k = 0; k < unknowns; k++) {
            if (is_free[k]) {
                free_count++;
            }
        }

        if (free_count > 0) {
            vector<int> t_index(unknowns, 0);
            int ind = 1;
            for (int k = 0; k < unknowns; k++) {
                if (is_free[k]) {
                    t_index[k] = ind;
                    ind++;
                }
            }

            for (int k = 0; k < unknowns; k++) {
                cout << "x" << k + 1 << " = ";

                if (is_free[k]) {
                    cout << "t" << t_index[k] << endl;
                } else {
                    int curr_row = -1;
                    for (int j = 0; j < m; j++) {
                        if (pivot_col[j] == k) {
                            curr_row = j;
                            break;
                        }
                    }

                    cout << (*this)[curr_row][n - 1];
                    for (int l = 0; l < unknowns; l++) {
                        if (is_free[l] && abs((*this)[curr_row][l]) > eps) {
                            T coef = (*this)[curr_row][l];
                            if (coef > 0) {
                                    cout << " - " << coef << "*t" << t_index[l];
                            } else {
                                cout << " + " << (-coef) << "*t" << t_index[l];
                            }
                        }
                    }
                    cout << endl;
                }
            }
            return vector<T>();
        }

        vector<T> answer(unknowns);
        for (int i = 0; i < unknowns; i++) {
            for (int k = 0; k < m; k++) {
                if (pivot_col[k] == i) {
                    answer[i] = (*this)[k][n - 1];
                    break;
                }
            }
        }

        return answer;
    }
};


int main() {
    int m, n;
    cout << "Rows: ";
    cin >> m;
    cout << "Cols: ";
    cin >> n;

    if (m <= 0 || n <= 1) {
        cout << "Incorrect input" << endl;
        return 1;
    }

    Matrix<double> matr(m, n);

    cout << "Enter elements:" << endl;
    matr.read();

    cout << "Your matrix:" << endl;
    matr.print();

    try {
        vector<double> answer = matr.solve();

        if (!answer.empty()) {
            cout << "Answer:" << endl;
            for (int i = 0; i < answer.size(); i++) {
                cout << "x" << i + 1 << " = " << answer[i] << endl;
            }
        }
    }
    catch (runtime_error& e) {
        cout << "Error: " << e.what() << endl;
    }

    return 0;
}