#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LINE 100
#define MAX_CLIENTS 20

typedef struct {
    int day, month, year;
    int hour, minute, second;
    char type[24];
    double amount;
} transaction;

typedef struct{
    int id;
    char surname[50];
    char name[50];
    char patronymic[50];
    transaction* transactions;
    int transCount;
    double balance;
}client;

bool isDateInRange(int day, int month, int year, int startDay, int startMonth, int startYear, 
                   int endDay, int endMonth, int endYear) {
    int date = year * 10000 + month * 100 + day;
    int startDate = startYear * 10000 + startMonth * 100 + startDay;
    int endDate = endYear * 10000 + endMonth * 100 + endDay;
    
    return (date >= startDate && date <= endDate);
}

double calculateBalanceForPeriod(client c, int startDay, int startMonth, int startYear,
                                int endDay, int endMonth, int endYear) {
    double balance = 0.0;
    
    for (int i = 0; i < c.transCount; i++) {
        transaction t = c.transactions[i];

        if (isDateInRange(t.day, t.month, t.year, startDay, startMonth, startYear, 
                          endDay, endMonth, endYear)) {
            if (strcmp(t.type, "Приход") == 0) {
                balance += t.amount;
            } else if (strcmp(t.type, "Расход") == 0) {
                balance -= t.amount;
            }
        }
    }
    
    return balance;
}

int main() {
    FILE* file = fopen("laba7.txt", "r");
    if (!file) {
        printf("Ошибка открытия файла\n");
        return 1;
    }
    
    client clients[MAX_CLIENTS];
    int clientCount = 0;

    char line[MAX_LINE];
    while (fgets(line, sizeof(line), file)) {
        if (sscanf(line, "%d", &clients[clientCount].id) == 1) {
            fgets(line, sizeof(line), file);
            sscanf(line, "%s %s %s", clients[clientCount].surname, 
                   clients[clientCount].name, clients[clientCount].patronymic);

            int transCount;
            fgets(line, sizeof(line), file);
            sscanf(line, "%d", &transCount);

            clients[clientCount].transactions = (transaction*)malloc(transCount * sizeof(transaction));
            clients[clientCount].transCount = transCount;

            for (int i = 0; i < transCount; i++) {
                fgets(line, sizeof(line), file);
                sscanf(line, "%d.%d.%d %d:%d:%d %s %lf",
                       &clients[clientCount].transactions[i].day,
                       &clients[clientCount].transactions[i].month,
                       &clients[clientCount].transactions[i].year,
                       &clients[clientCount].transactions[i].hour,
                       &clients[clientCount].transactions[i].minute,
                       &clients[clientCount].transactions[i].second,
                       clients[clientCount].transactions[i].type,
                       &clients[clientCount].transactions[i].amount);
            }
            
            clientCount++;
        }
    }
    
    fclose(file);

    int startDay, startMonth, startYear, endDay, endMonth, endYear;
    printf("Введите начальную дату (дд.мм.гг): ");
    scanf("%d.%d.%d", &startDay, &startMonth, &startYear);
    printf("Введите конечную дату (дд.мм.гг): ");
    scanf("%d.%d.%d", &endDay, &endMonth, &endYear);
    
    double maxBalance = -1000000.0;
    
    for (int i = 0; i < clientCount; i++) {
        clients[i].balance = calculateBalanceForPeriod(clients[i], startDay, startMonth, startYear,
                                                      endDay, endMonth, endYear);
        if (clients[i].balance > maxBalance) {
            maxBalance = clients[i].balance;
        }
    }

    printf("\nКлиенты с максимальным балансом (%.2f) в период с %02d.%02d.%02d по %02d.%02d.%02d:\n", 
           maxBalance, startDay, startMonth, startYear, endDay, endMonth, endYear);
    
    bool found = false;
    for (int i = 0; i < clientCount; i++) {
        if (clients[i].balance == maxBalance) {
            printf("ID: %d, ФИО: %s %s %s\n", 
                   clients[i].id, clients[i].surname, clients[i].name, clients[i].patronymic);
            found = true;
        }
    }
    
    if (!found) {
        printf("Клиенты не найдены.\n");
    }
    
    for (int i = 0; i < clientCount; i++) {
        free(clients[i].transactions);
    }
    
    return 0;
}