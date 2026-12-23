#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <chrono>
#include <unordered_map>

using namespace std;
using namespace std::chrono;


// Табличный метод (2D-таблица, снизу вверх)
    int knapsack2D(int W, const vector<int>& weights, const vector<int>& values) {
        int n = static_cast<int>(weights.size());
        vector<vector<int>> dp(n + 1, vector<int>(W + 1, 0));
        // Перебираем все предметы
        for (int i = 1; i <= n; ++i) {
            for (int w = 1; w <= W; ++w) {
                if (weights[i - 1] > w) {
                    dp[i][w] = dp[i - 1][w];
                }
                else {
                    dp[i][w] = max(dp[i - 1][w],
                        dp[i - 1][w - weights[i - 1]] + values[i - 1]);
                }
            }
        }
        // Возвращаем итоговую максимальную ценность
        return dp[n][W];
    }

    // Оптимизация по памяти (1D-массив, проход по весам справа налево)
    int knapsack1D(int W, const vector<int>& weights, const vector<int>& values) {
        int n = static_cast<int>(weights.size());
        vector<int> dp(W + 1, 0);
        // Проходим по каждому предмету
        for (int i = 0; i < n; ++i) {
            for (int w = W; w >= weights[i]; --w) {
                dp[w] = max(dp[w], dp[w - weights[i]] + values[i]);
            }
        }
        // Возвращаем максимальную ценность
        return dp[W];
    }

    // Рекурсия с мемоизацией (сверху вниз)
    int knapsackMemoUtil(int i, int w, const vector<int>& weights,
        const vector<int>& values, vector<vector<int>>& memo) {
        if (i < 0 || w == 0) return 0;
        if (memo[i][w] != -1) return memo[i][w];

        if (weights[i] > w) {
            memo[i][w] = knapsackMemoUtil(i - 1, w, weights, values, memo);
        }
        else {
            memo[i][w] = max(
                knapsackMemoUtil(i - 1, w, weights, values, memo),
                knapsackMemoUtil(i - 1, w - weights[i], weights, values, memo) + values[i]
            );
        }
        // Возвращаем максимум
        return memo[i][w];
    }
    // Функция для инициализации таблицы мемоизации
    int knapsackMemo(int W, const vector<int>& weights, const vector<int>& values) {
        int n = static_cast<int>(weights.size());
        vector<vector<int>> memo(n, vector<int>(W + 1, -1));
        return knapsackMemoUtil(n - 1, W, weights, values, memo);
    }

    // LCS с весами символов (табличный)
    struct WeightedLCSResult {
        int maxWeight;
        string subsequence;
    };
    // Функция поиска наибольшей общей подпоследовательности с учётом весов символов
    WeightedLCSResult weightedLCS(const string& X, const string& Y,
        const unordered_map<char, int>& charWeights) {
        int m = static_cast<int>(X.length());
        int n = static_cast<int>(Y.length());
        vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));

        auto getWeight = [&](char ch) {
            auto it = charWeights.find(ch);
            return (it != charWeights.end()) ? it->second : 1; 
            };

        // Заполнение таблицы ДП
        for (int i = 1; i <= m; ++i) {
            for (int j = 1; j <= n; ++j) {
                if (X[i - 1] == Y[j - 1]) {
                    dp[i][j] = dp[i - 1][j - 1] + getWeight(X[i - 1]);
                }
                else {
                    dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
                }
            }
        }

        // Восстановление оптимальной подпоследовательности
        string subseq;
        int i = m, j = n;
        while (i > 0 && j > 0) {
            if (X[i - 1] == Y[j - 1]) {
                subseq.push_back(X[i - 1]);
                --i;
                --j;
            }
            else if (dp[i - 1][j] >= dp[i][j - 1]) {
                --i;
            }
            else {
                --j;
            }
        }
        reverse(subseq.begin(), subseq.end());
        // Возвращаем максимальный вес и восстановленную строк
        return { dp[m][n], subseq };
    }

int main() {
    setlocale(LC_ALL, "ru");

    vector<int> weights = { 2, 3, 4, 5, 6, 7, 8, 9, 10, 12 };
    vector<int> values = { 3, 4, 5, 8, 9, 10, 12, 14, 15, 18 };
    int W = 25;

    cout << "=== Часть 1: Задача о рюкзаке (W = " << W << ", N = " << weights.size() << ") ===\n";

    auto t1 = high_resolution_clock::now();
    int res2D = knapsack2D(W, weights, values);
    auto t2 = high_resolution_clock::now();

    auto t3 = high_resolution_clock::now();
    int res1D = knapsack1D(W, weights, values);
    auto t4 = high_resolution_clock::now();

    auto t5 = high_resolution_clock::now();
    int resMemo = knapsackMemo(W, weights, values);
    auto t6 = high_resolution_clock::now();

    cout << "2D-таблица:            макс. ценность = " << res2D
        << ", время = " << duration_cast<nanoseconds>(t2 - t1).count() << " нс\n";
    cout << "1D-оптимизация:        макс. ценность = " << res1D
        << ", время = " << duration_cast<nanoseconds>(t4 - t3).count() << " нс\n";
    cout << "Рекурсия + мемоизация: макс. ценность = " << resMemo
        << ", время = " << duration_cast<nanoseconds>(t6 - t5).count() << " нс\n";

    string X = "ABCBDAB";
    string Y = "BDCABA";
    unordered_map<char, int> charWeights = {
        { 'A', 5 },{ 'B', 2 },{ 'C', 3 },{ 'D', 4 }
    };

    cout << "\n=== Часть 2: LCS с весами символов ===\n";
    cout << "Строка X: " << X << "\n";
    cout << "Строка Y: " << Y << "\n";
    cout << "Веса: A=5, B=2, C=3, D=4\n";

    auto lcsRes = weightedLCS(X, Y, charWeights);
    cout << "Максимальный суммарный вес LCS: " << lcsRes.maxWeight << "\n";
    cout << "Найденная подпоследовательность: " << lcsRes.subsequence << "\n";

    return 0;
}