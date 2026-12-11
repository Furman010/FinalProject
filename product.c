#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "store.h"

Product *products = NULL;
int next_batch_id = 1;

Product *find_product(const char *pid)
{
    Product *p = products;
    while (p != NULL && strcmp(p->id, pid) != 0) p = p->next;
    return p;
}

Product *add_product(const char *pid, const char *name)
{
    Product *p = malloc(sizeof *p);
    if (p == NULL) exit(1);
    strcpy(p->id, pid);
    strcpy(p->name, name);
    p->price = -1;
    p->first = p->last = NULL;

    Product **link = &products;
    while (*link != NULL && strcmp((*link)->id, pid) < 0)
        link = &(*link)->next;
    p->next = *link;
    *link = p;
    return p;
}

void add_batch(const char *pid, const char *name, int qty, int cost)
{
    Product *p = find_product(pid);
    if (p == NULL) p = add_product(pid, name);

    Batch *b = malloc(sizeof *b);
    if (b == NULL) exit(1);
    b->id = next_batch_id++;
    b->qty = qty;
    b->cost = cost;
    b->next = NULL;

    if (p->last == NULL) p->first = b;
    else p->last->next = b;
    p->last = b;
}

void set_price(const char *pid, int price)
{
    Product *p = find_product(pid);
    if (p == NULL) {
        printf("ERR NO_PRODUCT\n");
        return;
    }
    p->price = price;
    printf("OK PRICE %s %d\n", pid, price);
}

int revenue = 0, cogs = 0, gift_total = 0;

void query_product(const char *pid)
{
    Product *p = find_product(pid);
    if (p == NULL) {
        printf("ERR NO_PRODUCT\n");
        return;
    }

    int stock = 0;
    for (Batch *b = p->first; b != NULL; b = b->next) stock += b->qty;

    printf("QUERY %s %s price=", p->id, p->name);
    if (p->price == -1) printf("none");
    else printf("%d", p->price);
    printf(" stock=%d\n", stock);

    for (Batch *b = p->first; b != NULL; b = b->next)
        printf("  #%d qty=%d cost=%d\n", b->id, b->qty, b->cost);
}

void report(void)
{
    printf("REPORT\n");
    for (Product *p = products; p != NULL; p = p->next) {
        int stock = 0, value = 0;
        for (Batch *b = p->first; b != NULL; b = b->next) {
            stock += b->qty;
            value += b->qty * b->cost;
        }
        if (stock > 0)
            printf("  %s stock=%d value=%d\n", p->id, stock, value);
    }
    printf("REVENUE %d\nCOGS %d\nGIFTCOST %d\nPROFIT %d\n",
           revenue, cogs, gift_total, revenue - cogs - gift_total);
}

void free_all(void)
{
    while (products != NULL) {
        Product *p = products;
        products = p->next;
        while (p->first != NULL) {
            Batch *b = p->first;
            p->first = b->next;
            free(b);
        }
        free(p);
    }
}

int get_stock(const Product *p)
{
    int stock = 0;
    for (Batch *b = p->first; b != NULL; b = b->next) stock += b->qty;
    return stock;
}

/* 從最舊的批次扣庫存，回傳成本；呼叫前要確認庫存足夠 */
int take_stock(Product *p, int qty)
{
    int cost = 0;
    while (qty > 0) {
        Batch *b = p->first;
        int n = b->qty < qty ? b->qty : qty;
        cost += n * b->cost;
        b->qty -= n;
        qty -= n;
        if (b->qty == 0) {                  /* 用完立刻移除 */
            p->first = b->next;
            if (p->first == NULL) p->last = NULL;
            free(b);
        }
    }
    return cost;
}

void add_totals(int total, int cost, int gift_cost)
{
    revenue += total;
    cogs += cost;
    gift_total += gift_cost;
}

/* 送出一件贈品並回傳成本；沒有可送的商品回傳 -1 */
int give_gift(void)
{
    Product *best = NULL;
    for (Product *p = products; p != NULL; p = p->next) {
        if (p->price == -1 || p->first == NULL) continue;
        if (best == NULL ||
            p->price - p->first->cost < best->price - best->first->cost)
            best = p;       /* 用 <，同值時保留 ID 較小的 */
    }
    if (best == NULL) return -1;

    int cost = take_stock(best, 1);
    printf("GIFT %s @%d\n", best->id, cost);
    return cost;
}
