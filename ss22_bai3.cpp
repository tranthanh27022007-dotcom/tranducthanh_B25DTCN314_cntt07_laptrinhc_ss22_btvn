#include <stdio.h>
#include <string.h>
#define MAX 100

struct Date {
    int ngay;
    int thang;
    int nam;
};

struct SinhVien {
    char maSV[20];
    char hoTen[50];
    struct Date dob;
    char diaChi[100];
    char dienThoai[20];
};

void Nhap1SV(struct SinhVien *sv) {
    printf("\nNhap ma sinh vien: ");
    fflush(stdin);
    fgets(sv->maSV, sizeof(sv->maSV), stdin);
    sv->maSV[strcspn(sv->maSV, "\n")] = '\0';

    printf("Nhap ho ten: ");
    fgets(sv->hoTen, sizeof(sv->hoTen), stdin);
    sv->hoTen[strcspn(sv->hoTen, "\n")] = '\0';

    printf("Nhap ngay sinh (dd mm yyyy): ");
    scanf("%d %d %d", &sv->dob.ngay, &sv->dob.thang, &sv->dob.nam);
    getchar();

    printf("Nhap dia chi: ");
    fgets(sv->diaChi, sizeof(sv->diaChi), stdin);
    sv->diaChi[strcspn(sv->diaChi, "\n")] = '\0';

    printf("Nhap dien thoai: ");
    fgets(sv->dienThoai, sizeof(sv->dienThoai), stdin);
    sv->dienThoai[strcspn(sv->dienThoai, "\n")] = '\0';
}

void HienThi1SV(struct SinhVien sv) {
    printf("\n---------------------------------\n");
    printf("Ma SV: %s\n", sv.maSV);
    printf("Ho ten: %s\n", sv.hoTen);
    printf("Ngay sinh: %02d/%02d/%04d\n", sv.dob.ngay, sv.dob.thang, sv.dob.nam);
    printf("Dia chi: %s\n", sv.diaChi);
    printf("Dien thoai: %s\n", sv.dienThoai);
}

void XoaSV(struct SinhVien arr[], int *n, char maSV[]) {
    int pos = -1;
    for (int i = 0; i < *n; i++) {
        if (strcmp(arr[i].maSV, maSV) == 0) {
            pos = i;
            break;
        }
    }

    if (pos == -1) {
        printf("\n>>> Khong tim thay sinh vien!\n");
        return;
    }

    for (int i = pos; i < *n - 1; i++) {
        arr[i] = arr[i + 1];
    }
    (*n)--;

    printf("\n>>> Da xoa thanh cong!\n");
}

void CapNhatSV(struct SinhVien arr[], int n, char maSV[]) {
    int index = -1;

    for (int i = 0; i < n; i++) {
        if (strcmp(arr[i].maSV, maSV) == 0) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        printf("\n>>> Khong tim thay sinh vien de cap nhat!\n");
        return;
    }

    printf("\n--- Cap nhat thong tin sinh vien ---\n");
    Nhap1SV(&arr[index]);

    printf("\n>>> Cap nhat thanh cong!\n");
}

void SapXepTheoTen(struct SinhVien arr[], int n) {
    struct SinhVien temp;
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (strcmp(arr[i].hoTen, arr[j].hoTen) > 0) {
                temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }
    printf("\n>>> Da sap xep xong!\n");
}

void TimKiemSV(struct SinhVien arr[], int n, char maSV[]) {
    for (int i = 0; i < n; i++) {
        if (strcmp(arr[i].maSV, maSV) == 0) {
            printf("\n>>> Da tim thay sinh vien:\n");
            HienThi1SV(arr[i]);
            return;
        }
    }
    printf("\n>>> Khong tim thay sinh vien!\n");
}

int main() {
    struct SinhVien ds[MAX];
    int n = 0;
    int choice;
    char maSV[20];

    do {
        printf("\n================ MENU ================\n");
        printf("1. Nhap danh sach sinh vien\n");
        printf("2. Hien thi danh sach sinh vien\n");
        printf("3. Them sinh vien vao cuoi danh sach\n");
        printf("4. Xoa sinh vien theo ma\n");
        printf("5. Cap nhat thong tin sinh vien\n");
        printf("6. Sap xep sinh vien theo ho ten (A-Z)\n");
        printf("7. Tim kiem sinh vien theo ma\n");
        printf("0. Thoat\n");
        printf("======================================\n");
        printf("Chon chuc nang: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1:
                printf("\nNhap so luong sinh vien: ");
                scanf("%d", &n);
                getchar();
                for (int i = 0; i < n; i++) {
                    printf("\n--- Sinh vien %d ---\n", i + 1);
                    Nhap1SV(&ds[i]);
                }
                break;

            case 2:
                if (n == 0) printf("\nDanh sach rong!\n");
                else {
                    for (int i = 0; i < n; i++) {
                        HienThi1SV(ds[i]);
                    }
                }
                break;

            case 3:
                printf("\nNhap thong tin sinh vien moi:\n");
                Nhap1SV(&ds[n]);
                n++;
                printf("\n>>> Da them thanh cong!\n");
                break;

            case 4:
                printf("\nNhap ma sinh vien muon xoa: ");
                fgets(maSV, sizeof(maSV), stdin);
                maSV[strcspn(maSV, "\n")] = '\0';
                XoaSV(ds, &n, maSV);
                break;

            case 5:
                printf("\nNhap ma sinh vien muon cap nhat: ");
                fgets(maSV, sizeof(maSV), stdin);
                maSV[strcspn(maSV, "\n")] = '\0';
                CapNhatSV(ds, n, maSV);
                break;

            case 6:
                SapXepTheoTen(ds, n);
                break;

            case 7:
                printf("\nNhap ma sinh vien muon tim: ");
                fgets(maSV, sizeof(maSV), stdin);
                maSV[strcspn(maSV, "\n")] = '\0';
                TimKiemSV(ds, n, maSV);
                break;

            case 8:
                printf("\nThoat chuong trinh...\n");
                break;

            default:
                printf("\nLua chon khong hop le!\n");
        }

    } while (choice != 0);

    return 0;
}

