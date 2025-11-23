#include <stdio.h>
#include <string.h>
#define MAX 100

struct Contact {
    char name[50];
    char phoneNumber[15];
    char email[50];
};

void AddContact(struct Contact contacts[], int *n) {
    printf("\nNhap ten: ");
    fflush(stdin);
    fgets(contacts[*n].name, sizeof(contacts[*n].name), stdin);
    contacts[*n].name[strcspn(contacts[*n].name, "\n")] = '\0';

    printf("Nhap so dien thoai: ");
    fgets(contacts[*n].phoneNumber, sizeof(contacts[*n].phoneNumber), stdin);
    contacts[*n].phoneNumber[strcspn(contacts[*n].phoneNumber, "\n")] = '\0';

    printf("Nhap email: ");
    fgets(contacts[*n].email, sizeof(contacts[*n].email), stdin);
    contacts[*n].email[strcspn(contacts[*n].email, "\n")] = '\0';

    (*n)++;
    printf("\n>>> Da them lien he thanh cong!\n");
}

void DisplayContacts(struct Contact contacts[], int n) {
    if (n == 0) {
        printf("\nDanh ba rong!\n");
        return;
    }

    printf("\n===== DANH SACH LIEN HE =====\n");
    for (int i = 0; i < n; i++) {
        printf("\nLien he %d:\n", i + 1);
        printf("Ten: %s\n", contacts[i].name);
        printf("SDT: %s\n", contacts[i].phoneNumber);
        printf("Email: %s\n", contacts[i].email);
    }
}

void SearchByName(struct Contact contacts[], int n) {
    char key[50];
    printf("\nNhap ten can tim: ");
    fflush(stdin);
    fgets(key, sizeof(key), stdin);
    key[strcspn(key, "\n")] = '\0';

    int found = 0;

    for (int i = 0; i < n; i++) {
        if (strcmp(contacts[i].name, key) == 0) {
            printf("\n--- Thong tin tim thay ---\n");
            printf("Ten: %s\n", contacts[i].name);
            printf("SDT: %s\n", contacts[i].phoneNumber);
            printf("Email: %s\n", contacts[i].email);
            found = 1;
        }
    }

    if (!found) {
        printf("\n>>> Khong tim thay lien he!\n");
    }
}

void DeleteByName(struct Contact contacts[], int *n) {
    char key[50];
    printf("\nNhap ten can xoa: ");
    fflush(stdin);
    fgets(key, sizeof(key), stdin);
    key[strcspn(key, "\n")] = '\0';

    int pos = -1;

    for (int i = 0; i < *n; i++) {
        if (strcmp(contacts[i].name, key) == 0) {
            pos = i;
            break;
        }
    }

    if (pos == -1) {
        printf("\n>>> Khong tim thay lien he de xoa!\n");
        return;
    }

    for (int i = pos; i < *n - 1; i++) {
        contacts[i] = contacts[i + 1];
    }

    (*n)--;
    printf("\n>>> Da xoa thanh cong!\n");
}

int main() {
    struct Contact contacts[MAX];
    int n = 0;
    int choice;

    do {
        printf("\n========== MENU ==========\n");
        printf("1. Them lien he moi\n");
        printf("2. Hien thi tat ca lien he\n");
        printf("3. Tim kiem theo ten\n");
        printf("4. Xoa lien he theo ten\n");
        printf("0. Thoat\n");
        printf("Chon chuc nang: ");
        scanf("%d", &choice);
        getchar(); 

        switch (choice) {
            case 1:
                AddContact(contacts, &n);
                break;

            case 2:
                DisplayContacts(contacts, n);
                break;

            case 3:
                SearchByName(contacts, n);
                break;

            case 4:
                DeleteByName(contacts, &n);
                break;

            case 0:
                printf("\nThoat chuong trinh...\n");
                break;

            default:
                printf("\nLua chon khong hop le!\n");
        }

    } while (choice != 0);

    return 0;
}

