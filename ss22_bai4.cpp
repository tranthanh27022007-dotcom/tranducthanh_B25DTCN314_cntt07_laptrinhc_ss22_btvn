#include <stdio.h>
#include <string.h>
#define MAX 100

struct Date {
    int ngay;
    int thang;
    int nam;
};

struct DonHang {
    char maDH[20];
    char tenKH[50];
    struct Date date;
    float tongTien;
    char trangThai[20];  
};

void NhapDonHang(struct DonHang *dh) {
    printf("\nNhap ma don hang: ");
    fflush(stdin);
    fgets(dh->maDH, sizeof(dh->maDH), stdin);
    dh->maDH[strcspn(dh->maDH, "\n")] = '\0';

    printf("Nhap ten khach hang: ");
    fgets(dh->tenKH, sizeof(dh->tenKH), stdin);
    dh->tenKH[strcspn(dh->tenKH, "\n")] = '\0';

    printf("Nhap ngay dat (dd mm yyyy): ");
    scanf("%d %d %d", &dh->date.ngay, &dh->date.thang, &dh->date.nam);
    getchar();

    printf("Nhap tong tien: ");
    scanf("%f", &dh->tongTien);
    getchar();

    printf("Nhap trang thai (Dang xu ly / Da giao / Huy): ");
    fgets(dh->trangThai, sizeof(dh->trangThai), stdin);
    dh->trangThai[strcspn(dh->trangThai, "\n")] = '\0';
}

void HienThi1Don(struct DonHang dh) {
    printf("\n-----------------------------------\n");
    printf("Ma don hang: %s\n", dh.maDH);
    printf("Ten KH: %s\n", dh.tenKH);
    printf("Ngay dat: %02d/%02d/%04d\n", dh.date.ngay, dh.date.thang, dh.date.nam);
    printf("Tong tien: %.2f\n", dh.tongTien);
    printf("Trang thai: %s\n", dh.trangThai);
}

void CapNhatTrangThai(struct DonHang arr[], int n, char maDH[]) {
    for (int i = 0; i < n; i++) {
        if (strcmp(arr[i].maDH, maDH) == 0) {
            printf("\nNhap trang thai moi (Dang xu ly / Da giao / Huy): ");
            fgets(arr[i].trangThai, sizeof(arr[i].trangThai), stdin);
            arr[i].trangThai[strcspn(arr[i].trangThai, "\n")] = '\0';
            printf("\n>>> Cap nhat thanh cong!\n");
            return;
        }
    }
    printf("\n>>> Khong tim thay don hang!\n");
}

void XoaDonHang(struct DonHang arr[], int *n, char maDH[]) {
    int pos = -1;

    for (int i = 0; i < *n; i++) {
        if (strcmp(arr[i].maDH, maDH) == 0) {
            pos = i;
            break;
        }
    }

    if (pos == -1) {
        printf("\n>>> Khong tim thay don hang!\n");
        return;
    }

    for (int i = pos; i < *n - 1; i++) {
        arr[i] = arr[i + 1];
    }
    (*n)--;

    printf("\n>>> Xoa thanh cong!\n");
}

void SapXepTheoTongTien(struct DonHang arr[], int n, int tangDan) {
    struct DonHang temp;
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if ((tangDan && arr[i].tongTien > arr[j].tongTien) ||
                (!tangDan && arr[i].tongTien < arr[j].tongTien)) 
            {
                temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }

    if (tangDan)
        printf("\n>>> Da sap xep tang dan theo tong tien!\n");
    else
        printf("\n>>> Da sap xep giam dan theo tong tien!\n");
}

void TimKiemDonHang(struct DonHang arr[], int n, char maDH[]) {
    for (int i = 0; i < n; i++) {
        if (strcmp(arr[i].maDH, maDH) == 0) {
            printf("\n>>> Don hang tim thay:\n");
            HienThi1Don(arr[i]);
            return;
        }
    }
    printf("\n>>> Khong tim thay don hang!\n");
}

int main() {
    struct DonHang ds[MAX];
    int n = 0;
    int choice;
    char maDH[20];

    do {
        printf("\n================ MENU ================\n");
        printf("1. Nhap thong tin don hang\n");
        printf("2. Hien thi tat ca don hang\n");
        printf("3. Cap nhat trang thai don hang\n");
        printf("4. Xoa don hang theo ma\n");
        printf("5. Sap xep don hang theo tong tien\n");
        printf("6. Tim kiem don hang theo ma\n");
        printf("0. Thoat\n");
        printf("======================================\n");
        printf("Chon chuc nang: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {

            case 1:
                printf("\nNhap don hang moi:\n");
                NhapDonHang(&ds[n]);
                n++;
                printf("\n>>> Them thanh cong!\n");
                break;

            case 2:
                if (n == 0) printf("\nDanh sach don hang rong!\n");
                else {
                    for (int i = 0; i < n; i++) {
                        HienThi1Don(ds[i]);
                    }
                }
                break;

            case 3:
                printf("\nNhap ma don hang can cap nhat: ");
                fgets(maDH, sizeof(maDH), stdin);
                maDH[strcspn(maDH, "\n")] = '\0';
                CapNhatTrangThai(ds, n, maDH);
                break;

            case 4:
                printf("\nNhap ma don hang can xoa: ");
                fgets(maDH, sizeof(maDH), stdin);
                maDH[strcspn(maDH, "\n")] = '\0';
                XoaDonHang(ds, &n, maDH);
                break;

            case 5: {
                int opt;
                printf("\n1. Sap xep tang dan");
                printf("\n2. Sap xep giam dan");
                printf("\nChon: ");
                scanf("%d", &opt);
                SapXepTheoTongTien(ds, n, opt == 1);
                break;
            }

            case 6:
                printf("\nNhap ma don hang can tim: ");
                fgets(maDH, sizeof(maDH), stdin);
                maDH[strcspn(maDH, "\n")] = '\0';
                TimKiemDonHang(ds, n, maDH);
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

