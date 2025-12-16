#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

struct Student {
    char studentName[50];
    char rollNumber[20];
    int seatNumber;
};

int isAlphaNum(char *s, int i) {
    if (s[i] == '\0') return 1;
    if (!isalnum(s[i])) return 0;
    return isAlphaNum(s, i + 1);
}

int main() {
    int n, more, i;
    struct Student *list;
    FILE *fp;

    printf("Enter number of students: ");
    scanf("%d", &n);

    list = malloc(n * sizeof(struct Student));
    if (!list) return 0;

    for (i = 0; i < n; i++) {
        printf("Name: ");
        scanf("%s", list[i].studentName);
        do {
            printf("Roll: ");
            scanf("%s", list[i].rollNumber);
        } while (!isAlphaNum(list[i].rollNumber, 0));
        printf("Seat: ");
        scanf("%d", &list[i].seatNumber);
    }

    printf("Add more students: ");
    scanf("%d", &more);

    struct Student *temp = realloc(list, (n + more) * sizeof(struct Student));
    if (!temp) {
        free(list);
        return 0;
    }
    list = temp;

    for (i = n; i < n + more; i++) {
        printf("Name: ");
        scanf("%s", list[i].studentName);
        do {
            printf("Roll: ");
            scanf("%s", list[i].rollNumber);
        } while (!isAlphaNum(list[i].rollNumber, 0));
        printf("Seat: ");
        scanf("%d", &list[i].seatNumber);
    }

    n += more;

    fp = fopen("seating.txt", "w");
    if (fp) {
        for (i = 0; i < n; i++)
            fprintf(fp, "%s %s %d\n", list[i].studentName, list[i].rollNumber, list[i].seatNumber);
        fclose(fp);
    }

    free(list);
    return 0;
}
