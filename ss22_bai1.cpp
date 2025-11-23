#include <stdio.h>
#include <string.h>
#define MAX 100

struct Student {
    char name[50];
    int age;
    float grade;
};

void NhapStudent(struct Student *s) {
    printf("\nNhap ten: ");
    fflush(stdin);
    fgets(s->name, sizeof(s->name), stdin);
    s->name[strcspn(s->name, "\n")] = '\0'; 

    printf("Nhap tuoi: ");
    scanf("%d", &s->age);

    printf("Nhap diem trung binh: ");
    scanf("%f", &s->grade);
}

void HienThiStudent(struct Student s) {
    printf("\n--- Thong tin hoc sinh ---\n");
    printf("Ten: %s\n", s.name);
    printf("Tuoi: %d\n", s.age);
    printf("Diem TB: %.2f\n", s.grade);
}

float TinhDiemTrungBinh(struct Student arr[], int n) {
    float sum = 0;
    for (int i = 0; i < n; i++) {
        sum += arr[i].grade;
    }
    return sum / n;
}

int main() {
    struct Student students[MAX];
    int n = 0;
    int choice;

    do {
        printf("\n========= MENU =========\n");
        printf("1. Nhap thong tin hoc sinh\n");
        printf("2. Hien thi thong tin tat ca hoc sinh\n");
        printf("3. Tinh diem trung binh cua tat ca hoc sinh\n");
        printf("0. Thoat\n");
        printf("Chon chuc nang: ");
        scanf("%d", &choice);
        getchar();  

        switch(choice) {
            case 1:
                printf("\nNhap so luong hoc sinh: ");
                scanf("%d", &n);
                getchar();
                for (int i = 0; i < n; i++) {
                    printf("\n--- Hoc sinh %d ---\n", i + 1);
                    NhapStudent(&students[i]);
                }
                break;

            case 2:
                if (n == 0) {
                    printf("\nChua co du lieu hoc sinh!\n");
                } else {
                    for (int i = 0; i < n; i++) {
                        HienThiStudent(students[i]);
                    }
                }
                break;

            case 3:
                if (n == 0) printf("\nChua co du lieu de tinh!\n");
                else {
                    printf("\nDiem trung binh tat ca hoc sinh = %.2f\n",
                           TinhDiemTrungBinh(students, n));
                }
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

