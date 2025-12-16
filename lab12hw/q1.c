#include <stdio.h>
#include <stdlib.h>

int main() {
    int n, more, i, threshold;
    int *steps;
    int max, total, count;
    FILE *fp;

    printf("Enter number of hours: ");
    scanf("%d", &n);

    steps = (int*)malloc(n * sizeof(int));

    for (i = 0; i < n; i++) {
        scanf("%d", steps + i);
    }

    printf("Add more hours: ");
    scanf("%d", &more);

    steps = (int*)realloc(steps, (n + more) * sizeof(int));

    for (i = n; i < n + more; i++) {
        scanf("%d", steps + i);
    }

    n += more;

    max = *(steps);
    total = 0;
    count = 0;

    printf("Enter threshold: ");
    scanf("%d", &threshold);

    for (i = 0; i < n; i++) {
        if (*(steps + i) > max) max = *(steps + i);
        total += *(steps + i);
        if (*(steps + i) > threshold) count++;
    }

    printf("Max: %d\n", max);
    printf("Total: %d\n", total);
    printf("Above threshold: %d\n", count);

    fp = fopen("fitness_tracker.txt", "w");
    for (i = 0; i < n; i++) fprintf(fp, "%d\n", *(steps + i));
    fclose(fp);

    free(steps);
    return 0;
}
q2