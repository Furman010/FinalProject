#ifndef STORE_H_INCLUDED
#define STORE_H_INCLUDED

    typedef struct Batch{
        int id,qty,cost;
        struct Batch *next;
    } Batch;

    typedef struct Product{
        char id[20];
        char name[35];
        int price;
        Batch *first, *last;
        struct Product *next;

    } Product;

    //IMPORT
    //讀取檔案
    void import_file(const char *filename);
    //資料存入link list
    void add_batch(const char *pid, const char *name, int qty, int cost);
    //PRICE
    void set_price(const char *pid, int price);
    void free_all(void);

    void query_product(const char *pid);
    void report(void);

    typedef struct Item {
        char pid[16];
        int qty;
        struct Item *next;
    } Item;

    typedef struct Cart {
        char id[16];
        Item *items;
        struct Cart *next;
    } Cart;

    Product *find_product(const char *pid);
    int get_stock(const Product *p);
    int take_stock(Product *p, int qty);
    void add_totals(int total, int cost, int gift_cost);

    void create_cart(const char *cid);
    void add_item(const char *cid, const char *pid, int qty);
    void checkout(const char *cid);
    void free_carts(void);

    typedef struct Promo {
        int active;             /* 0 代表目前沒有促銷 */
        char a[16], b[16];
        int n, percent;
    } Promo;

    extern Promo promo;

    void set_promo(const char *a, int n, const char *b, int percent);
    int give_gift(void);

    extern Product *products;
    extern int next_batch_id;
    extern int revenue, cogs, gift_total;

    Product *add_product(const char *pid, const char *name);
    void save_file(const char *filename);
    void load_file(const char *filename);

#endif
