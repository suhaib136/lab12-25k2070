#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int totalRec(int *a, int n) {
    if (n == 0) return 0;
    return a[n - 1] + totalRec(a, n - 1);
}

int main() {
    int n, more, i;
    int *g;
    int max, maxIndex;
    FILE *fp;
    time_t t;
    char ts[50];

    printf("Enter number of gates: ");
    scanf("%d", &n);

    g = malloc(n * sizeof(int));
    if (!g) return 0;

    for (i = 0; i < n; i++) scanf("%d", g + i);

    printf("Add more gates: ");
    scanf("%d", &more);

    int *temp = realloc(g, (n + more) * sizeof(int));
    if (!temp) {
        free(g);
        return 0;
    }
    g = temp;

    for (i = n; i < n + more; i++) scanf("%d", g + i);

    n += more;

    max = g[0];
    maxIndex = 0;
    for (i = 1; i < n; i++) {
        if (g[i] > max) {
            max = g[i];
            maxIndex = i;
        }
    }

    t = time(NULL);
    strftime(ts, sizeof(ts), "%Y-%m-%d %H:%M:%S", localtime(&t));

    fp = fopen("attendance.txt", "w");
    if (fp) {
        fprintf(fp, "Timestamp: %s\n", ts);
        for (i = 0; i < n; i++)
            fprintf(fp, "Gate %d: %d\n", i + 1, g[i]);
        fprintf(fp, "Total Attendance: %d\n", totalRec(g, n));
        fprintf(fp, "Highest Attendance Gate: %d (%d)\n", maxIndex + 1, max);
        fclose(fp);
    }

    printf("Total Attendance: %d\n", totalRec(g, n));
    printf("Gate with highest attendance: %d\n", maxIndex + 1);

    free(g);
    return 0;
}
