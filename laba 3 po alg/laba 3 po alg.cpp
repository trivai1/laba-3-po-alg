#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <limits>
#include <iomanip>
#include <cstdlib>  

using namespace std;


void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

//  ЗАДАЧА А 

pair<int, vector<int>> findOptimalPathInTriangle(const vector<vector<int>>& triangle) {
    if (triangle.empty()) return { 0, {} };

    int n = triangle.size();
    vector<vector<int>> dp = triangle;  
    vector<vector<int>> parent(n, vector<int>(n, -1));  

    
    for (int i = n - 2; i >= 0; --i) {
        for (int j = 0; j <= i; ++j) {
            if (dp[i + 1][j] > dp[i + 1][j + 1]) {
                dp[i][j] += dp[i + 1][j];
                parent[i][j] = j;  
            }
            else {
                dp[i][j] += dp[i + 1][j + 1];
                parent[i][j] = j + 1;  
            }
        }
    }

    
    vector<int> path;
    int maxSum = dp[0][0];
    int col = 0;

    for (int i = 0; i < n; ++i) {
        path.push_back(triangle[i][col]);
        if (i < n - 1) {
            col = parent[i][col];
        }
    }

    return { maxSum, path };
}

void runTaskA() {
    cout << endl << " Оптимальный путь в треугольнике (максимум) " << endl;

    // Пример треугольника
    vector<vector<int>> triangle = {
        {7},
        {3, 8},
        {8, 1, 0},
        {2, 7, 4, 4},
        {4, 5, 2, 6, 5}
    };

    cout << "Треугольник нагрузок на вершины:" << endl;
    for (size_t i = 0; i < triangle.size(); ++i) {
        cout << string((triangle.size() - i - 1) * 2, ' ');
        for (int val : triangle[i]) {
            cout << setw(4) << val << " ";
        }
        cout << endl;
    }

    auto result = findOptimalPathInTriangle(triangle);

    cout << endl << "РЕЗУЛЬТАТ:" << endl;
    cout << "Максимальная сумма нагрузок: " << result.first << endl;
    cout << "Оптимальный путь (значения вершин): ";
    for (size_t i = 0; i < result.second.size(); ++i) {
        cout << result.second[i];
        if (i < result.second.size() - 1) {
            cout << " -> ";
        }
    }
    cout << endl;

    
    cout << endl << "ввести свой треуг? (y/n): ";
    char choice;
    cin >> choice;

    if (choice == 'y' || choice == 'Y') {
        cout << " кол-во строк треугольника: ";
        int rows;
        cin >> rows;

        vector<vector<int>> customTriangle(rows);
        cout << " значения построчно:" << endl;
        for (int i = 0; i < rows; ++i) {
            customTriangle[i].resize(i + 1);
            for (int j = 0; j <= i; ++j) {
                cin >> customTriangle[i][j];
            }
        }

        auto customResult = findOptimalPathInTriangle(customTriangle);

        cout << endl << "Ваш треугольник:" << endl;
        for (size_t i = 0; i < customTriangle.size(); ++i) {
            cout << string((customTriangle.size() - i - 1) * 2, ' ');
            for (int val : customTriangle[i]) {
                cout << setw(4) << val << " ";
            }
            cout << endl;
        }

        cout << endl << "РЕЗУЛЬТАТ:" << endl;
        cout << "Максимальная сумма: " << customResult.first << endl;
        cout << "Оптимальный путь: ";
        for (size_t i = 0; i < customResult.second.size(); ++i) {
            cout << customResult.second[i];
            if (i < customResult.second.size() - 1) {
                cout << " -> ";
            }
        }
        cout << endl;
    }
}

// ЗАДАЧА Б 

pair<int, vector<pair<int, int>>> findOptimalPathInRectangle(int rows, int cols,
    const vector<vector<int>>& horizontalEdges,
    const vector<vector<int>>& verticalEdges) {
   
    vector<vector<int>> dp(rows, vector<int>(cols, 0));
    vector<vector<pair<int, int>>> parent(rows, vector<pair<int, int>>(cols, { -1, -1 }));

    
    dp[0][0] = 0;

  
    for (int j = 1; j < cols; ++j) {
        dp[0][j] = dp[0][j - 1] + horizontalEdges[0][j - 1];
        parent[0][j] = { 0, j - 1 };
    }

   
    for (int i = 1; i < rows; ++i) {
        dp[i][0] = dp[i - 1][0] + verticalEdges[i - 1][0];
        parent[i][0] = { i - 1, 0 };
    }


    for (int i = 1; i < rows; ++i) {
        for (int j = 1; j < cols; ++j) {
            int fromLeft = dp[i][j - 1] + horizontalEdges[i][j - 1];
            int fromTop = dp[i - 1][j] + verticalEdges[i - 1][j];

            if (fromLeft < fromTop) {
                dp[i][j] = fromLeft;
                parent[i][j] = { i, j - 1 };
            }
            else {
                dp[i][j] = fromTop;
                parent[i][j] = { i - 1, j };
            }
        }
    }

  
    vector<pair<int, int>> path;
    int i = rows - 1, j = cols - 1;

    while (i >= 0 && j >= 0) {
        path.push_back({ i, j });
        if (i == 0 && j == 0) break;
        auto p = parent[i][j];
        i = p.first;
        j = p.second;
    }

    reverse(path.begin(), path.end());
    return { dp[rows - 1][cols - 1], path };
}

void runTaskB() {
    cout << endl << " Оптимальный путь в четырехугольнике (минимум) " << endl;

  
    int rows = 4, cols = 4;

   
    vector<vector<int>> horizontalEdges = {
        {2, 3, 1},
        {4, 1, 5},
        {3, 2, 2},
        {5, 3, 4}
    };

  
    vector<vector<int>> verticalEdges = {
        {4, 1, 5, 2},
        {3, 2, 2, 1},
        {5, 3, 4, 2},
        {2, 4, 1, 3}
    };

    cout << "Граф " << rows << "x" << cols << ":" << endl;
    cout << "Горизонтальные нагрузки на ребра:" << endl;
    for (const auto& row : horizontalEdges) {
        for (int val : row) {
            cout << setw(3) << val << " ";
        }
        cout << endl;
    }

    cout << endl << "Вертикальные нагрузки на ребра:" << endl;
    for (const auto& row : verticalEdges) {
        for (int val : row) {
            cout << setw(3) << val << " ";
        }
        cout << endl;
    }

    auto result = findOptimalPathInRectangle(rows, cols, horizontalEdges, verticalEdges);

    cout << endl << "РЕЗУЛЬТАТ:" << endl;
    cout << "Минимальная сумма нагрузок на ребра: " << result.first << endl;
    cout << "Оптимальный путь (координаты вершин [строка, столбец]):" << endl;
    for (size_t i = 0; i < result.second.size(); ++i) {
        auto& p = result.second[i];
        cout << "(" << p.first << "," << p.second << ")";
        if (i < result.second.size() - 1) {
            cout << " -> ";
        }
        if ((i + 1) % 5 == 0) cout << endl;
    }
    cout << endl;
}

//  ЗАДАЧА В 

pair<int, vector<string>> optimalPowerCalculation(int n) {
    if (n <= 1) return { 0, {} };

    vector<int> dp(n + 1, 0);
    vector<int> parent(n + 1, 0);

 
    for (int i = 1; i <= n; ++i) {
        dp[i] = i - 1;  
        parent[i] = i - 1;
    }

  
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= i; ++j) {
            if (i + j <= n && dp[i] + 1 < dp[i + j]) {
                dp[i + j] = dp[i] + 1;
                parent[i + j] = i;
            }
        }
    }

    
    vector<string> operations;
    int current = n;

    while (current > 1) {
        int prev = parent[current];
        if (prev == current - 1) {
            operations.push_back("x^" + to_string(prev) + " * x = x^" + to_string(current));
        }
        else {
            operations.push_back("x^" + to_string(prev) + " * x^" + to_string(prev) + " = x^" + to_string(current));
        }
        current = prev;
    }

    reverse(operations.begin(), operations.end());
    return { dp[n], operations };
}

void runTaskC() {
    cout << endl << "  Оптимальное возведение в степень " << endl;

   
    vector<int> examples = { 2, 3, 4, 5, 6, 7, 8, 9, 10, 15, 16, 31, 100 };

    cout << "Примеры оптимального возведения в степень:" << endl;
    
    for (int n : examples) {
        if (n <= 15) {  
            auto result = optimalPowerCalculation(n);
            cout << "x^" << setw(3) << n << ": " << setw(2) << result.first
                << " операций" << endl;

            if (n <= 10) {
                cout << "  Последовательность:" << endl;
                for (const auto& op : result.second) {
                    cout << "    " << op << endl;
                }
            }
        }
    }

    
    cout << endl << " степень для расчета: ";
    int n;
    cin >> n;

    if (n <= 0) {
        cout << "Степень должна быть положит числом" << endl;
        return;
    }

    auto result = optimalPowerCalculation(n);

    cout << endl << "РЕЗУЛЬТАТ для x^" << n << ":" << endl;
    cout << "Минимальное количество операций умножения: " << result.first << endl;
    cout << "Оптимальная последовательность операций:" << endl;
    for (const auto& op : result.second) {
        cout << "  " << op << endl;
    }

  
    cout << endl << "Сравнение с наивным методом:" << endl;
    cout << "Оптимальный метод: " << result.first << " операций" << endl;
    cout << "Наивный метод (последовательное умножение): " << n - 1 << " операций" << endl;
    if (result.first < n - 1) {
        cout << "Экономия: " << (n - 1) - result.first << " операций" << endl;
    }
}

//  ЗАДАЧА Г 

string findLongestCommonSubsequence(const string& s1, const string& s2) {
    int m = s1.length();
    int n = s2.length();

    vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));

   
    for (int i = 1; i <= m; ++i) {
        for (int j = 1; j <= n; ++j) {
            if (s1[i - 1] == s2[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1] + 1;
            }
            else {
                dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
            }
        }
    }

    
    string lcs;
    int i = m, j = n;

    while (i > 0 && j > 0) {
        if (s1[i - 1] == s2[j - 1]) {
            lcs = s1[i - 1] + lcs;
            --i;
            --j;
        }
        else if (dp[i - 1][j] > dp[i][j - 1]) {
            --i;
        }
        else {
            --j;
        }
    }

    return lcs;
}

void runTaskD() {
    cout << endl << " Наибольшая общая подпоследовательность " << endl;

    // Примеры
    vector<pair<string, string>> examples = {
        {"ABCDGH", "AEDFHR"},
        {"AGGTAB", "GXTXAYB"},
        {"ABCBDAB", "BDCAB"},
        {"algorithm", "logarithm"},
        {"dynamic", "programming"}
    };

    cout << "Примеры LCS:" << endl;
    cout << "-----------------------------------------" << endl;
    for (const auto& example : examples) {
        string lcs = findLongestCommonSubsequence(example.first, example.second);
        cout << "Строка 1: \"" << example.first << "\"" << endl;
        cout << "Строка 2: \"" << example.second << "\"" << endl;
        cout << "LCS: \"" << lcs << "\" (длина: " << lcs.length() << ")" << endl << endl;
    }

   
    cout << "Ввод первую строку: ";
    string s1, s2;
    cin >> s1;
    cout << "Ввод вторую строку: ";
    cin >> s2;

    string lcs = findLongestCommonSubsequence(s1, s2);

    cout << endl << "РЕЗУЛЬТАТ:" << endl;
    cout << "Строка 1: \"" << s1 << "\"" << endl;
    cout << "Строка 2: \"" << s2 << "\"" << endl;
    cout << "Наибольшая общая подпоследовательность: \"" << lcs << "\"" << endl;
    cout << "Длина: " << lcs.length() << endl;

    // Визуализация совпадений
    cout << endl << "Визуализация совпадений:" << endl;
    cout << "Строка 1: ";
    for (char c : s1) {
        if (lcs.find(c) != string::npos) {
            cout << "[" << c << "]";
        }
        else {
            cout << " " << c << " ";
        }
    }
    cout << endl << "Строка 2: ";
    for (char c : s2) {
        if (lcs.find(c) != string::npos) {
            cout << "[" << c << "]";
        }
        else {
            cout << " " << c << " ";
        }
    }
    cout << endl;
}


void printMenu() {
   
    cout << "     ЛАБОРАТОРНАЯ РАБОТА 3" << endl;
    
    cout << endl << "Выберите задание:" << endl;
    cout << "1. Оптимальный путь в треугольнике (максимум)" << endl;
    cout << "2.  Оптимальный путь в четырехугольнике (минимум)" << endl;
    cout << "3.  Оптимальное возведение в степень" << endl;
    cout << "4.  Наибольшая общая подпоследовательность" << endl;
    cout << "5. Выполнить ВСЕ задачи " << endl;
    cout << "0. Выход" << endl;
    cout << endl << " выбор: ";
}


int main() {
    
    setlocale(LC_ALL, "Russian");

  

    int choice;
    bool running = true;

    while (running) {
        printMenu();
        cin >> choice;

        switch (choice) {
        case 1:
            runTaskA();
            break;
        case 2:
            runTaskB();
            break;
        case 3:
            runTaskC();
            break;
        case 4:
            runTaskD();
            break;
        case 5:
            cout << endl << "ВЫПОЛНЕНИЕ ВСЕХ ЗАДАЧ " << endl;
            runTaskA();
            runTaskB();
            runTaskC();
            runTaskD();
            cout << endl << " ВСЕ ЗАДАЧИ ВЫПОЛНЕНЫ " << endl;
            break;
        case 0:
            running = false;
            cout << endl << "Выход из программы..." << endl;
            break;
        default:
            cout << endl << "Неверный выбор " << endl;
            break;
        }

        if (running && choice != 0) {
            cout << endl << " Enter для продолжения...";
            cin.ignore();
            cin.get();
            clearScreen();
        }
    }

    return 0;
}