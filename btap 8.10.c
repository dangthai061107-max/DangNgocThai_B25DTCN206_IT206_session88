#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

// ==========================================================
// 1. CẤU TRÚC DỮ LIỆU (GIỮ NGUYÊN)
// ==========================================================
struct Student {
    int id;
    char name[50];
    int age;
    float gpa;
};

// ==========================================================
// 2. CÁC HÀM HỖ TRỢ VÀ LOGIC CŨ (GIỮ NGUYÊN - KHÔNG SỬA)
// ==========================================================

int is_blank(char *str) {
    if (strlen(str) == 0) return 1; 
    for (int i = 0; i < (int)strlen(str); i++) {
        if (!isspace((unsigned char)str[i])) return 0; 
    }
    return 1; 
}

void get_valid_input(char *prompt, char *buffer, int size) {
    do {
        printf("%s", prompt);
        if (fgets(buffer, size, stdin) != NULL) {
            buffer[strcspn(buffer, "\n")] = 0; 
            if (is_blank(buffer)) {
                printf("Loi: Khong duoc de trong. Vui long nhap lai!\n");
            } else {
                break; 
            }
        }
    } while (1);
}

void displayTable(struct Student arr[], int n, char* title) {
    if (n <= 0) {
        printf("\n[Thong bao] Danh sach dang trong!\n");
        return;
    }
    printf("\n--- %s ---\n", title);
    printf("============================================================\n");
    printf("| %-5s | %-20s | %-5s | %-5s |\n", "ID", "Ho va Ten", "Tuoi", "GPA");
    printf("------------------------------------------------------------\n");
    for (int i = 0; i < n; i++) {
        printf("| %-5d | %-20s | %-5d | %-5.2f |\n", 
                arr[i].id, arr[i].name, arr[i].age, arr[i].gpa);
    }
    printf("============================================================\n");
}

void saveToFile(struct Student arr[], int n, char* filename) {
    FILE *f = fopen(filename, "w"); 
    if (f == NULL) {
        printf("Loi: Khong the mo file %s!\n", filename);
        return;
    }
    fprintf(f, "%-5s | %-20s | %-5s | %-5s\n", "ID", "Ho va Ten", "Tuoi", "GPA");
    fprintf(f, "------------------------------------------------------------\n");
    for (int i = 0; i < n; i++) {
        fprintf(f, "%-5d | %-20s | %-5d | %-5.2f\n", 
                arr[i].id, arr[i].name, arr[i].age, arr[i].gpa);
    }
    fclose(f); 
    printf("\n[Thong bao] Da luu %d sinh vien vao file '%s'!\n", n, filename);
}

int loadFromFile(struct Student arr[], char* filename) {
    FILE *f = fopen(filename, "r");
    if (f == NULL) return 0;
    char buffer[256];
    fgets(buffer, sizeof(buffer), f); 
    fgets(buffer, sizeof(buffer), f); 
    int count = 0;
    while (fscanf(f, " %d | %[^|] | %d | %f", 
           &arr[count].id, arr[count].name, &arr[count].age, &arr[count].gpa) == 4) {
        char *p = arr[count].name + strlen(arr[count].name) - 1;
        while(p >= arr[count].name && isspace((unsigned char)*p)) {
            *p = '\0';
            p--;
        }
        count++;
    }
    fclose(f);
    return count;
}

void sortByGPA(struct Student arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int max_idx = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j].gpa > arr[max_idx].gpa) max_idx = j;
        }
        struct Student temp = arr[i];
        arr[i] = arr[max_idx];
        arr[max_idx] = temp;
    }
    printf("\n[Thong bao] Da sap xep danh sach theo GPA giam dan!\n");
}

struct Student* findStudentById(struct Student arr[], int n, int searchId) {
    for (int i = 0; i < n; i++) {
        if (arr[i].id == searchId) return &arr[i]; 
    }
    return NULL; 
}

// ==========================================================
// 3. CÁC CHỨC NĂNG MỚI (BỔ SUNG)
// ==========================================================

/**
 * Ham sinh 10 sinh vien gia lap de kiem thu nhanh
 */
int generateMockData(struct Student arr[]) {
    struct Student mock[10] = {
        {1, "Nguyen Van An", 20, 3.5}, {2, "Tran Thi Binh", 21, 3.8},
        {3, "Le Van Cuong", 19, 3.2}, {4, "Pham Duc Duy", 20, 3.9},
        {5, "Hoang Thu Ha", 22, 3.1}, {6, "Vu Minh Khoi", 18, 4.0},
        {7, "Dao Tuyet Lan", 20, 2.8}, {8, "Do Hung Manh", 21, 3.4},
        {9, "Bui Kim Ngan", 19, 3.7}, {10, "Ngo Quoc Tu", 20, 2.5}
    };
    for(int i = 0; i < 10; i++) arr[i] = mock[i];
    printf("\n[He thong] Da nap 10 sinh vien gia lap!\n");
    return 10;
}

/**
 * Ham xoa sinh vien theo ID
 */
int deleteStudent(struct Student arr[], int n, int id) {
    int found = -1;
    for (int i = 0; i < n; i++) {
        if (arr[i].id == id) { found = i; break; }
    }
    if (found != -1) {
        for (int i = found; i < n - 1; i++) arr[i] = arr[i+1];
        printf("\n[Thong bao] Da xoa sinh vien ID %d!\n", id);
        return n - 1;
    }
    printf("\n[Loi] Khong tim thay ID %d de xoa!\n", id);
    return n;
}

// ==========================================================
// 4. LUỒNG CHƯƠNG TRÌNH CHÍNH (MENU)
// ==========================================================

int main() {
    struct Student list[100];
    int count = 0;
    int choice;
    char buf[100], filename[100];

    // Khoi tao du lieu mau de test ngay
    count = generateMockData(list);

    do {
        printf("\n===== Student Manager =====\n");
        printf("1. Nhap sinh vien (Lam moi)\n");
        printf("2. In danh sach\n");
        printf("3. Ghi file\n");
        printf("4. Doc file\n");
        printf("5. Tim kiem\n");
        printf("6. Sap xep\n");
        printf("7. Them sinh vien\n");
        printf("8. Xoa sinh vien\n");
        printf("0. Thoat\n");
        printf("===========================\n");
        get_valid_input("Chon chuc nang: ", buf, sizeof(buf));
        choice = atoi(buf);

        switch (choice) {
            case 1: // Nhap moi hoan toan
                get_valid_input("Nhap so luong sinh vien: ", buf, sizeof(buf));
                count = atoi(buf);
                for(int i=0; i<count; i++) {
                    printf("SV %d - ID: ", i+1); get_valid_input("", buf, sizeof(buf)); list[i].id = atoi(buf);
                    printf("SV %d - Ten: ", i+1); get_valid_input("", list[i].name, 50);
                    printf("SV %d - Tuoi: ", i+1); get_valid_input("", buf, sizeof(buf)); list[i].age = atoi(buf);
                    printf("SV %d - GPA: ", i+1); get_valid_input("", buf, sizeof(buf)); list[i].gpa = atof(buf);
                }
                break;
            case 2: // In danh sach
                displayTable(list, count, "DANH SACH SINH VIEN HIEN TAI");
                break;
            case 3: // Ghi file
                get_valid_input("Nhap ten file de luu (vd: data.txt): ", filename, 100);
                saveToFile(list, count, filename);
                break;
            case 4: // Doc file
                get_valid_input("Nhap ten file de doc: ", filename, 100);
                count = loadFromFile(list, filename);
                if (count > 0) printf("[Thanh cong] Da doc %d sinh vien.\n", count);
                else printf("[Loi] File trong hoac khong ton tai.\n");
                break;
            case 5: // Tim kiem
                get_valid_input("Nhap ID can tim: ", buf, sizeof(buf));
                struct Student *s = findStudentById(list, count, atoi(buf));
                if(s) printf("Ket qua: %s, %d tuoi, GPA: %.2f\n", s->name, s->age, s->gpa);
                else printf("Khong tim thay!\n");
                break;
            case 6: // Sap xep
                sortByGPA(list, count);
                displayTable(list, count, "DANH SACH SAU KHI SAP XEP");
                break;
            case 7: // Them 1 sinh vien vao danh sach hien tai
                printf("Nhap ID: "); get_valid_input("", buf, sizeof(buf)); list[count].id = atoi(buf);
                printf("Nhap Ten: "); get_valid_input("", list[count].name, 50);
                printf("Nhap Tuoi: "); get_valid_input("", buf, sizeof(buf)); list[count].age = atoi(buf);
                printf("Nhap GPA: "); get_valid_input("", buf, sizeof(buf)); list[count].gpa = atof(buf);
                count++;
                printf("[Thanh cong] Da them sinh vien.\n");
                break;
            case 8: // Xoa sinh vien
                get_valid_input("Nhap ID can xoa: ", buf, sizeof(buf));
                count = deleteStudent(list, count, atoi(buf));
                break;
            case 0:
                printf("Tam biet!\n");
                break;
            default:
                printf("Lua chon sai, vui long nhap lai!\n");
        }
    } while (choice != 0);

    return 0;
}