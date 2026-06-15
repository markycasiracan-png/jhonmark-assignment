#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>

/* ------------------------------------------------------------------ */
#define MAX_PRODUCTS  100
#define MAX_CART       50
#define MAX_INVENTORY 500
#define NAME_LEN       32
#define CAT_LEN        20

/* ------------------------------------------------------------------ */
/*  STRUCTS                                                             */
/* ------------------------------------------------------------------ */
typedef struct {
    char name[NAME_LEN];
    char category[CAT_LEN];
    int  price;
    int  stock;
} Product;

typedef struct {
    char name[NAME_LEN];
    int  price;
    int  quantity;
    int  total;
} CartItem;

/* ------------------------------------------------------------------ */
/*  GLOBALS                                                             */
/* ------------------------------------------------------------------ */
Product  catalog[MAX_PRODUCTS];
int      catalog_count = 0;

CartItem cart[MAX_CART];
int      cart_count = 0;

CartItem inventory[MAX_INVENTORY];
int      inventory_count = 0;

int student_balance = 500;

/* ------------------------------------------------------------------ */
/*  UTILITY                                                             */
/* ------------------------------------------------------------------ */
void wait(int seconds) {
    for (int i = 0; i < seconds * 20000000; i++);
}

int read_int(int *out) {
    char buf[64];
    if (fgets(buf, sizeof(buf), stdin) == NULL) return 0;

    int len = (int)strlen(buf);
    while (len > 0 && (buf[len-1] == '\n' || buf[len-1] == '\r' || buf[len-1] == ' '))
        buf[--len] = '\0';

    if (len == 0) return 0;

    int start = 0;
    if (buf[0] == '-') { start = 1; if (len == 1) return 0; }

    for (int i = start; i < len; i++)
        if (!isdigit((unsigned char)buf[i])) return 0;

    *out = atoi(buf);
    return 1;
}

/* ------------------------------------------------------------------ */
/*  FILE I/O                                                            */
/* ------------------------------------------------------------------ */
void load_products(void) {
    FILE *f = fopen("products.txt", "r");
    if (f == NULL) {
        f = fopen("products.txt", "w");
        if (!f) { printf("[ERROR] Cannot create products.txt\n"); return; }
        fprintf(f, "Coke Beverage 25 9\n");
        fprintf(f, "Sprite Beverage 25 7\n");
        fprintf(f, "Royal Beverage 25 8\n");
        fprintf(f, "Pepsi Beverage 25 6\n");
        fprintf(f, "MT_Dew Beverage 25 5\n");
        fprintf(f, "Lucky_Me_Go_Cup Noodles 35 10\n");
        fprintf(f, "Nissin_Cup_Noodles Noodles 35 9\n");
        fprintf(f, "Shin_Ramyun_Cup Noodles 50 8\n");
        fprintf(f, "Mamee_Chef_Cup Noodles 40 7\n");
        fprintf(f, "Jin_Ramyun Noodles 60 12\n");
        fprintf(f, "Goya Chocolate 60 10\n");
        fprintf(f, "Kisses Chocolate 45 8\n");
        fprintf(f, "Kitkat Chocolate 50 7\n");
        fprintf(f, "Dairy_Milk Chocolate 75 10\n");
        fprintf(f, "Toblerone Chocolate 85 8\n");
        fprintf(f, "Piattos Chips 25 10\n");
        fprintf(f, "Nova Chips 30 8\n");
        fprintf(f, "Vcut Chips 40 7\n");
        fprintf(f, "Clover Chips 20 9\n");
        fprintf(f, "Pringles Chips 75 10\n");
        fclose(f);
        f = fopen("products.txt", "r");
        if (!f) return;
    }

    catalog_count = 0;
    char rn[NAME_LEN], rc[CAT_LEN];
    int  price, stock;
    while (fscanf(f, "%31s %19s %d %d", rn, rc, &price, &stock) == 4
           && catalog_count < MAX_PRODUCTS) {
        for (int k = 0; rn[k]; k++) if (rn[k] == '_') rn[k] = ' ';
        for (int k = 0; rc[k]; k++) if (rc[k] == '_') rc[k] = ' ';
        strncpy(catalog[catalog_count].name,     rn, NAME_LEN-1);
        strncpy(catalog[catalog_count].category, rc, CAT_LEN-1);
        catalog[catalog_count].price = price;
        catalog[catalog_count].stock = stock;
        catalog_count++;
    }
    fclose(f);
}

void save_products(void) {
    FILE *f = fopen("products.txt", "w");
    if (!f) return;
    for (int i = 0; i < catalog_count; i++) {
        char rn[NAME_LEN], rc[CAT_LEN];
        strncpy(rn, catalog[i].name,     NAME_LEN-1);
        strncpy(rc, catalog[i].category, CAT_LEN-1);
        for (int k = 0; rn[k]; k++) if (rn[k] == ' ') rn[k] = '_';
        for (int k = 0; rc[k]; k++) if (rc[k] == ' ') rc[k] = '_';
        fprintf(f, "%s %s %d %d\n", rn, rc, catalog[i].price, catalog[i].stock);
    }
    fclose(f);
}

void load_balance(void) {
    FILE *f = fopen("balance.txt", "r");
    if (!f) {
        f = fopen("balance.txt", "w");
        if (f) { fprintf(f, "500"); fclose(f); }
        student_balance = 500;
        return;
    }
    if (fscanf(f, "%d", &student_balance) != 1) student_balance = 500;
    fclose(f);
}

void save_balance(void) {
    FILE *f = fopen("balance.txt", "w");
    if (f) { fprintf(f, "%d", student_balance); fclose(f); }
}

void load_inventory(void) {
    FILE *f = fopen("inventory_data.txt", "r");
    if (!f) return;
    int n = 0;
    if (fscanf(f, "%d", &n) != 1) { fclose(f); return; }
    inventory_count = 0;
    for (int i = 0; i < n && inventory_count < MAX_INVENTORY; i++) {
        char nm[NAME_LEN]; int pr, qt, tot;
        if (fscanf(f, "%31s %d %d %d", nm, &pr, &qt, &tot) == 4) {
            for (int k = 0; nm[k]; k++) if (nm[k] == '_') nm[k] = ' ';
            strncpy(inventory[inventory_count].name, nm, NAME_LEN-1);
            inventory[inventory_count].price    = pr;
            inventory[inventory_count].quantity = qt;
            inventory[inventory_count].total    = tot;
            inventory_count++;
        }
    }
    fclose(f);
}

void save_inventory_file(void) {
    FILE *f = fopen("inventory_data.txt", "w");
    if (!f) return;
    fprintf(f, "%d\n", inventory_count);
    for (int i = 0; i < inventory_count; i++) {
        char raw[NAME_LEN];
        strncpy(raw, inventory[i].name, NAME_LEN-1);
        for (int k = 0; raw[k]; k++) if (raw[k] == ' ') raw[k] = '_';
        fprintf(f, "%s %d %d %d\n", raw, inventory[i].price, inventory[i].quantity, inventory[i].total);
    }
    fclose(f);
}

/* ------------------------------------------------------------------ */
/*  LIVE RELOAD                                                         */
/* ------------------------------------------------------------------ */

/*
 * reload_all() re-reads products.txt and balance.txt from disk while
 * the program is still running.  Any items currently in the cart are
 * kept; their in-memory totals are untouched.  Stock levels are taken
 * straight from the file, so an external edit is reflected immediately.
 */
void reload_all(void) {
    load_products();   /* rebuilds catalog[] from products.txt          */
    load_balance();    /* refreshes student_balance from balance.txt    */
    load_inventory();  /* refreshes inventory[] from inventory_data.txt */
}

/* ------------------------------------------------------------------ */
/*  PRINT HELPERS                                                       */
/* ------------------------------------------------------------------ */
void print_receipt(void) {
    int sum = 0;
    printf("\nHere's your receipt:\n");
    printf("\n================================================================\n");
    printf("   %-20s  %-9s  %-6s  %-10s\n", "Product", "Price", "Qty", "Total");
    printf("================================================================\n");
    for (int i = 0; i < cart_count; i++) {
        printf("   %-20s  PHP %-5d  %-3dX    PHP %-7d\n",
               cart[i].name, cart[i].price, cart[i].quantity, cart[i].total);
        sum += cart[i].total;
    }
    printf("================================================================\n");
    printf("   %-44s  PHP %-7d\n", "Total =", sum);
    printf("================================================================\n");
}

void print_cart_preview(void) {
    if (cart_count == 0) return;
    int sum_2 = 0;
    printf(" Recently purchased:");
    printf("\n================================================================\n");
    printf("   %-20s  %-9s  %-6s  %-10s\n", "Product", "Price", "Qty", "Total");
    printf("================================================================\n");
    for (int i = 0; i < cart_count; i++) {
        printf("   %-20s  PHP %-5d  %-3dX    PHP %-7d\n",
               cart[i].name, cart[i].price, cart[i].quantity, cart[i].total);
        sum_2 += cart[i].total;
    }
    printf("================================================================\n");
    printf("   %-39s  PHP %-5d\n", "Total =", sum_2);
    printf("================================================================\n");
}

/* ------------------------------------------------------------------ */
/*  CHECKOUT                                                            */
/* ------------------------------------------------------------------ */
void do_checkout(void) {
    printf("\nProcessing your purchase...\n"); 
    sleep(2);
    print_receipt();
    printf("\nDeducting balance...\n"); wait(10);
    for (int i = 0; i < cart_count; i++) student_balance -= cart[i].total;
    for (int i = 0; i < cart_count && inventory_count < MAX_INVENTORY; i++) {
        inventory[inventory_count] = cart[i];
        inventory_count++;
    }
    save_inventory_file();
    save_products();
    save_balance();
    printf("\nPurchase successful! Going back to main menu.\n"); sleep(2);
    cart_count = 0;
    memset(cart, 0, sizeof(cart));
}

/* ------------------------------------------------------------------ */
/*  CATALOG LOOKUP HELPERS                                              */
/* ------------------------------------------------------------------ */
int get_category_products(const char *cat, int indices[], int max) {
    int n = 0;
    for (int i = 0; i < catalog_count && n < max; i++)
        if (strcmp(catalog[i].category, cat) == 0) indices[n++] = i;
    return n;
}

int get_categories(char cats[][CAT_LEN], int max) {
    int n = 0;
    for (int i = 0; i < catalog_count; i++) {
        int found = 0;
        for (int j = 0; j < n; j++)
            if (strcmp(cats[j], catalog[i].category) == 0) { found = 1; break; }
        if (!found && n < max) strncpy(cats[n++], catalog[i].category, CAT_LEN-1);
    }
    return n;
}

/* ------------------------------------------------------------------ */
/*  ADD TO CART                                                         */
/* ------------------------------------------------------------------ */
void add_to_cart(int catalog_idx, int qty) {
    for (int i = 0; i < cart_count; i++) {
        if (strcmp(cart[i].name, catalog[catalog_idx].name) == 0) {
            cart[i].quantity += qty;
            cart[i].total    += qty * catalog[catalog_idx].price;
            return;
        }
    }
    strncpy(cart[cart_count].name, catalog[catalog_idx].name, NAME_LEN-1);
    cart[cart_count].price    = catalog[catalog_idx].price;
    cart[cart_count].quantity = qty;
    cart[cart_count].total    = qty * catalog[catalog_idx].price;
    cart_count++;
}

/* ------------------------------------------------------------------ */
/*  GENERIC STORE                                                       */
/* ------------------------------------------------------------------ */
void run_store(const char *category, const char *title) {
    int indices[MAX_PRODUCTS];
    int pick = 0, digit = 0, proceed_pick = 0;

    do {
        /* --- Reload from disk every time the store screen refreshes --- */
        reload_all();

        int item_count = get_category_products(category, indices, MAX_PRODUCTS);

        system("cls");
        printf("+------------------------------------+");
        printf(" \n Remaining Balance - %d\n", student_balance);
        print_cart_preview();

        printf("\n+--------------------------------------+\n");
        printf("|  %-36s|\n", title);
        printf("+--------------------------------------+\n");
        printf("| %-3s  %-18s  %5s  %5s |\n", "#", "Product", "Price", "Stock");
        printf("+--------------------------------------+\n");
        for (int i = 0; i < item_count; i++) {
            int idx = indices[i];
            printf("| %-3d  %-18s  PHP%-3d  %3dX  |\n",
                   i + 1, catalog[idx].name, catalog[idx].price, catalog[idx].stock);
        }
        printf("+--------------------------------------+\n");
        printf("| %-3d  %-32s|\n", item_count + 1, "Back");
        printf("+--------------------------------------+\n");
        printf("\nPick: ");

        if (!read_int(&pick)) {
            printf("\nInvalid input! Please enter a number.\n"); sleep(2); continue;
        }

        if (pick == item_count + 1) break;
        if (pick < 1 || pick > item_count) {
            printf("Invalid choice. Please select 1 to %d.\n", item_count + 1);
            sleep(2); continue;
        }

        int idx = indices[pick - 1];

        if (catalog[idx].stock <= 0) {
            printf("\nSorry, %s is out of stock!\n", catalog[idx].name);
            sleep(2); continue;
        }

        int cancelled = 0, items_requested = 0, cost = 0, pending_total = 0;
        do {
            do {
                printf("\nHow many would you like to buy? (0 to cancel): ");
                if (!read_int(&digit)) {
                    printf("Invalid input. Please enter a number.\n");
                    sleep(2); digit = -1; continue;
                }
                if (digit == 0) { printf("\nCancelled. Going back to store.\n"); sleep(2); cancelled = 1; break; }
                if (digit > catalog[idx].stock) { printf("Exceeds stock! Only %dX left.\n", catalog[idx].stock); sleep(2); }
                else if (digit < 0)             { printf("Please enter a number greater than 0.\n"); sleep(2); }
            } while (digit > catalog[idx].stock || digit < 0);
            if (cancelled) break;

            items_requested = digit;
            cost = items_requested * catalog[idx].price;
            pending_total = cost;
            for (int i = 0; i < cart_count; i++) pending_total += cart[i].total;

            if (student_balance < pending_total) {
                printf("\n[!] Insufficient Balance! Cost: PHP %d | Balance: PHP %d\n",
                       pending_total, student_balance);
                printf("Enter a lower quantity, or 0 to cancel.\n");
                sleep(2);
            }
        } while (!cancelled && student_balance < pending_total);

        if (cancelled) continue;

        add_to_cart(idx, items_requested);
        catalog[idx].stock -= items_requested;
        save_products();

        printf("\nAdded %d x %s to cart.\n", items_requested, catalog[idx].name);

        do {
            printf("\n1. Checkout now\n2. Continue shopping\nChoice: ");
            if (!read_int(&proceed_pick)) {
                printf("\nInvalid input! Please enter a number.\n");
                sleep(2); continue;
            }
            if (proceed_pick == 1) {
                do_checkout();
            } else if (proceed_pick == 2) {
                printf("\nContinuing...\n"); sleep(2);
            } else {
                printf("Invalid choice. Enter 1 or 2.\n");
            }
        } while (proceed_pick != 1 && proceed_pick != 2);

    } while (pick != 0); /* loop until "Back" is chosen */
}

/* ------------------------------------------------------------------ */
/*  PERSONAL INVENTORY                                                  */
/* ------------------------------------------------------------------ */
void view_inventory(void) {
    system("cls");
    int current_total_value = 0;
    printf("\n================================================================\n");
    printf("|                   PERSONAL INVENTORY                        |\n");
    printf("================================================================\n");

    if (inventory_count == 0) {
        printf("          Your inventory is currently empty.\n");
    } else {
        printf("   %-20s  %-9s  %-6s  %-10s\n", "Product", "Price", "Qty", "Total");
        printf("----------------------------------------------------------------\n");

        char ul[MAX_INVENTORY][NAME_LEN];
        int  up[MAX_INVENTORY], uq[MAX_INVENTORY], ut[MAX_INVENTORY], uc = 0;
        memset(ul, 0, sizeof(ul));
        memset(up, 0, sizeof(up));
        memset(uq, 0, sizeof(uq));
        memset(ut, 0, sizeof(ut));

        for (int i = 0; i < inventory_count; i++) {
            int fi = -1;
            for (int j = 0; j < uc; j++)
                if (strcmp(ul[j], inventory[i].name) == 0) { fi = j; break; }
            if (fi != -1) {
                uq[fi] += inventory[i].quantity;
                ut[fi] += inventory[i].total;
            } else {
                strncpy(ul[uc], inventory[i].name, NAME_LEN-1);
                up[uc] = inventory[i].price;
                uq[uc] = inventory[i].quantity;
                ut[uc] = inventory[i].total;
                uc++;
            }
        }
        for (int i = 0; i < uc; i++) {
            printf("   %-20s  PHP %-5d  %-3dX    PHP %-7d\n",
                   ul[i], up[i], uq[i], ut[i]);
            current_total_value += ut[i];
        }
        printf("----------------------------------------------------------------\n");
        printf("   %-44s  PHP %-7d\n", "Total Purchased Value =", current_total_value);
    }

    printf("================================================================\n");
    printf("\nGo back?\n1. Yes\nChoice: ");
    int go_back_choice = 0;
    if (!read_int(&go_back_choice)) go_back_choice = 1;
    if (go_back_choice == 1) { printf("\nGoing back to main menu.\n"); sleep(2); }
}

/* ------------------------------------------------------------------ */
/*  MAIN                                                                */
/* ------------------------------------------------------------------ */
int main(void) {
    load_products();
    load_balance();
    load_inventory();

    char categories[20][CAT_LEN];
    int  cat_count = 0;
    int  main_menu = 0;
    int  food_category = 0;
    int  proceed_pick = 0;

    do {
        /* Reload on every return to the main menu so balance, stock,
           and new products from products.txt are always current.      */
        reload_all();

        memset(categories, 0, sizeof(categories));
        cat_count = get_categories(categories, 20);

        system("cls");
        printf("\n--------------------------------\n");
        printf("|       VENDING MACHINE        |\n");
        printf("--------------------------------\n");
        printf("  Current Balance: PHP %d\n", student_balance);
        printf("--------------------------------\n");
        printf("  1. View Stores\n");
        printf("  2. View Personal Inventory\n");
        printf("  3. Checkout Cart\n");
        printf("  5. Exit\n");
        printf("--------------------------------\n");
        if (cart_count > 0) printf("  [Cart: %d item(s) in cart]\n", cart_count);
        printf("Choose an option: ");

        if (!read_int(&main_menu)) {
            printf("Invalid input! Please enter a number.\n");
            sleep(2); main_menu = 0; continue;
        }

        switch (main_menu) {

            /* ---- View Stores ---- */
            case 1:
                do {
                    /* Reload so the store list itself reflects new categories */
                    reload_all();

                    memset(categories, 0, sizeof(categories));
                    cat_count = get_categories(categories, 20);

                    system("cls");
                    printf("\n---------------------------\n");
                    printf("|          STORES         |\n");
                    printf("---------------------------\n");
                    for (int i = 0; i < cat_count; i++)
                        printf("  %d. %s\n", i + 1, categories[i]);
                    printf("  %d. Back to Main Menu\n", cat_count + 1);
                    printf("---------------------------\n");
                    printf("Choose a category: ");

                    if (!read_int(&food_category)) {
                        printf("Invalid input! Please enter a number.\n");
                        sleep(2); food_category = 0; continue;
                    }

                    if (food_category == cat_count + 1) break;
                    if (food_category < 1 || food_category > cat_count) {
                        printf("Invalid store choice.\n"); sleep(2); continue;
                    }

                    char title[40];
                    snprintf(title, sizeof(title), "%s STORE", categories[food_category - 1]);
                    run_store(categories[food_category - 1], title);

                } while (proceed_pick == 2 || (food_category != cat_count + 1));
                break;

            /* ---- Personal Inventory ---- */
            case 2:
                view_inventory();
                break;

            /* ---- Checkout Cart ---- */
            case 3: {
                system("cls");
                if (cart_count == 0) {
                    printf("\n  Your cart is empty. Add items before checking out.\n");
                    printf("\nPress 1 to go back: ");
                    int go_back_choice = 0;
                    read_int(&go_back_choice);
                    printf("\nGoing back to main menu.\n");
                    sleep(2);
                } else {
                    print_cart_preview();
                    int checkout_choice = 0;
                    do {
                        printf("\n1. Confirm Checkout\n2. Go Back\nChoice: ");
                        if (!read_int(&checkout_choice)) {
                            printf("Invalid input! Please enter a number.\n");
                            continue;
                        }
                        if (checkout_choice == 1) {
                            do_checkout();
                        } else if (checkout_choice == 2) {
                            printf("\nGoing back to main menu.\n");
                            sleep(2);
                        } else {
                            printf("Invalid choice. Enter 1 or 2.\n");
                            sleep(2);
                        }
                    } while (checkout_choice != 1 && checkout_choice != 2);
                }
                break;
            }

            /* ---- Refresh Data ---- */
            case 4:
                system("cls");
                printf("\nRefreshing data from files...\n");
                reload_all();
                printf("  Products loaded : %d\n", catalog_count);
                printf("  Balance         : PHP %d\n", student_balance);
                printf("  Inventory items : %d\n", inventory_count);
                printf("\nData refreshed successfully!\n");
                sleep(2);
                break;

            /* ---- Exit ---- */
            case 5:
                printf("Thank you for using the vending machine!\n");
                break;

            default:
                printf("Invalid option. Try again.\n");
                sleep(2);
        }

    } while (main_menu != 5);

    return 0;
}