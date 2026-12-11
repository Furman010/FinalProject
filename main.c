#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#include"store.h"

int main(){
    char order[11];
    while(scanf("%10s",order) == 1){
        if (strcmp(order, "IMPORT") == 0) {
            char filename[1000];
            scanf("%999s",filename);
            import_file(filename);
        }
        else if (strcmp(order, "PRICE") == 0) {
            char pid[16];
            int price;
            scanf("%15s %d", pid, &price);
            set_price(pid, price);
        }
        else if (strcmp(order, "PROMO") == 0) {
            char a[16], b[16];
            int n, percent;
            scanf("%15s %d %15s %d", a, &n, b, &percent);
            set_promo(a, n, b, percent);
        }
        else if (strcmp(order, "CART") == 0) {
            char cid[16];
            scanf("%15s", cid);
            create_cart(cid);
        }
        else if (strcmp(order, "ADD") == 0) {
            char cid[16], pid[16];
            int qty;
            scanf("%15s %15s %d", cid, pid, &qty);
            add_item(cid, pid, qty);
        }
        else if (strcmp(order, "CHECKOUT") == 0) {
            char cid[16];
            scanf("%15s", cid);
            checkout(cid);
        }
        else if (strcmp(order, "QUERY") == 0) {
            char pid[16];
            scanf("%15s", pid);
            query_product(pid);
        }
        else if (strcmp(order, "REPORT") == 0) {
            report();
        }
        else if (strcmp(order, "SAVE") == 0) {
            char filename[129];
            scanf("%128s", filename);
            save_file(filename);
        }
        else if (strcmp(order, "LOAD") == 0) {
            char filename[129];
            scanf("%128s", filename);
            load_file(filename);
        }
        else if (strcmp(order, "QUIT") == 0) {
            printf("BYE\n");
            free_carts();
            free_all();
            break;
        }
    }
    return 0;
}
