#include <stdio.h>
#include <stdlib.h>

int main() {
    int n, more, i;
    float rate;
    float *d;
    float total, max;
    FILE *fp;

    printf("Enter number of rentals: ");
    scanf("%d", &n);

    d = malloc(n * sizeof(float));
    if (!d) return 0;

    printf("Enter durations:\n");
    for (i = 0; i < n; i++) scanf("%f", d + i);

    printf("Add more rentals: ");
    scanf("%d", &more);

    float *temp = realloc(d, (n + more) * sizeof(float));
    if (!temp) {
        free(d);
        return 0;
    }
    d = temp;

    for (i = n; i < n + more; i++) scanf("%f", d + i);

    n += more;

    printf("Enter cost rate per unit time: ");
    scanf("%f", &rate);

    total = 0;
    max = d[0];

    for (i = 0; i < n; i++) {
        total += d[i];
        if (d[i] > max) max = d[i];
    }

    printf("Total rental time: %.2f\n", total);
    printf("Highest rental duration: %.2f\n", max);

    fp = fopen("Rental_Invoices.txt", "w");
    if (fp) {
        for (i = 0; i < n; i++)
            fprintf(fp, "Rental %d: Duration=%.2f Cost=%.2f\n",
                    i + 1, d[i], d[i] * rate);
        fprintf(fp, "Total Rental Time: %.2f\n", total);
        fprintf(fp, "Highest Duration: %.2f\n", max);
        fclose(fp);
    }

    free(d);
    return 0;
}
