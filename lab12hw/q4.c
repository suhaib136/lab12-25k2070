#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Log {
    char bookTitle[50];
    char memberID[20];
    char checkoutTime[20];
    int returnDueDays;
    int dueDate;
};

int main() {
    int n, more, i;
    struct Log *logs;
    FILE *fp;

    printf("Enter number of logs: ");
    scanf("%d", &n);

    logs = malloc(n * sizeof(struct Log));
    if (!logs) return 0;

    for (i = 0; i < n; i++) {
        printf("Book Title: ");
        scanf("%s", logs[i].bookTitle);
        printf("Member ID: ");
        scanf("%s", logs[i].memberID);
        printf("Checkout Time (day number): ");
        scanf("%s", logs[i].checkoutTime);
        printf("Return Due Days: ");
        scanf("%d", &logs[i].returnDueDays);
        logs[i].dueDate = atoi(logs[i].checkoutTime) + logs[i].returnDueDays;
    }

    printf("Add more logs: ");
    scanf("%d", &more);

    struct Log *temp = realloc(logs, (n + more) * sizeof(struct Log));
    if (!temp) {
        free(logs);
        return 0;
    }
    logs = temp;

    for (i = n; i < n + more; i++) {
        printf("Book Title: ");
        scanf("%s", logs[i].bookTitle);
        printf("Member ID: ");
        scanf("%s", logs[i].memberID);
        printf("Checkout Time (day number): ");
        scanf("%s", logs[i].checkoutTime);
        printf("Return Due Days: ");
        scanf("%d", &logs[i].returnDueDays);
        logs[i].dueDate = atoi(logs[i].checkoutTime) + logs[i].returnDueDays;
    }

    n += more;

    fp = fopen("library_logs.csv", "a");
    if (fp) {
        for (i = 0; i < n; i++)
            fprintf(fp, "%s,%s,%s,%d,%d\n",
                    logs[i].bookTitle,
                    logs[i].memberID,
                    logs[i].checkoutTime,
                    logs[i].returnDueDays,
                    logs[i].dueDate);
        fclose(fp);
    }

    free(logs);
    return 0;
}
