#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <windows.h>

void textColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

struct Product {
    char id[15];  // ma hang hoa
    char name[50];// ten hang hoa
    char unit[10];// don vi hang hoa
    int quantity;// so luong ton kho
    int status;// trang thai(1:con su dung, 0:da het han)
};
typedef struct Product Product;

struct Transaction {
    char productId[15];  
    int quantity;       
    char type[5];        
};
typedef struct Transaction Transaction;

Product products[100];
	int pCount = 0;

Transaction transactions[500];
	int tCount = 0;

	void clearBuffer();
	int findProductIndex(char *id);
	int isIdExists(char *id);
	void toLowerCase(char *str);
	int isStringEmptyOrWhitespace(char *str);

	void printProductHeader();
	void printProductDetails(Product p);
	void printMenu();
	void initializeDummyData();
	void swapProducts(Product *a, Product *b);
	void saveTransaction(char *id, int qty, char *type);

	void F01_AddProduct();
	void F02_UpdateProduct();
	void F03_ManageStatus();
	void F04_SearchProduct();
	void F05_ListMaterials();
	void F06_SortMaterials();
	void F07_Transaction();
	void F08_HistoryTransaction();

int isStringEmptyOrWhitespace(char *str) {
    if (str == NULL || *str == '\0') {
        return 1;
    }
    for (int i = 0; str[i]; i++) {
        if (!isspace((unsigned char)str[i])) {
            return 0;
        }
    }
    return 1;
}

void clearBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int findProductIndex(char *id) {
    for (int i = 0; i < pCount; i++) {
        if (strcmp(products[i].id, id) == 0) return i;
    }
    return -1;
}

int isIdExists(char *id) {
    return findProductIndex(id) != -1;
}

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

void printProductHeader() {
    textColor(10);
    printf("----------------------------------------------------------------------------------------------------------------------\n");
    printf("| %-15s | %-50s | %-10s | %-10s | %-10s |\n", "MA HANG HOA", "TEN HANG HOA", "DON VI", "SO LUONG", "TRANG THAI");
    printf("----------------------------------------------------------------------------------------------------------------------\n");
    textColor(7);
}

void printProductDetails(Product p) {
    printf("| %-15s | %-50s | %-10s | %-10d | %-10s |\n",
           p.id, p.name, p.unit, p.quantity, p.status == 1 ? "Con SD (1)" : "Het Han (0)");
}

void printMenu() {
	textColor(13);
    printf(" - Thai CNTT6 - \n");
    textColor(14);
    printf("\n========================================\n");
    printf("|     CHUONG TRINH QUAN LY HANG HOA     |\n");
    printf("========================================\n");
    printf("| %-3s | %-30s |\n", "STT", "CHUC NANG");
    printf("----------------------------------------\n");
    printf("| %-3d | %-30s |\n", 1, "F01 - Them hang hoa moi");
    printf("| %-3d | %-30s |\n", 2, "F02 - Cap nhat thong tin");
    printf("| %-3d | %-30s |\n", 3, "F03 - Quan ly trang thai");
    printf("| %-3d | %-30s |\n", 4, "F04 - Tra cuu tim kiem");
    printf("| %-3d | %-30s |\n", 5, "F05 - Danh sach phan trang");
    printf("| %-3d | %-30s |\n", 6, "F06 - Sap xep danh sach");
    printf("| %-3d | %-30s |\n", 7, "F07 - Giao dich xuat nhap");
    printf("| %-3d | %-30s |\n", 8, "F08 - Lich su xuat nhap");
    printf("| %-3d | %-30s |\n", 0, "F00 - Thoat chuong trinh");
    printf("========================================\n");
}

void initializeDummyData() {
    Product dummyProducts[] = {
        {"SP001", "Laptop Dell Vostro 3510", "Chiec", 15, 1},
        {"SP002", "Chuot khong day Logitech M200", "Cai", 45, 1},
        {"SP003", "Ban phim co T9", "Cai", 20, 1},
        {"SP004", "May in Canon LBP 2900", "Chiec", 5, 1},
        {"SP005", "Giay in A4 70gsm", "Ream", 100, 1},
        {"SP006", "But bi Thien Long B01", "Hop", 300, 1},
        {"SP007", "Keo dan giay loai lon", "Cai", 55, 0},
        {"SP008", "USB 3.0 64GB Kingston", "Cai", 80, 1},
        {"SP009", "Loa Bluetooth JBL Flip 6", "Chiec", 12, 0},
        {"SP010", "Cap sac Type C 2m", "Cai", 75, 0}
    };

    int numDummyProducts = sizeof(dummyProducts) / sizeof(dummyProducts[0]);

    for (int i = 0; i < numDummyProducts; i++) {
        products[pCount] = dummyProducts[i];
        pCount++;
    }

    Transaction dummyTransactions[] = {
        {"SP001", 5, "IN"},
        {"SP002", 10, "IN"},
        {"SP001", 2, "OUT"},
        {"SP005", 5, "OUT"},
        {"SP001", 3, "IN"}
    };
    int numDummyTrans = sizeof(dummyTransactions) / sizeof(dummyTransactions[0]);
    for (int i = 0; i < numDummyTrans; i++) {
        transactions[tCount] = dummyTransactions[i];
        tCount++;
    }
}

void swapProducts(Product *a, Product *b) {
    Product temp = *a;
    *a = *b;
    *b = temp;
}

void saveTransaction(char *id, int qty, char *type) {
    if (tCount >= 500) {
        textColor(12);
        printf("[WARNING] Bo nho luu tru lich su giao dich da day. Khong the luu giao dich moi.\n");
        return;
    }

    strcpy(transactions[tCount].productId, id);
    transactions[tCount].quantity = qty;
    strcpy(transactions[tCount].type, type);
    tCount++;
}

int main() {
    int choice;
    char input[10];

    system("cls");
    initializeDummyData();
    printMenu();

    do {
        textColor(14);
        printf("Nhap lua chon: ");

        if (fgets(input, sizeof(input), stdin) == NULL) {
            choice = -1;
            continue;
        }
        input[strcspn(input, "\n")] = 0;

        if (isStringEmptyOrWhitespace(input)) {
            choice = -1;
        } else {
            choice = atoi(input);
            if (choice == 0 && strcmp(input, "0") != 0) {
                 choice = -1;
            }
        }

        switch (choice) {
            case 1: F01_AddProduct(); break;
            case 2: F02_UpdateProduct(); break;
            case 3: F03_ManageStatus(); break;
            case 4: F04_SearchProduct(); break;
            case 5: F05_ListMaterials(); break;
            case 6: F06_SortMaterials(); break;
            case 7: F07_Transaction(); break;
            case 8: F08_HistoryTransaction(); break;
            case 0: printf("Thoat chuong trinh.\n"); break;
            default:
                if (choice != -1) {
                    printf("Lua chon khong hop le!\n");
                }
                break;
        }

        if (choice != 0) {
            textColor(15);
            printf("\nNhan ENTER de quay lai Menu chinh...");
            clearBuffer();
            system("cls");
            printMenu();
        }

    } while (choice != 0);

    return 0;
}

void F01_AddProduct() {
    if (pCount >= 100) {
        textColor(12);
        printf("\nDanh sach da day. Them moi that bai.\n");
        return;
    }

    Product p;
    int isValidInput;

    printf("\n=== THEM MAT HANG MOI ===\n");

    do {
        isValidInput = 1;
        printf("Nhap ma san pham: ");
        fgets(p.id, sizeof(p.id), stdin);
        p.id[strcspn(p.id, "\n")] = 0;

        if (isStringEmptyOrWhitespace(p.id)) {
            textColor(12);
            printf("Ma san pham khong duoc de trong hoac chi chua khoang trang! Vui long nhap lai.\n");
            textColor(14);
            isValidInput = 0;
        } else if (isIdExists(p.id)) {
            textColor(12);
            printf("Loi: Ma san pham <%s> da ton tai! Vui long nhap ma khac.\n", p.id);
            textColor(14);
            isValidInput = 0;
        }
    } while (!isValidInput);

    do {
        isValidInput = 1;
        printf("Nhap ten san pham: ");
        fgets(p.name, sizeof(p.name), stdin);
        p.name[strcspn(p.name, "\n")] = 0;
        if (isStringEmptyOrWhitespace(p.name)) {
            textColor(12);
            printf("Ten san pham khong duoc de trong hoac chi chua khoang trang! Vui long nhap lai.\n");
            textColor(14);
            isValidInput = 0;
        }
    } while (!isValidInput);

    do {
        isValidInput = 1;
        printf("Nhap don vi tinh: ");
        fgets(p.unit, sizeof(p.unit), stdin);
        p.unit[strcspn(p.unit, "\n")] = 0;
        if (isStringEmptyOrWhitespace(p.unit)) {
            textColor(12);
            printf("Don vi tinh khong duoc de trong hoac chi chua khoang trang! Vui long nhap lai.\n");
            textColor(14);
            isValidInput = 0;
        }
    } while (!isValidInput);

    int input_status;
    char qty_str[10];
    do {
        input_status = 1;
        printf("Nhap so luong ton kho (la so nguyen >= 0): ");
        if (fgets(qty_str, sizeof(qty_str), stdin) == NULL) {
            input_status = 0;
            continue;
        }
        qty_str[strcspn(qty_str, "\n")] = 0;

        if (isStringEmptyOrWhitespace(qty_str)) {
            textColor(12);
            printf("So luong khong duoc de trong hoac chi chua khoang trang! Vui long nhap lai.\n");
            textColor(14);
            input_status = 0;
        } else {
            p.quantity = atoi(qty_str);
            if (p.quantity == 0 && strcmp(qty_str, "0") != 0) {
                textColor(12);
                printf("So luong khong hop le (phai la so nguyen)! Vui long nhap lai.\n");
                textColor(14);
                input_status = 0;
            } else if (p.quantity < 0) {
                textColor(12);
                printf("So luong khong hop le (>=0)! Vui long nhap lai.\n");
                textColor(14);
                input_status = 0;
            }
        }
    } while (input_status != 1);

    p.status = 1;

    products[pCount] = p;
    pCount++;
    textColor(11);
    printf("Them moi hang hoa <%s> thanh cong!\n", p.id);
}

void F02_UpdateProduct() {
    char id[15];
    char name[50], unit[10];
    int qty;
    char qty_str[10];

    printf("\n=== CAP NHAT THONG TIN HANG HOA ===\n");
    printf("Nhap ma hang hoa can cap nhat: ");
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = 0;

    if (isStringEmptyOrWhitespace(id)) {
        textColor(12);
        printf("Ma hang hoa khong duoc de trong hoac chi chua khoang trang!\n");
        return;
    }

    int index = findProductIndex(id);
    if (index == -1) {
        textColor(12);
        printf("Vat tu <%s> khong ton tai trong danh sach.\n", id);
        return;
    }

    printf("--- Thong tin cu cua <%s>:\n", id);
    printProductHeader();
    printProductDetails(products[index]);
    printf("--------------------------------------------------------------------------------------------------------------------\n");

    printf("Nhap ten moi: ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = 0;
    if (isStringEmptyOrWhitespace(name)) {
        textColor(12);
        printf("Ten hang khong duoc de trong hoac chi chua khoang trang! Cap nhat that bai.\n");
        return;
    }

    printf("Nhap so luong moi: ");
    if (fgets(qty_str, sizeof(qty_str), stdin) == NULL) {
        textColor(12);
        printf("Loi doc du lieu! Cap nhat that bai.\n");
        return;
    }
    qty_str[strcspn(qty_str, "\n")] = 0;

    if (isStringEmptyOrWhitespace(qty_str)) {
          textColor(12);
          printf("So luong khong duoc de trong hoac chi chua khoang trang! Cap nhat that bai.\n");
          return;
    }

    qty = atoi(qty_str);

    if (qty == 0 && strcmp(qty_str, "0") != 0) {
          textColor(12);
          printf("So luong khong hop le (phai la so nguyen)! Cap nhat that bai.\n");
          return;
    } else if (qty < 0) {
          textColor(12);
          printf("So luong khong hop le (>=0)! Cap nhat that bai.\n");
          return;
    }

    printf("Nhap don vi tinh moi: ");
    fgets(unit, sizeof(unit), stdin);
    unit[strcspn(unit, "\n")] = 0;
    if (isStringEmptyOrWhitespace(unit)) {
        textColor(12);
        printf("Don vi tinh khong duoc de trong hoac chi chua khoang trang! Cap nhat that bai.\n");
        return;
    }

    strcpy(products[index].name, name);
    products[index].quantity = qty;
    strcpy(products[index].unit, unit);

    textColor(11);
    printf("Cap nhat hang hoa <%s> thanh cong!\n", id);
}

void F03_ManageStatus() {
    char id[15];
    int index;

    printf("\n=== QUAN LY TRANG THAI HANG HOA (DOI TRANG THAI TU 1 VE 0) ===\n");
    printf("Nhap ma hang hoa can doi trang thai: ");

    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = 0;

    if (isStringEmptyOrWhitespace(id)) {
        textColor(12);
        printf("Ma san pham khong duoc de trong hoac chi chua khoang trang!\n");
        return;
    }

    index = findProductIndex(id);

    if (index == -1) {
        textColor(12);
        printf("Vat tu <%s> khong ton tai trong danh sach.\n", id);
    } else {
        if (products[index].status == 0) {
            textColor(13);
            printf("Hang hoa <%s> da o trang thai Het Han (0) truoc do.\n", id);
        } else {
            products[index].status = 0;

            textColor(11);
            printf("Doi trang thai hang hoa <%s> thanh cong! Trang thai moi: 0 (Da het han).\n", id);
        }
    }
}

void F04_SearchProduct() {
    char search_id[15], search_name[50];
    int found = 0;

    printf("\n=== TRA CUU TIM KIEM HANG HOA ===\n");

    printf("Nhap Ma hang hoa can tim (De trong neu tim theo Ten): ");
    fgets(search_id, sizeof(search_id), stdin);
    search_id[strcspn(search_id, "\n")] = 0;

    if (isStringEmptyOrWhitespace(search_id)) {
        printf("Nhap Ten hang hoa can tim (De trong neu tim theo Ma): ");
        fgets(search_name, sizeof(search_name), stdin);
        search_name[strcspn(search_name, "\n")] = 0;

        if (isStringEmptyOrWhitespace(search_name)) {
            textColor(12);
            printf("Vui long nhap Ma hoac Ten san pham de tim kiem!\n");
            return;
        }
    } else {
        strcpy(search_name, "");
    }

    if (pCount == 0) {
        textColor(12);
        printf("Danh sach hang hoa dang rong, khong co gi de tim kiem.\n");
        return;
    }

    char lower_search_id[15];
    char lower_search_name[50];

    strcpy(lower_search_id, search_id);
    toLowerCase(lower_search_id);

    strcpy(lower_search_name, search_name);
    toLowerCase(lower_search_name);

    for (int i = 0; i < pCount; i++) {
        char lower_product_id[15];
        char lower_product_name[50];

        strcpy(lower_product_id, products[i].id);
        toLowerCase(lower_product_id);

        strcpy(lower_product_name, products[i].name);
        toLowerCase(lower_product_name);

        int id_match = (strlen(search_id) > 0 && strstr(lower_product_id, lower_search_id) != NULL);

        int name_match = (strlen(search_name) > 0 && strstr(lower_product_name, lower_search_name) != NULL);

        if (id_match || name_match) {
            if (found == 0) {
                printProductHeader();
            }
            printProductDetails(products[i]);
            found++;
        }
    }

    if (found > 0) {
        printf("--------------------------------------------------------------------------------------------------------------------------------\n");
        textColor(11);
        printf("Thong bao: Tim thay %d vat tu trong danh sach.\n", found);
    } else {
        textColor(12);
        printf("Khong tim thay bat ky hang hoa nao theo tieu chi da nhap.\n");
    }
    textColor(14);
}

void F05_ListMaterials() {
    printf("\n=== F05 - DANH SACH PHAN TRANG HANG HOA ===\n");

    if (pCount == 0) {
        textColor(12);
        printf("Danh sach hang hoa dang rong.\n"); 
        return;
    }

    int currentPage = 1;
    const int itemPerPage = 2;
    int totalPages = (pCount + itemPerPage - 1) / itemPerPage;
    int index = 0;
    char input_option[10];

    do {
        int startIndex = (currentPage - 1) * itemPerPage;
        int endIndex = startIndex + itemPerPage;
        if (endIndex > pCount) {
            endIndex = pCount;
        }

        system("cls");
        printMenu();

        textColor(11);
        printf("\n-- DANH SACH HANG HOA (TRANG %d/%d) --\n", currentPage, totalPages);
        textColor(7);

        printProductHeader();

        for (index = startIndex; index < endIndex; index++) {
             printProductDetails(products[index]);
        }
        printf("--------------------------------------------------------------------------------------------------------------------------------\n");

        textColor(14);
        printf("\n[Trang %d/%d] | Tong so vat tu: %d\n", currentPage, totalPages, pCount);
        printf("Nhap: [ENTER] de xem trang tiep theo, [So Trang] de den trang cu the, [0] de ket thuc.\n");
        printf("Lua chon cua ban: ");

        if (fgets(input_option, sizeof(input_option), stdin) == NULL) {
            continue;
        }
        input_option[strcspn(input_option, "\n")] = 0;

        if (isStringEmptyOrWhitespace(input_option)) {
            currentPage++;
            if (currentPage > totalPages) {
                currentPage = 1;
            }
        } else {
            int choice_page = atoi(input_option);

            if (choice_page == 0) { 
                return;
            } else if (choice_page >= 1 && choice_page <= totalPages) {
                currentPage = choice_page;
            } else {
                textColor(12);
                printf("So trang khong hop le (%d)! Vui long nhap so trong khoang [1 - %d].\n", choice_page, totalPages);
                clearBuffer();
            }
        }

    } while (1);
}

void F06_SortMaterials() {
    printf("\n=== F06 - SAP XEP DANH SACH HANG HOA ===\n");

    if (pCount == 0) {
        textColor(12);
        printf("Danh sach hang hoa dang rong. Khong the sap xep.\n"); 
        return;
    }

    char input[10];
    int choice;

    textColor(14);
    printf("Chon tieu chi sap xep:\n");
    printf("1. Sap xep tang dan theo TEN hang hoa\n");
    printf("2. Sap xep tang dan theo SO LUONG ton kho\n");
    printf("Nhap lua chon (1 hoac 2): ");

    if (fgets(input, sizeof(input), stdin) == NULL) {
        textColor(12);
        printf("Loi doc du lieu!\n");
        return;
    }
    input[strcspn(input, "\n")] = 0;

    if (isStringEmptyOrWhitespace(input)) {
        choice = -1;
    } else {
        choice = atoi(input);
        if (choice != 1 && choice != 2) {
             textColor(12);
             printf("Lua chon khong hop le! Vui long nhap 1 hoac 2.\n");
             return;
        }
    }

    int i, j;
    for (i = 0; i < pCount - 1; i++) {
        for (j = 0; j < pCount - i - 1; j++) {
            int shouldSwap = 0;

            if (choice == 1) { 
                char name1[50], name2[50];
                strcpy(name1, products[j].name);
                toLowerCase(name1);
                strcpy(name2, products[j+1].name);
                toLowerCase(name2);

                if (strcmp(name1, name2) > 0) {
                    shouldSwap = 1;
                }
            } else if (choice == 2) { 
                if (products[j].quantity > products[j+1].quantity) {
                    shouldSwap = 1;
                }
            }

            if (shouldSwap) {
                swapProducts(&products[j], &products[j+1]);
            }
        }
    }

    textColor(11);
    if (choice == 1) {
        printf("\n=> Danh sach DA SAP XEP TANG DAN theo TEN:\n");
    } else {
        printf("\n=> Danh sach DA SAP XEP TANG DAN theo SO LUONG:\n");
    }

    printProductHeader();
    for (i = 0; i < pCount; i++) {
        printProductDetails(products[i]);
    }
    printf("----------------------------------------------------------------------------------------------------------------------\n");
    textColor(7);
}

void F07_Transaction() {
    printf("\n=== F07 - GIAO DICH XUAT/NHAP HANG HOA ===\n");

    char choiceStr[10];
    int choice;

    do {
        textColor(14);
        printf("Ban muon thuc hien giao dich: 1. Nhap hang (IN) | 2. Xuat hang (OUT)? (Nhap 1 hoac 2): ");
        if (fgets(choiceStr, sizeof(choiceStr), stdin) == NULL) return;
        choiceStr[strcspn(choiceStr, "\n")] = 0;

        if (isStringEmptyOrWhitespace(choiceStr)) {
             choice = -1;
        } else {
             choice = atoi(choiceStr);
        }

        if (choice != 1 && choice != 2) {
            textColor(12);
            printf("Lua chon khong hop le! Vui long nhap 1 hoac 2.\n");
        }
    } while (choice != 1 && choice != 2);

    char product_id[15];
    char qty_str[10];
    int qty;
    int index;

    do {
        printf("Nhap ma hang hoa can %s: ", choice == 1 ? "NHAP" : "XUAT");
        if (fgets(product_id, sizeof(product_id), stdin) == NULL) return;
        product_id[strcspn(product_id, "\n")] = 0;

        if (isStringEmptyOrWhitespace(product_id)) {
            textColor(12);
            printf("Ma hang hoa khong duoc de trong! Vui long nhap lai.\n");
        } else {
            index = findProductIndex(product_id);
            if (index == -1) {
                textColor(12);
                printf("Ma hang hoa <%s> khong ton tai trong danh sach. Giao dich that bai.\n", product_id);
                return; 
            }
            break;
        }
    } while (1);

    printf("--- Thong tin hien tai cua <%s>:\n", product_id);
    printProductHeader();
    printProductDetails(products[index]);
    printf("----------------------------------------------------------------------------------------------------------------------\n");

    do {
        printf("Nhap so luong can %s (nguyen duong > 0): ", choice == 1 ? "NHAP" : "XUAT");
        if (fgets(qty_str, sizeof(qty_str), stdin) == NULL) return;
        qty_str[strcspn(qty_str, "\n")] = 0;

        qty = atoi(qty_str);

        if (qty == 0 && strcmp(qty_str, "0") != 0) {
            textColor(12);
            printf("So luong khong hop le (phai la so nguyen duong)! Vui long nhap lai.\n");
        } else if (qty <= 0) { 
             textColor(12);
            printf("So luong phai lon hon 0! Vui long nhap lai. \n");
        } else {
            break;
        }
    } while (1);

    if (choice == 1) { 
        products[index].quantity += qty;

        saveTransaction(product_id, qty, "IN");

        textColor(11);
        printf("\n[NHAP THANH CONG] Nhap hang <%s> thanh cong. So luong ton kho moi la: %d\n",
               product_id, products[index].quantity);

    } else { 
        if (qty > products[index].quantity) {
            textColor(12);
            printf("\n[XUAT THAT BAI] So luong xuat (%d) vuot qua so luong ton kho hien co (%d). Giao dich that bai.\n",
                   qty, products[index].quantity);
            return; 
        }

        products[index].quantity -= qty;

        saveTransaction(product_id, qty, "OUT");

        textColor(11);
        printf("\n[XUAT THANH CONG] Xuat hang <%s> thanh cong. So luong ton kho moi la: %d\n",
               product_id, products[index].quantity);
    }
}

void F08_HistoryTransaction() {
    printf("\n=== F08 - XEM LICH SU GIAO DICH XUAT/NHAP ===\n");

    if (tCount == 0) {
        textColor(12);
        printf("Hien tai chua co giao dich nao duoc ghi lai. Khong the xem lich su.\n");
        return;
    }

    char product_id[15];
    int totalTrans = 0;
    int index;

    do {
        printf("Nhap ma hang hoa can xem lich su: ");
        if (fgets(product_id, sizeof(product_id), stdin) == NULL) return;
        product_id[strcspn(product_id, "\n")] = 0;

        if (isStringEmptyOrWhitespace(product_id)) {
            textColor(12);
            printf("Ma hang hoa khong duoc de trong! Vui long nhap lai.\n");
        } else {
            break;
        }
    } while (1);

    textColor(11);
    printf("\n--- LICH SU GIAO DICH CUA HANG HOA <%s> ---\n", product_id);
    textColor(10);
    printf("-----------------------------------------------------------\n");
    printf("| %-15s | %-10s | %-15s |\n", "MA HANG HOA", "LOAI", "SO LUONG");
    printf("-----------------------------------------------------------\n");
    textColor(7);

    for (index = 0; index < tCount; index++) {
        char lower_input_id[15], lower_trans_id[15];
        strcpy(lower_input_id, product_id);
        toLowerCase(lower_input_id);
        strcpy(lower_trans_id, transactions[index].productId);
        toLowerCase(lower_trans_id);

        if (strcmp(lower_trans_id, lower_input_id) == 0) { 	
		        	printf("| %-15s | %-10s | %-15d |\n",
                    transactions[index].productId,
                    transactions[index].type,
                    transactions[index].quantity);
            totalTrans++; 
        }
    }
    printf("-----------------------------------------------------------\n");

    if (totalTrans > 0) {
        textColor(11);
        printf("Thong bao: Tim thay %d giao dich cho vat tu <%s>.\n", totalTrans, product_id);
    } else {
        textColor(13);
        printf("Vat tu <%s> chua co giao dich xuat/nhap nao duoc ghi lai.\n", product_id);
    }
}
