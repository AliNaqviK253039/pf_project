#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ======================= STRUCTURES =========================
struct User {
    int id;
    char username[30];
    char password[20];
    char role[10]; // "admin", "seller", "buyer"
};

struct Item {
    int id;
    char name[50];
    char description[100];
    float basePrice;
    float highestBid;
    int sellerId;
    int highestBidderId;
    int isActive; // 1=active, 0=closed
};

// ======================= FILE NAMES =========================
#define USER_FILE "users.txt"
#define ITEM_FILE "items.txt"

// ======================= FUNCTION DECLARATIONS =================
void registerUser();
int loginUser(struct User *loggedInUser);
void addItem(struct User user);
void viewItems();
void placeBid(struct User user);
void closeAuction(struct User user);
void showWinners();
void adminMenu(struct User user);
void sellerMenu(struct User user);
void buyerMenu(struct User user);

// ======================= UTILITY FUNCTIONS ===================
int getNextId(const char *filename) {
    FILE *fp = fopen(filename, "r");
    int id = 1, maxId = 0;
    if (fp == NULL) return 1;
    while (fscanf(fp, "%d", &id) != EOF) {
        if (id > maxId) maxId = id;
        char temp[200];
        fgets(temp, 200, fp);
    }
    fclose(fp);
    return maxId + 1;
}

// ======================= USER REGISTRATION ====================
void registerUser() {
    struct User user;
    user.id = getNextId(USER_FILE);

    printf("\nEnter Username: ");
    scanf("%s", user.username);
    printf("Enter Password: ");
    scanf("%s", user.password);
    printf("Enter Role (admin/seller/buyer): ");
    scanf("%s", user.role);

    FILE *fp = fopen(USER_FILE, "a");
    if (!fp) {
        printf("Error opening user file!\n");
        return;
    }
    fprintf(fp, "%d %s %s %s\n", user.id, user.username, user.password, user.role);
    fclose(fp);

    printf("User registered successfully with ID: %d\n", user.id);
}

// ======================= LOGIN ===============================
int loginUser(struct User *loggedInUser) {
    char uname[30], pass[20];
    printf("\nEnter Username: ");
    scanf("%s", uname);
    printf("Enter Password: ");
    scanf("%s", pass);

    FILE *fp = fopen(USER_FILE, "r");
    if (!fp) {
        printf("No users registered yet!\n");
        return 0;
    }

    while (fscanf(fp, "%d %s %s %s",
                  &loggedInUser->id,
                  loggedInUser->username,
                  loggedInUser->password,
                  loggedInUser->role) != EOF) {
        if (strcmp(uname, loggedInUser->username) == 0 &&
            strcmp(pass, loggedInUser->password) == 0) {
            fclose(fp);
            return 1; // Login success
        }
    }
    fclose(fp);
    printf("Invalid credentials!\n");
    return 0;
}

// ======================= ADD ITEM (SELLER) ===================
void addItem(struct User user) {
    struct Item item;
    item.id = getNextId(ITEM_FILE);

    printf("\nEnter Item Name: ");
    scanf("%s", item.name);
    printf("Enter Description: ");
    scanf("%s", item.description);
    printf("Enter Base Price: ");
    scanf("%f", &item.basePrice);

    item.highestBid = item.basePrice;
    item.sellerId = user.id;
    item.highestBidderId = -1;
    item.isActive = 1;

    FILE *fp = fopen(ITEM_FILE, "a");
    fprintf(fp, "%d %s %s %.2f %.2f %d %d %d\n",
            item.id, item.name, item.description,
            item.basePrice, item.highestBid,
            item.sellerId, item.highestBidderId,
            item.isActive);
    fclose(fp);

    printf("Item added successfully with ID: %d\n", item.id);
}

// ======================= VIEW ITEMS ===========================
void viewItems() {
    FILE *fp = fopen(ITEM_FILE, "r");
    if (!fp) {
        printf("No items found!\n");
        return;
    }

    struct Item item;
    printf("\n--- Items for Auction ---\n");
    while (fscanf(fp, "%d %s %s %f %f %d %d %d",
                  &item.id, item.name, item.description,
                  &item.basePrice, &item.highestBid,
                  &item.sellerId, &item.highestBidderId,
                  &item.isActive) != EOF) {
        printf("ID: %d | %s | Base: %.2f | Highest Bid: %.2f | Status: %s\n",
               item.id, item.name, item.basePrice,
               item.highestBid, item.isActive ? "Active" : "Closed");
    }
    fclose(fp);
}

// ======================= PLACE BID ===========================
void placeBid(struct User user) {
    int itemId;
    float bidAmount;

    printf("\nEnter Item ID to bid: ");
    scanf("%d", &itemId);
    printf("Enter your bid amount: ");
    scanf("%f", &bidAmount);

    FILE *fp = fopen(ITEM_FILE, "r");
    FILE *temp = fopen("temp.txt", "w");
    struct Item item;
    int found = 0;

    while (fscanf(fp, "%d %s %s %f %f %d %d %d",
                  &item.id, item.name, item.description,
                  &item.basePrice, &item.highestBid,
                  &item.sellerId, &item.highestBidderId,
                  &item.isActive) != EOF) {
        if (item.id == itemId && item.isActive == 1) {
            found = 1;
            if (bidAmount > item.highestBid) {
                item.highestBid = bidAmount;
                item.highestBidderId = user.id;
                printf("Bid placed successfully!\n");
            } else {
                printf("Bid too low. Current highest: %.2f\n", item.highestBid);
            }
        }
        fprintf(temp, "%d %s %s %.2f %.2f %d %d %d\n",
                item.id, item.name, item.description,
                item.basePrice, item.highestBid,
                item.sellerId, item.highestBidderId,
                item.isActive);
    }
    fclose(fp);
    fclose(temp);
    remove(ITEM_FILE);
    rename("temp.txt", ITEM_FILE);

    if (!found) printf("Item not found or auction closed!\n");
}

// ======================= CLOSE AUCTION =======================
void closeAuction(struct User user) {
    int itemId;
    printf("\nEnter Item ID to close: ");
    scanf("%d", &itemId);

    FILE *fp = fopen(ITEM_FILE, "r");
    FILE *temp = fopen("temp.txt", "w");
    struct Item item;
    int found = 0;

    while (fscanf(fp, "%d %s %s %f %f %d %d %d",
                  &item.id, item.name, item.description,
                  &item.basePrice, &item.highestBid,
                  &item.sellerId, &item.highestBidderId,
                  &item.isActive) != EOF) {
        if (item.id == itemId && item.isActive == 1) {
            item.isActive = 0;
            found = 1;
            printf("Auction closed! Winner ID: %d with Bid: %.2f\n",
                   item.highestBidderId, item.highestBid);
        }
        fprintf(temp, "%d %s %s %.2f %.2f %d %d %d\n",
                item.id, item.name, item.description,
                item.basePrice, item.highestBid,
                item.sellerId, item.highestBidderId,
                item.isActive);
    }
    fclose(fp);
    fclose(temp);
    remove(ITEM_FILE);
    rename("temp.txt", ITEM_FILE);

    if (!found) printf("Item not found or already closed!\n");
}

// ======================= SHOW WINNERS ========================
void showWinners() {
    FILE *fp = fopen(ITEM_FILE, "r");
    struct Item item;
    printf("\n--- Auction Results ---\n");
    while (fscanf(fp, "%d %s %s %f %f %d %d %d",
                  &item.id, item.name, item.description,
                  &item.basePrice, &item.highestBid,
                  &item.sellerId, &item.highestBidderId,
                  &item.isActive) != EOF) {
        if (item.isActive == 0 && item.highestBidderId != -1) {
            printf("Item: %s | Winner ID: %d | Winning Bid: %.2f\n",
                   item.name, item.highestBidderId, item.highestBid);
        }
    }
    fclose(fp);
}

// ======================= MENUS ===============================
void adminMenu(struct User user) {
    int choice;
    do {
        printf("\n--- Admin Menu ---\n");
        printf("1. Add Item\n2. View Items\n3. Close Auction\n4. Show Winners\n0. Logout\n");
        scanf("%d", &choice);
        switch (choice) {
            case 1: addItem(user); break;
            case 2: viewItems(); break;
            case 3: closeAuction(user); break;
            case 4: showWinners(); break;
        }
    } while (choice != 0);
}

void sellerMenu(struct User user) {
    int choice;
    do {
        printf("\n--- Seller Menu ---\n");
        printf("1. Add Item\n2. View Items\n0. Logout\n");
        scanf("%d", &choice);
        switch (choice) {
            case 1: addItem(user); break;
            case 2: viewItems(); break;
        }
    } while (choice != 0);
}

void buyerMenu(struct User user) {
    int choice;
    do {
        printf("\n--- Buyer Menu ---\n");
        printf("1. View Items\n2. Place Bid\n3. Show Winners\n0. Logout\n");
        scanf("%d", &choice);
        switch (choice) {
            case 1: viewItems(); break;
            case 2: placeBid(user); break;
            case 3: showWinners(); break;
        }
    } while (choice != 0);
}

// ======================= MAIN ================================
int main() {
    int choice;
    struct User user;

    do {
        printf("\n=== Auction House Management System ===\n");
        printf("1. Register\n2. Login\n0. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1: registerUser(); break;
            case 2:
                if (loginUser(&user)) {
                    if (strcmp(user.role, "admin") == 0) adminMenu(user);
                    else if (strcmp(user.role, "seller") == 0) sellerMenu(user);
                    else buyerMenu(user);
                }
                break;
        }
    } while (choice != 0);

    return 0;
}

