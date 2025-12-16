#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Med {
    char name[50];
    int qty;
    float price;
};

int main() {
    int n, choice, i, index;
    struct Med *m;
    FILE *fp;

    printf("Enter number of medicines: ");
    scanf("%d", &n);

    m = malloc(n * sizeof(struct Med));
    if (!m) return 0;

    for (i = 0; i < n; i++) {
        printf("Name: "); scanf("%s", m[i].name);
        printf("Quantity: "); scanf("%d", &m[i].qty);
        printf("Price: "); scanf("%f", &m[i].price);
    }

    while (1) {
        printf("\n1 Add Medicine\n2 Remove Medicine\n3 Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            m = realloc(m, (n + 1) * sizeof(struct Med));
            printf("Name: "); scanf("%s", m[n].name);
            printf("Quantity: "); scanf("%d", &m[n].qty);
            printf("Price: "); scanf("%f", &m[n].price);
            n++;
        }

        else if (choice == 2 && n > 0) {
            printf("Enter index to remove (0 to %d): ", n - 1);
            scanf("%d", &index);
            if (index >= 0 && index < n) {
                for (i = index; i < n - 1; i++) m[i] = m[i + 1];
                n--;
                m = realloc(m, n * sizeof(struct Med));
            }
        }

        else if (choice == 3) break;
    }

    fp = fopen("medicine_inventory.txt", "w");
    if (fp) {
        float total = 0;
        fprintf(fp, "Medicine Inventory\n");
        for (i = 0; i < n; i++) {
            fprintf(fp, "%s %d %.2f\n", m[i].name, m[i].qty, m[i].price);
            total += m[i].qty * m[i].price;
        }
        fprintf(fp, "Total Inventory Value: %.2f\n", total);
        fprintf(fp, "Low Stock Alerts:\n");
        for (i = 0; i < n; i++)
            if (m[i].qty < 10)
                fprintf(fp, "%s: %d\n", m[i].name, m[i].qty);
        fclose(fp);
    }

    free(m);
    return 0;
}
