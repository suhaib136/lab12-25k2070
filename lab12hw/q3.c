#include <stdio.h>
#include <stdlib.h>

int main() {
    int n, more, i, threshold;
    float *t;
    float max, min;
    int count;
    FILE *fp;

    printf("Enter number of readings: ");
    scanf("%d", &n);

    t = malloc(n * sizeof(float));
    if (!t) return 0;

    for (i = 0; i < n; i++) scanf("%f", t + i);

    printf("Add more readings: ");
    scanf("%d", &more);

    float *temp = realloc(t, (n + more) * sizeof(float));
    if (!temp) {
        free(t);
        return 0;
    }
    t = temp;

    for (i = n; i < n + more; i++) scanf("%f", t + i);

    n += more;

    printf("Enter alert threshold: ");
    scanf("%d", &threshold);

    max = t[0];
    min = t[0];
    count = 0;

    for (i = 0; i < n; i++) {
        if (t[i] > max) max = t[i];
        if (t[i] < min) min = t[i];
        if (t[i] > threshold) count++;
    }

    printf("Highest: %.2f\n", max);
    printf("Lowest: %.2f\n", min);
    printf("Above threshold: %d\n", count);

    fp = fopen("temperature_summary.txt", "w");
    if (fp) {
        fprintf(fp, "Highest Temperature: %.2f\n", max);
        fprintf(fp, "Lowest Temperature: %.2f\n", min);
        fprintf(fp, "Readings Above Threshold: %d\n", count);
        fclose(fp);
    }

    free(t);
    return 0;
}
