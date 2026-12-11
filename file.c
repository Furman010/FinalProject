#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "store.h"

void import_file(const char *filename)
{
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("ERR FILE_OPEN\n");
        return;
    }

    char line[256];
    int count = 0;

    while (fgets(line, sizeof line, fp) != NULL) {

        line[strcspn(line, "\r\n")] = '\0';

        char *p1 = strstr(line, "###");
        char *p2 = strstr(line, "@@@");
        char *p3 = strstr(line, "&&&");

        if (p1 == NULL || p2 == NULL || p3 == NULL) continue;

        *p1 = '\0';
        *p2 = '\0';
        *p3 = '\0';

        char *pid = line;
        char *name = p1 + 3;
        int qty = atoi(p2 + 3);
        int cost = atoi(p3 + 3);

        add_batch(pid,name,qty,cost);

        count++;
    }

    fclose(fp);
    printf("OK IMPORT %d\n", count);
}

static void read_line(FILE *fp, char *line, int size)
{
    if (fgets(line, size, fp) == NULL) line[0] = '\0';
    line[strcspn(line, "\r\n")] = '\0';     /* 只去換行，保留空格 */
}

void save_file(const char *filename)
{
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) { printf("ERR FILE_OPEN\n"); return; }

    int np = 0, nb = 0;
    for (Product *p = products; p != NULL; p = p->next) {
        np++;
        for (Batch *b = p->first; b != NULL; b = b->next) nb++;
    }

    fprintf(fp, "NEXT_BATCH %d\nPRODUCTS %d\n", next_batch_id, np);
    for (Product *p = products; p != NULL; p = p->next)
        fprintf(fp, "%s %d\n%s\n", p->id, p->price, p->name);

    fprintf(fp, "PROMO %d\n", promo.active);
    if (promo.active)
        fprintf(fp, "%s %d %s %d\n", promo.a, promo.n, promo.b, promo.percent);

    fprintf(fp, "TOTALS %d %d %d\nBATCHES %d\n", revenue, cogs, gift_total, nb);
    for (Product *p = products; p != NULL; p = p->next)
        for (Batch *b = p->first; b != NULL; b = b->next)
            fprintf(fp, "%s %d %d %d\n", p->id, b->id, b->qty, b->cost);

    fclose(fp);
    printf("OK SAVE\n");
}

void load_file(const char *filename)
{
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) { printf("ERR FILE_OPEN\n"); return; }

    free_carts();               /* 開檔成功才清除舊資料 */
    free_all();
    promo.active = 0;

    char line[256], pid[16];
    int next = 1, count = 0;

    read_line(fp, line, sizeof line);
    sscanf(line, "NEXT_BATCH %d", &next);

    read_line(fp, line, sizeof line);
    sscanf(line, "PRODUCTS %d", &count);
    for (int i = 0; i < count; i++) {
        int price;
        read_line(fp, line, sizeof line);
        sscanf(line, "%15s %d", pid, &price);
        read_line(fp, line, sizeof line);       /* 名稱 */
        add_product(pid, line)->price = price;
    }

    read_line(fp, line, sizeof line);
    sscanf(line, "PROMO %d", &promo.active);
    if (promo.active) {
        read_line(fp, line, sizeof line);
        sscanf(line, "%15s %d %15s %d",
               promo.a, &promo.n, promo.b, &promo.percent);
    }

    read_line(fp, line, sizeof line);
    sscanf(line, "TOTALS %d %d %d", &revenue, &cogs, &gift_total);

    read_line(fp, line, sizeof line);
    sscanf(line, "BATCHES %d", &count);
    for (int i = 0; i < count; i++) {
        int id, qty, cost;
        read_line(fp, line, sizeof line);
        sscanf(line, "%15s %d %d %d", pid, &id, &qty, &cost);
        next_batch_id = id;                     /* 保留原本的批次 ID */
        add_batch(pid, "", qty, cost);
    }

    next_batch_id = next;
    fclose(fp);
    printf("OK LOAD\n");
}
