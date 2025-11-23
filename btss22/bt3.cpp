#include <stdio.h>
#include <string.h>

struct Date {
    int ngay;
    int thang;
    int nam;
};

struct SinhVien {
    char maSV[20];
    char hoTen[50];
    struct Date ngaySinh;
    char diaChi[100];
    char dienThoai[15];
};

void nhapSinhVien(struct SinhVien *sv) {
    printf("Nhap ma sinh vien: ");
    fflush(stdin);
    fgets(sv->maSV, sizeof(sv->maSV), stdin);
    sv->maSV[strcspn(sv->maSV, "\n")] = '\0';

    printf("Nhap ho ten: ");
    fflush(stdin);
    fgets(sv->hoTen, sizeof(sv->hoTen), stdin);
    sv->hoTen[strcspn(sv->hoTen, "\n")] = '\0';

    printf("Nhap ngay sinh (ngay thang nam): ");
    scanf("%d %d %d", &sv->ngaySinh.ngay, &sv->ngaySinh.thang, &sv->ngaySinh.nam);
    getchar();

    printf("Nhap dia chi: ");
    fflush(stdin);
    fgets(sv->diaChi, sizeof(sv->diaChi), stdin);
    sv->diaChi[strcspn(sv->diaChi, "\n")] = '\0';

    printf("Nhap dien thoai: ");
    fflush(stdin);
    fgets(sv->dienThoai, sizeof(sv->dienThoai), stdin);
    sv->dienThoai[strcspn(sv->dienThoai, "\n")] = '\0';
}

void hienThiSinhVien(struct SinhVien sv) {
    printf("Ma SV: %s\n", sv.maSV);
    printf("Ho ten: %s\n", sv.hoTen);
    printf("Ngay sinh: %02d/%02d/%04d\n", sv.ngaySinh.ngay, sv.ngaySinh.thang, sv.ngaySinh.nam);
    printf("Dia chi: %s\n", sv.diaChi);
    printf("Dien thoai: %s\n", sv.dienThoai);
    printf("-------------------------\n");
}

void themSinhVien(struct SinhVien ds[], int *n) {
    printf("\n--- Nhap thong tin sinh vien moi ---\n");
    nhapSinhVien(&ds[*n]);
    (*n)++;
    printf("Them thanh cong!\n");
}

void xoaSinhVien(struct SinhVien ds[], int *n) {
    char ma[20];
    printf("Nhap ma sinh vien muon xoa: ");
    fflush(stdin);
    fgets(ma, sizeof(ma), stdin);
    ma[strcspn(ma, "\n")] = '\0';

    for (int i = 0; i < *n; i++) {
        if (strcmp(ds[i].maSV, ma) == 0) {
            for (int j = i; j < *n - 1; j++) {
                ds[j] = ds[j + 1];
            }
            (*n)--;
            printf("Xoa thanh cong!\n");
            return;
        }
    }

    printf("Khong tim thay ma sinh vien!\n");
}

void capNhatSinhVien(struct SinhVien ds[], int n) {
    char ma[20];
    printf("Nhap ma sinh vien muon cap nhat: ");
    fflush(stdin);
    fgets(ma, sizeof(ma), stdin);
    ma[strcspn(ma, "\n")] = '\0';

    for (int i = 0; i < n; i++) {
        if (strcmp(ds[i].maSV, ma) == 0) {
            printf("\n--- Cap nhat thong tin ---\n");
            nhapSinhVien(&ds[i]);
            printf("Cap nhat thanh cong!\n");
            return;
        }
    }

    printf("Khong tim thay ma sinh vien!\n");
}

void sapXepTheoTen(struct SinhVien ds[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (strcmp(ds[i].hoTen, ds[j].hoTen) > 0) {
                struct SinhVien temp = ds[i];
                ds[i] = ds[j];
                ds[j] = temp;
            }
        }
    }
    printf("Sap xep thanh cong!\n");
}

void timKiemTheoMa(struct SinhVien ds[], int n) {
    char ma[20];
    printf("Nhap ma sinh vien muon tim: ");
    fflush(stdin);
    fgets(ma, sizeof(ma), stdin);
    ma[strcspn(ma, "\n")] = '\0';

    for (int i = 0; i < n; i++) {
        if (strcmp(ds[i].maSV, ma) == 0) {
            printf("\n--- Tim thay sinh vien ---\n");
            hienThiSinhVien(ds[i]);
            return;
        }
    }

    printf("Khong tim thay ma sinh vien!\n");
}

int main() {
    struct SinhVien ds[100];
    int n = 0;
    int choice;

    do {
        printf("\n========== MENU ==========\n");
        printf("1. Nhap thong tin sinh vien\n");
        printf("2. Hien thi danh sach sinh vien\n");
        printf("3. Them sinh vien vao cuoi danh sach\n");
        printf("4. Xoa sinh vien theo ma\n");
        printf("5. Cap nhat sinh vien theo ma\n");
        printf("6. Sap xep sinh vien theo ho ten (A-Z)\n");
        printf("7. Tim kiem sinh vien theo ma\n");
        printf("8. Thoat\n");
        printf("Chon chuc nang: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1:
                printf("Nhap so luong sinh vien: ");
                scanf("%d", &n);
                getchar();
                for (int i = 0; i < n; i++) {
                    printf("\n--- Sinh vien %d ---\n", i + 1);
                    nhapSinhVien(&ds[i]);
                }
                break;

            case 2:
                if (n == 0) {
                    printf("Danh sach rong!\n");
                } else {
                    for (int i = 0; i < n; i++) {
                        hienThiSinhVien(ds[i]);
                    }
                }
                break;

            case 3:
                themSinhVien(ds, &n);
                break;

            case 4:
                xoaSinhVien(ds, &n);
                break;

            case 5:
                capNhatSinhVien(ds, n);
                break;

            case 6:
                sapXepTheoTen(ds, n);
                break;

            case 7:
                timKiemTheoMa(ds, n);
                break;

            case 8:
                printf("Thoat chuong trinh...\n");
                break;

            default:
                printf("Lua chon khong hop le!\n");
        }

    } while (choice != 8);

    return 0;
}

