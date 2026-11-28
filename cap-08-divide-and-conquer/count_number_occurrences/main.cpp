#include <iostream>

using namespace std;

void count_occurrences(int A[], int *occurrences, int ini, int fin) {
    if (ini < fin) {
        int med = ini + (fin - ini) / 2;
        count_occurrences(A, occurrences, ini, med);
        count_occurrences(A, occurrences, med + 1, fin);
    } else if (ini == fin) {
        occurrences[A[ini]] = occurrences[A[ini]] + 1;
    }
}

int main() {
    //{'A','F','B','F','F','C','C','F'}
    /*
     * Mapping:
     * A: 1
     * B: 2
     * C: 3
     * F: 5
     *
     * Output: Polo 5, cantidad 4
     */
    //int A[] = {38, 3, 43, 3, 9, 82, 10};

    int A[] = {1, 5, 2, 5, 5, 3, 3, 5};
    int occurrences[26] = {0};
    int N = sizeof(A) / sizeof(A[0]);
    count_occurrences(A, occurrences, 0, N - 1);
    int max_occurrences = 0;
    int tshirt_code = 0;
    for (int i = 0; i < 26; i++) {
        if (max_occurrences < occurrences[i]) {
            max_occurrences = occurrences[i];
            tshirt_code = i;
        }
    }
    cout << tshirt_code << " " << max_occurrences << endl;
    return 0;
}