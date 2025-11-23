#include <stdio.h>
#include <string.h>

struct Contact {
    char name[50];
    char phoneNumber[15];
    char email[50];
};

void addContact(struct Contact contacts[], int *n) {
    printf("Nhap ten: ");
    fflush(stdin);
    fgets(contacts[*n].name, sizeof(contacts[*n].name), stdin);
    contacts[*n].name[strcspn(contacts[*n].name, "\n")] = '\0';

    printf("Nhap so dien thoai: ");
    fflush(stdin);
    fgets(contacts[*n].phoneNumber, sizeof(contacts[*n].phoneNumber), stdin);
    contacts[*n].phoneNumber[strcspn(contacts[*n].phoneNumber, "\n")] = '\0';

    printf("Nhap email: ");
    fflush(stdin);
    fgets(contacts[*n].email, sizeof(contacts[*n].email), stdin);
    contacts[*n].email[strcspn(contacts[*n].email, "\n")] = '\0';

    (*n)++;
    printf("Them lien he thanh cong!\n");
}

void displayContacts(struct Contact contacts[], int n) {
    if (n == 0) {
        printf("Danh ba rong!\n");
        return;
    }
    printf("\n--- Danh sach lien he ---\n");
    for (int i = 0; i < n; i++) {
        printf("%d. Ten: %s\n", i + 1, contacts[i].name);
        printf("   SDT: %s\n", contacts[i].phoneNumber);
        printf("   Email: %s\n", contacts[i].email);
    }
}

void searchByName(struct Contact contacts[], int n) {
    char name[50];
    printf("Nhap ten muon tim: ");
    fflush(stdin);
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = '\0';

    for (int i = 0; i < n; i++) {
        if (strcmp(contacts[i].name, name) == 0) {
            printf("\nTim thay lien he:\n");
            printf("Ten: %s\n", contacts[i].name);
            printf("SDT: %s\n", contacts[i].phoneNumber);
            printf("Email: %s\n", contacts[i].email);
            return;
        }
    }

    printf("Khong tim thay ten!\n");
}

void deleteByName(struct Contact contacts[], int *n) {
    char name[50];
    printf("Nhap ten muon xoa: ");
    fflush(stdin);
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = '\0';

    for (int i = 0; i < *n; i++) {
        if (strcmp(contacts[i].name, name) == 0) {

            // d?n ph?n t?
            for (int j = i; j < *n - 1; j++) {
                contacts[j] = contacts[j + 1];
            }

            (*n)--;
            printf("Xoa thanh cong!\n");
            return;
        }
    }

    printf("Khong tim thay ten de xoa!\n");
}

int main() {
    struct Contact contacts[100];
    int n = 0;
    int choice;

    do {
        printf("\n===== MENU =====\n");
        printf("1. Them lien he\n");
        printf("2. Hien thi tat ca lien he\n");
        printf("3. Tim kiem theo ten\n");
        printf("4. Xoa lien he theo ten\n");
        printf("5. Thoat\n");
        printf("Chon: ");
        scanf("%d", &choice);
        getchar(); // lo?i b? newline

        switch (choice) {
            case 1:
                addContact(contacts, &n);
                break;
            case 2:
                displayContacts(contacts, n);
                break;
            case 3:
                searchByName(contacts, n);
                break;
            case 4:
                deleteByName(contacts, &n);
                break;
            case 5:
                printf("Thoat chuong trinh...\n");
                break;
            default:
                printf("Lua chon khong hop le!\n");
        }
    } while (choice != 5);

    return 0;
}

