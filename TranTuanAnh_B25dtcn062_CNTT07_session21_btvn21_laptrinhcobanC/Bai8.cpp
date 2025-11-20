#include <stdio.h>
#include <string.h>

struct Product {
    char code[20];
    char name[50];
    float importPrice;
    float sellPrice;
    int quantity;
};

struct Product products[100];
int n = 0;
float revenue = 0;

void inputProduct(struct Product *p) {
    printf("Ma san pham: "); scanf("%s", p->code);
    getchar();
    printf("Ten san pham: "); fgets(p->name, sizeof(p->name), stdin);
    p->name[strcspn(p->name, "\n")] = 0;
    printf("Gia nhap: "); scanf("%f", &p->importPrice);
    printf("Gia ban: "); scanf("%f", &p->sellPrice);
    printf("So luong: "); scanf("%d", &p->quantity);
}

void printProduct(struct Product p) {
    printf("%-10s %-20s %-10.2f %-10.2f %-5d\n", p.code, p.name, p.importPrice, p.sellPrice, p.quantity);
}

void showAllProducts() {
    printf("Ma sp    Ten sp               Gia nhap    Gia ban    So luong\n");
    for(int i=0;i<n;i++) {
        printProduct(products[i]);
    }
}

int findProductByCode(char code[]) {
    for(int i=0;i<n;i++) {
        if(strcmp(products[i].code, code)==0) return i;
    }
    return -1;
}

void addProduct() {
    struct Product p;
    inputProduct(&p);
    int idx = findProductByCode(p.code);
    if(idx != -1) {
        products[idx].quantity += p.quantity;
        revenue -= p.quantity * p.importPrice;
        printf("San pham da ton tai, tang so luong.\n");
    } else {
        products[n++] = p;
        revenue -= p.quantity * p.importPrice;
    }
}

void updateProduct() {
    char code[20];
    printf("Nhap ma san pham can cap nhat: "); scanf("%s", code);
    int idx = findProductByCode(code);
    if(idx == -1) {
        printf("Khong tim thay san pham!\n");
        return;
    }
    inputProduct(&products[idx]);
    printf("Cap nhat thanh cong!\n");
}

void sortProducts() {
    int choice;
    printf("1. Tang dan\n2. Giam dan\nLua chon: "); scanf("%d", &choice);
    for(int i=0;i<n-1;i++) {
        for(int j=i+1;j<n;j++) {
            if((choice==1 && products[i].sellPrice>products[j].sellPrice) ||
               (choice==2 && products[i].sellPrice<products[j].sellPrice)) {
                struct Product tmp = products[i];
                products[i] = products[j];
                products[j] = tmp;
            }
        }
    }
    printf("Sap xep xong!\n");
}

void searchProduct() {
    char name[50];
    getchar();
    printf("Nhap ten san pham can tim: ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = 0;
    int found = 0;
    for(int i=0;i<n;i++) {
        if(strstr(products[i].name, name)!=NULL) {
            printProduct(products[i]);
            found = 1;
        }
    }
    if(!found) printf("Khong tim thay san pham!\n");
}

void sellProduct() {
    char code[20];
    int qty;
    printf("Nhap ma san pham can ban: "); scanf("%s", code);
    int idx = findProductByCode(code);
    if(idx == -1) {
        printf("Khong tim thay san pham!\n");
        return;
    }
    if(products[idx].quantity == 0) {
        printf("Het hang!\n");
        return;
    }
    printf("Nhap so luong can ban: "); scanf("%d", &qty);
    if(qty > products[idx].quantity) {
        printf("Khong con du hang!\n");
        return;
    }
    products[idx].quantity -= qty;
    revenue += qty * products[idx].sellPrice;
    printf("Ban thanh cong!\n");
}

void showRevenue() {
    printf("Doanh thu hien tai: %.2f\n", revenue);
}

int main() {
    int choice;
    do {
        printf("\nMENU\n");
        printf("1. Nhap so luong va thong tin san pham\n");
        printf("2. Hien thi danh sach san pham\n");
        printf("3. Nhap san pham\n");
        printf("4. Cap nhat san pham\n");
        printf("5. Sap xep san pham theo gia\n");
        printf("6. Tim kiem san pham\n");
        printf("7. Ban san pham\n");
        printf("8. Doanh thu hien tai\n");
        printf("9. Thoat\n");
        printf("Lua chon cua ban: "); scanf("%d", &choice);
        getchar();
        switch(choice) {
            case 1:
                printf("Nhap so luong san pham: "); scanf("%d", &n);
                getchar();
                for(int i=0;i<n;i++) {
                    printf("Nhap thong tin san pham thu %d:\n", i+1);
                    inputProduct(&products[i]);
                    revenue -= products[i].quantity * products[i].importPrice;
                }
                break;
            case 2: showAllProducts(); break;
            case 3: addProduct(); break;
            case 4: updateProduct(); break;
            case 5: sortProducts(); break;
            case 6: searchProduct(); break;
            case 7: sellProduct(); break;
            case 8: showRevenue(); break;
            case 9: printf("Thoat chuong trinh.\n"); break;
            default: printf("Lua chon khong hop le!\n");
        }
    } while(choice != 9);
    return 0;
}

