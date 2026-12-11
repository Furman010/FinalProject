#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "store.h"

static Cart *carts = NULL;

Promo promo = {0};

void set_promo(const char *a, int n, const char *b, int percent)
{
    promo.active = 1;
    strcpy(promo.a, a);
    strcpy(promo.b, b);
    promo.n = n;
    promo.percent = percent;
    printf("OK PROMO\n");
}

static int item_qty(const Cart *c, const char *pid)
{
    for (Item *it = c->items; it != NULL; it = it->next)
        if (strcmp(it->pid, pid) == 0) return it->qty;
    return 0;
}

/* 回傳「指向該購物車的指標」，方便移除 */
static Cart **find_cart(const char *cid)
{
    Cart **link = &carts;
    while (*link != NULL && strcmp((*link)->id, cid) != 0)
        link = &(*link)->next;
    return link;
}

static void free_cart(Cart *c)
{
    while (c->items != NULL) {
        Item *it = c->items;
        c->items = it->next;
        free(it);
    }
    free(c);
}

void create_cart(const char *cid)
{
    Cart *c = malloc(sizeof *c);
    if (c == NULL) exit(1);
    strcpy(c->id, cid);
    c->items = NULL;
    c->next = carts;
    carts = c;
    printf("OK CART %s\n", cid);
}

void add_item(const char *cid, const char *pid, int qty)
{
    Cart *c = *find_cart(cid);
    if (c == NULL) { printf("ERR NO_CART\n"); return; }
    if (find_product(pid) == NULL) { printf("ERR NO_PRODUCT\n"); return; }

    Item **link = &c->items;                /* 按商品 ID 排序 */
    while (*link != NULL && strcmp((*link)->pid, pid) < 0)
        link = &(*link)->next;

    if (*link == NULL || strcmp((*link)->pid, pid) != 0) {
        Item *it = malloc(sizeof *it);
        if (it == NULL) exit(1);
        strcpy(it->pid, pid);
        it->qty = 0;
        it->next = *link;
        *link = it;
    }
    (*link)->qty += qty;
    printf("OK ADD %s %s %d\n", cid, pid, (*link)->qty);
}

void checkout(const char *cid)
{
    Cart **link = find_cart(cid);
    Cart *c = *link;
    if (c == NULL) { printf("ERR NO_CART\n"); return; }
    *link = c->next;                        /* 不論成敗都關閉 */

    /* 先全部檢查，通過才能扣庫存 */
    for (Item *it = c->items; it != NULL; it = it->next) {
        Product *p = find_product(it->pid);
        if (p->price == -1) {
            printf("ERR NO_PRICE\n");
            free_cart(c);
            return;
        }
        if (get_stock(p) < it->qty) {
            printf("ERR INSUFFICIENT %s\n", it->pid);
            free_cart(c);
            return;
        }
    }

    int total = 0, cost = 0;
    printf("RECEIPT %s\n", cid);
    for (Item *it = c->items; it != NULL; it = it->next) {
        Product *p = find_product(it->pid);
        int percent = 100;
        if (promo.active && strcmp(it->pid, promo.b) == 0 &&
            item_qty(c, promo.a) >= promo.n)
            percent = promo.percent;

        int subtotal = (p->price * it->qty * percent + 50) / 100;
        printf("  %s x%d @%d", it->pid, it->qty, p->price);
        if (percent != 100) printf(" *%d%%", percent);
        printf(" = %d\n", subtotal);

        total += subtotal;
        cost += take_stock(p, it->qty);
    }
    printf("TOTAL %d\nCOST %d\n", total, cost);

    int count = total / 1000, given = 0, gift_cost = 0;
    while (given < count) {
        int g = give_gift();
        if (g == -1) break;
        gift_cost += g;
        given++;
    }
    if (given == 0) printf("GIFT none\n");
    if (given < count) printf("GIFT_SHORT %d\n", count - given);

    printf("PROFIT %d\n", total - cost - gift_cost);
    add_totals(total, cost, gift_cost);
    free_cart(c);
}

void free_carts(void)
{
    while (carts != NULL) {
        Cart *c = carts;
        carts = c->next;
        free_cart(c);
    }
}
