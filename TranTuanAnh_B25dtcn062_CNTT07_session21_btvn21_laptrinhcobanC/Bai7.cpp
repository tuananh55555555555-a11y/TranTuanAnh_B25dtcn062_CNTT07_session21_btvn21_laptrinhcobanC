#include <stdio.h>
#include <string.h>

struct Book {
    char code[20];
    char title[50];
    char author[50];
    float price;
    char category[30];
};

struct Book books[100];
int n = 0;

void inputBook(struct Book *b) {
    printf("Ma sach: "); scanf("%s", b->code);
    getchar();
    printf("Ten sach: "); fgets(b->title, sizeof(b->title), stdin);
    b->title[strcspn(b->title, "\n")] = 0;
    printf("Tac gia: "); fgets(b->author, sizeof(b->author), stdin);
    b->author[strcspn(b->author, "\n")] = 0;
    printf("Gia tien: "); scanf("%f", &b->price);
    getchar();
    printf("The loai: "); fgets(b->category, sizeof(b->category), stdin);
    b->category[strcspn(b->category, "\n")] = 0;
}

void printBook(struct Book b) {
    printf("%-10s %-20s %-20s %-10.2f %-15s\n", b.code, b.title, b.author, b.price, b.category);
}

void showAllBooks() {
    printf("Ma sach  Ten sach            Tac gia             Gia      The loai\n");
    for(int i=0;i<n;i++) {
        printBook(books[i]);
    }
}

void insertBook() {
    int pos;
    printf("Nhap vi tri can them (0 -> %d): ", n);
    scanf("%d", &pos);
    if(pos < 0 || pos > n) {
        printf("Vi tri khong hop le!\n");
        return;
    }
    getchar();
    for(int i=n;i>pos;i--) books[i] = books[i-1];
    inputBook(&books[pos]);
    n++;
}

void deleteBook() {
    char code[20];
    printf("Nhap ma sach can xoa: "); scanf("%s", code);
    int found = 0;
    for(int i=0;i<n;i++) {
        if(strcmp(books[i].code, code)==0) {
            for(int j=i;j<n-1;j++) books[j] = books[j+1];
            n--;
            found = 1;
            printf("Xoa thanh cong!\n");
            break;
        }
    }
    if(!found) printf("Khong tim thay ma sach!\n");
}

void updateBook() {
    char code[20];
    printf("Nhap ma sach can cap nhat: "); scanf("%s", code);
    int found = 0;
    for(int i=0;i<n;i++) {
        if(strcmp(books[i].code, code)==0) {
            printf("Nhap thong tin moi:\n");
            getchar();
            inputBook(&books[i]);
            found = 1;
            printf("Cap nhat thanh cong!\n");
            break;
        }
    }
    if(!found) printf("Khong tim thay ma sach!\n");
}

void sortBooks() {
    int choice;
    printf("1. Tang dan\n2. Giam dan\nLua chon: "); scanf("%d", &choice);
    for(int i=0;i<n-1;i++) {
        for(int j=i+1;j<n;j++) {
            if((choice==1 && books[i].price>books[j].price) ||
               (choice==2 && books[i].price<books[j].price)) {
                struct Book tmp = books[i];
                books[i] = books[j];
                books[j] = tmp;
            }
        }
    }
    printf("Sap xep xong!\n");
}

void searchBook() {
    char name[50];
    getchar();
    printf("Nhap ten sach can tim: ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = 0;
    int found = 0;
    for(int i=0;i<n;i++) {
        if(strstr(books[i].title, name)!=NULL) {
            printBook(books[i]);
            found = 1;
        }
    }
    if(!found) printf("Khong tim thay sach!\n");
}

int main() {
    int choice;
    do {
        printf("\nMENU\n");
        printf("1. Nhap so luong va thong tin sach\n");
        printf("2. Hien thi thong tin sach\n");
        printf("3. Them sach vao vi tri\n");
        printf("4. Xoa sach theo ma\n");
        printf("5. Cap nhat thong tin sach theo ma\n");
        printf("6. Sap xep sach theo gia\n");
        printf("7. Tim kiem sach theo ten\n");
        printf("8. Thoat\n");
        printf("Lua chon cua ban: "); scanf("%d", &choice);
        getchar();
        switch(choice) {
            case 1:
                printf("Nhap so luong sach: "); scanf("%d", &n);
                getchar();
                for(int i=0;i<n;i++) {
                    printf("Nhap thong tin sach thu %d:\n", i+1);
                    inputBook(&books[i]);
                }
                break;
            case 2: showAllBooks(); break;
            case 3: insertBook(); break;
            case 4: deleteBook(); break;
            case 5: updateBook(); break;
            case 6: sortBooks(); break;
            case 7: searchBook(); break;
            case 8: printf("Thoat chuong trinh.\n"); break;
            default: printf("Lua chon khong hop le!\n");
        }
    } while(choice != 8);
    return 0;
}

