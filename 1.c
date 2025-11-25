#include <stdio.h>           //
#include <string.h>         // 	khai bao thu vien
#include <stdlib.h>        //

#define MAX_PRODUCTS 100  // gioi han so luong hang hoa

typedef struct {
    char productId[10]; // ma hang hoa
    char name[50]; // ten mat hang
    char unit[10]; //don vi(cai, hop , kg)
    int qty;  // so luong ton kho
    int status; // trang thai
} Product;

//  MANG LUU DANH SACH SAN PHAM  //
Product products[MAX_PRODUCTS];// mang luu danh sach cac mat hang
int productCount = 0; // so luong mat hang co trong danh sach

//   MANG TIM KIEM THEO MA //
int findProductIndex(char id[]) { //duyet toan bo danh sach
    for(int i = 0; i < productCount; i++){
        if(strcmp(products[i].productId, id) == 0)
            return i;
    }// neu khong trung thi tra ve vi tri 
    return -1;//neu khong co thi ve return -1
}

// HAM IN  1 SAN PHAM  //
void printProduct(Product p) { // in theo dinh dang bang
    printf("%-10s | %-20s | %-10s | %5d | %s\n", 
           p.productId, p.name, p.unit, p.qty, 
           p.status == 1 ? "Con su dung" : "Het han"); // neu == 1 thi con sung dung , con neu == 0 thi het han
}

// HAM CHO ENTER  //
void waitEnter() { // buoc nguoi dung phai nhan enter de tiep tuc
    printf("\nNhan Enter de tiep tuc...");
    while(getchar() != '\n'); 
}

//  THEM SAN PHAM MOI //
void addNewProduct() {
    if(productCount >= MAX_PRODUCTS){ // Neu so luong san pham lon hon so luong san pham toi da
        printf("\n>>> Danh sach hang hoa da day, them moi that bai!\n"); // bao loi va khong the nhap
        waitEnter();
        return;
    }

    Product newProduct;
    char tempId[10];

    printf("\n======= Them mat hang moi =======\n");


    do {
        printf("Nhap ma hang hoa: ");
        fgets(tempId, sizeof(tempId), stdin);  // nhap ma hang
        tempId[strcspn(tempId, "\n")] = 0; 

        if(strlen(tempId) == 0){
            printf("Loi! productId khong duoc de trong!\n"); // khong cho phep nguoi dung de rong 
            continue;
        }
        if(findProductIndex(tempId) != -1){
            printf("Loi! productId bi trung!\n"); // khong cho phep nguoi dung de rong
            continue;
        }
        break;
    } while(1);
    strcpy(newProduct.productId, tempId);


    do {
        printf("Nhap ten hang hoa: ");
        fgets(newProduct.name, sizeof(newProduct.name), stdin);
        newProduct.name[strcspn(newProduct.name, "\n")] = 0;

        if(strlen(newProduct.name) == 0){
            printf("Loi! ten hang khong duoc de trong!\n");
            continue;
        }
        break;
    } while(1);

    do {
        char buf[20];
        printf("Nhap so luong ton kho: ");
        fgets(buf, sizeof(buf), stdin);
        newProduct.qty = atoi(buf);
        if(newProduct.qty < 0){
            printf("Loi! so luong >=0\n");
            continue;
        }
        break;
    } while(1);

    do {
        printf("Nhap don vi hang hoa: ");
        fgets(newProduct.unit, sizeof(newProduct.unit), stdin);
        newProduct.unit[strcspn(newProduct.unit, "\n")] = 0;

        if(strlen(newProduct.unit) == 0){
            printf("Loi! don vi khong duoc de trong!\n");
            continue;
        }
        break;
    } while(1);

    newProduct.status = 1; 
    products[productCount++] = newProduct;

    printf("\n>>> Them moi hang hoa thanh cong!\n");
    waitEnter();
}

// CAP NHAT SAN PHAM //
void updateProduct() {
    char id[10];
    printf("\nNhap ma hang hoa can cap nhat: "); // nhap ma hang can sua
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = 0;

    int index = findProductIndex(id);
    if(index == -1){
        printf("Vat tu %s khong ton tai!\n", id); // neu khong ton tai bao loi
        waitEnter();
        return;
    }

    Product *p = &products[index];

    printf("Thong tin hien tai:\n"); // hien thi thong tin hien tai
    printProduct(*p);

    do {
        printf("Nhap ten moi: ");  // nhap mot ten moi 
        fgets(p->name, sizeof(p->name), stdin);
        p->name[strcspn(p->name, "\n")] = 0;

        if(strlen(p->name) == 0){
            printf("Loi! ten hang khong duoc de trong!\n");// thong bao loi neu de trong
            continue;
        }
        break;
    } while(1);


    do {
        char buf[20];
        printf("Nhap so luong moi: ");
        fgets(buf, sizeof(buf), stdin);
        p->qty = atoi(buf);
        if(p->qty < 0){
            printf("Loi! so luong >=0\n");
            continue;
        }
        break;
    } while(1);


    do {
        printf("Nhap don vi moi: ");
        fgets(p->unit, sizeof(p->unit), stdin);
        p->unit[strcspn(p->unit, "\n")] = 0;

        if(strlen(p->unit) == 0){
            printf("Loi! don vi khong duoc de trong!\n");
            continue;
        }
        break;
    } while(1);

    printf("\n>>> Cap nhat hang hoa %s thanh cong!\n", id);
    waitEnter();
}

//  HIEN THI DANH SACH //
void listProducts() {
    if(productCount == 0){
        printf("\nDanh sach hang hoa rong!\n");
        waitEnter();
        return;
    }

    printf("\n%-10s | %-20s | %-10s | %5s | %s\n","ID","Ten","Don vi","SL","Trang thai");
    for(int i = 0; i<productCount; i++){
        printProduct(products[i]);
    }
    waitEnter();
}


int main() {
    char buf[10];
    int choice;
    do {
        system("cls"); 
        printf("=== GROCERY STORE MANAGEMENT SYSTEM ===\n");
        printf("1. Them mat hang moi\n");
        printf("2. Cap nhat thong tin\n");
        printf("3. Hien thi danh sach hang hoa\n");
        printf("0. Thoat\n");

        while(1) {
            printf("Lua chon: ");
            fgets(buf, sizeof(buf), stdin);
            buf[strcspn(buf, "\n")] = 0;
            if(strlen(buf) == 0) continue;
            choice = atoi(buf);
            break;
        }

        switch(choice){
            case 1: addNewProduct(); break;
            case 2: updateProduct(); break;
            case 3: listProducts(); break;
            case 0: printf("Thoat chuong trinh...\n"); break;
            default: printf("Lua chon khong hop le!\n"); waitEnter();
        }
    } while(choice != 0);

    return 0;
}

