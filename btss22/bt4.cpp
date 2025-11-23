#include <stdio.h>
#include <string.h>

struct Date {
    int ngay;
    int thang;
    int nam;
};

struct DonHang {
    char maDH[20];
    char tenKH[50];
    struct Date ngayDat;
    double tongTien;
    char trangThai[30];
};

void nhapDonHang(struct DonHang *dh) {
    printf("Nhap ma don hang: ");
    fflush(stdin);
    fgets(dh->maDH, sizeof(dh->maDH), stdin);
    dh->maDH[strcspn(dh->maDH, "\n")] = '\0';

    printf("Nhap ten khach hang: ");
    fflush(stdin);
    fgets(dh->tenKH, sizeof(dh->tenKH), stdin);
    dh->tenKH[strcspn(dh->tenKH, "\n")] = '\0';

    printf("Nhap ngay dat (ngay thang nam): ");
    scanf("%d %d %d", &dh->ngayDat.ngay, &dh->ngayDat.thang, &dh->ngayDat.nam);
    getchar();

    printf("Nhap tong tien: ");
    scanf("%lf", &dh->tongTien);
    getchar();

    printf("Nhap trang thai (Dang xu ly / Da giao / Huy): ");
    fflush(stdin);
    fgets(dh->trangThai, sizeof(dh->trangThai), stdin);
    dh->trangThai[strcspn(dh->trangThai, "\n")] = '\0';
}

void hienThiDonHang(struct DonHang dh) {
    printf("Ma don hang: %s\n", dh.maDH);
    printf("Ten khach hang: %s\n", dh.tenKH);
    printf("Ngay dat: %02d/%02d/%04d\n", dh.ngayDat.ngay, dh.ngayDat.thang, dh.ngayDat.nam);
    printf("Tong tien: %.2lf\n", dh.tongTien);
    printf("Trang thai: %s\n", dh.trangThai);
    printf("-----------------------------\n");
}

void capNhatTrangThai(struct DonHang ds[], int n) {
    char ma[20];
    printf("Nhap ma don hang muon cap nhat: ");
    fflush(stdin);
    fgets(ma, sizeof(ma), stdin);
    ma[strcspn(ma, "\n")] = '\0';

    for (int i = 0; i < n; i++) {
        if (strcmp(ds[i].maDH, ma) == 0) {
            printf("Nhap trang thai moi (Dang xu ly / Da giao / Huy): ");
            fflush(stdin);
            fgets(ds[i].trangThai, sizeof(ds[i].trangThai), stdin);
            ds[i].trangThai[strcspn(ds[i].trangThai, "\n")] = '\0';

            printf("Cap nhat thanh cong!\n");
            return;
        }
    }

    printf("Khong tim thay ma don hang!\n");
}

void xoaDonHang(struct DonHang ds[], int *n) {
    char ma[20];
    printf("Nhap ma don hang muon xoa: ");
    fflush(stdin);
    fgets(ma, sizeof(ma), stdin);
    ma[strcspn(ma, "\n")] = '\0';

    for (int i = 0; i < *n; i++) {
        if (strcmp(ds[i].maDH, ma) == 0) {
            for (int j = i; j < *n - 1; j++) {
                ds[j] = ds[j + 1];
            }
            (*n)--;
            printf("Xoa thanh cong!\n");
            return;
        }
    }

    printf("Khong tim thay ma don hang!\n");
}

void sapXepTheoTongTien(struct DonHang ds[], int n, int tangDan) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if ((tangDan && ds[i].tongTien > ds[j].tongTien) ||
               (!tangDan && ds[i].tongTien < ds[j].tongTien)) {
                struct DonHang temp = ds[i];
                ds[i] = ds[j];
                ds[j] = temp;
            }
        }
    }
    printf("Sap xep thanh cong!\n");
}

void timKiemDonHang(struct DonHang ds[], int n) {
    char ma[20];
    printf("Nhap ma don hang muon tim: ");
    fflush(stdin);
    fgets(ma, sizeof(ma), stdin);
    ma[strcspn(ma, "\n")] = '\0';

    for (int i = 0; i < n; i++) {
        if (strcmp(ds[i].maDH, ma) == 0) {
            printf("\n--- Thong tin don hang ---\n");
            hienThiDonHang(ds[i]);
            return;
        }
    }

    printf("Khong tim thay don hang!\n");
}

int main() {
    struct DonHang ds[100];
    int n = 0;
    int choice;

    do {
        printf("\n=========== MENU ===========\n");
        printf("1. Nhap thong tin don hang\n");
        printf("2. Hien thi danh sach don hang\n");
        printf("3. Cap nhat trang thai don hang\n");
        printf("4. Xoa don hang theo ma\n");
        printf("5. Sap xep don hang theo tong tien\n");
        printf("6. Tim kiem don hang theo ma\n");
        printf("7. Thoat\n");
        printf("Chon chuc nang: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1:
                nhapDonHang(&ds[n]);
                n++;
                break;

            case 2:
                if (n == 0)
                    printf("Danh sach trong!\n");
                else
                    for (int i = 0; i < n; i++)
                        hienThiDonHang(ds[i]);
                break;

            case 3:
                capNhatTrangThai(ds, n);
                break;

            case 4:
                xoaDonHang(ds, &n);
                break;

            case 5: {
                int opt;
                printf("1. Tang dan\n2. Giam dan\nChon: ");
                scanf("%d", &opt);
                getchar();
                sapXepTheoTongTien(ds, n, opt == 1);
                break;
            }

            case 6:
                timKiemDonHang(ds, n);
                break;

            case 7:
                printf("Thoat chuong trinh...\n");
                break;

            default:
                printf("Lua chon khong hop le!\n");
        }

    } while (choice != 7);

    return 0;
}

