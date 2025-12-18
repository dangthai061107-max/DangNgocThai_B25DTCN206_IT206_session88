#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

// 1. Định nghĩa cấu trúc Sinh viên
struct Student {
    int id;
    char name[50];
    int age;
    float gpa;
};

// 2. Các hàm bổ trợ kiểm tra dữ liệu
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

// 3. Hàm hiển thị bảng sinh viên
void displayTable(struct Student arr[], int n, char* title) {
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

// 4. Hàm lưu danh sách vào file txt
void saveToFile(struct Student arr[], int n, char* filename) {
    FILE *f = fopen(filename, "w"); 
    if (f == NULL) {
        printf("Loi: Khong the tao hoac mo file %s de ghi!\n", filename);
        return;
    }
    fprintf(f, "%-5s | %-20s | %-5s | %-5s\n", "ID", "Ho va Ten", "Tuoi", "GPA");
    fprintf(f, "------------------------------------------------------------\n");
    for (int i = 0; i < n; i++) {
        fprintf(f, "%-5d | %-20s | %-5d | %-5.2f\n", 
                arr[i].id, arr[i].name, arr[i].age, arr[i].gpa);
    }
    fclose(f); 
    printf("\n[Thong bao] Da luu thanh cong %d sinh vien vao file '%s'!\n", n, filename);
}

// 5. Hàm đọc dữ liệu từ file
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

// 6. Hàm tìm kiếm sinh viên dựa trên mã ID
struct Student* findStudentById(struct Student arr[], int n, int searchId) {
    if (searchId < 0) return NULL;
    for (int i = 0; i < n; i++) {
        if (arr[i].id == searchId) return &arr[i]; 
    }
    return NULL; 
}

// 7. Hàm tính GPA trung bình
float calculateAverageGPA(struct Student arr[], int n) {
    if (n <= 0) return 0.0f;
    float sum = 0;
    for (int i = 0; i < n; i++) sum += arr[i].gpa;
    return sum / n;
}

// --- HÀM MỚI BỔ SUNG: SẮP XẾP THEO GPA (SELECTION SORT) ---
/**
 * @brief Sap xep danh sach sinh vien theo GPA giam dan.
 */
void sortByGPA(struct Student arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int max_idx = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j].gpa > arr[max_idx].gpa) {
                max_idx = j;
            }
        }
        // Hoan doi vi tri
        struct Student temp = arr[i];
        arr[i] = arr[max_idx];
        arr[max_idx] = temp;
    }
}

int main() {
    // --- PHẦN 1: DỮ LIỆU MẪU ---
    struct Student sampleData[3] = {
        {1, "Nguyen Van An", 20, 3.5},
        {2, "Tran Thi Binh", 21, 3.8},
        {3, "Le Van Cuong", 19, 3.2}
    };
    displayTable(sampleData, 3, "DANH SACH SINH VIEN MAU");

    // --- PHẦN 2: NHẬP DỮ LIỆU MỚI ---
    int n;
    char tempInput[100];
    struct Student userList[5]; 

    printf("\n>>> BAT DAU NHAP DU LIEU MOI <<<\n");
    do {
        get_valid_input("Nhap so luong sinh vien muon them (1-5): ", tempInput, sizeof(tempInput));
        n = atoi(tempInput); 
        if (n < 1 || n > 5) printf("Loi: So luong phai tu 1 den 5!\n");
    } while (n < 1 || n > 5);

    for (int i = 0; i < n; i++) {
        printf("\nNhap sinh vien thu %d:\n", i + 1);
        get_valid_input(" - ID: ", tempInput, sizeof(tempInput));
        userList[i].id = atoi(tempInput);
        get_valid_input(" - Ho va Ten: ", userList[i].name, sizeof(userList[i].name));
        get_valid_input(" - Tuoi: ", tempInput, sizeof(tempInput));
        userList[i].age = atoi(tempInput);
        get_valid_input(" - GPA: ", tempInput, sizeof(tempInput));
        userList[i].gpa = (float)atof(tempInput);
    }

    // --- PHẦN 3: SẮP XẾP VÀ HIỂN THỊ ---
    sortByGPA(userList, n);
    displayTable(userList, n, "DANH SACH SAU KHI SAP XEP GPA GIAM DAN");
    saveToFile(userList, n, "students.txt");

    // --- PHẦN 4: SINH TEST CASE KIỂM THỬ ---
    printf("\n>>> CHAY CAC TEST CASE KIEM THU TU DONG <<<\n");

    // Test Case 1: GPA bang nhau
    struct Student testEqualGPA[3] = {
        {1, "Sinh Vien A", 20, 3.50},
        {2, "Sinh Vien B", 20, 3.50},
        {3, "Sinh Vien C", 20, 3.50}
    };
    sortByGPA(testEqualGPA, 3);
    displayTable(testEqualGPA, 3, "TEST 1: GPA BANG NHAU (3.50)");

    // Test Case 2: GPA da tang dan san (Kiem tra dao nguoc)
    struct Student testAscending[3] = {
        {1, "Yeu", 20, 2.0},
        {2, "Trung Binh", 20, 3.0},
        {3, "Gioi", 20, 4.0}
    };
    sortByGPA(testAscending, 3);
    displayTable(testAscending, 3, "TEST 2: GPA TANG DAN SAN -> PHAI DAO NGUOC");

    // Test Case 3: GPA Ngau nhien
    struct Student testRandom[5] = {
        {1, "An", 20, 2.5},
        {2, "Binh", 20, 3.9},
        {3, "Chi", 20, 1.8},
        {4, "Dung", 20, 3.2},
        {5, "Em", 20, 4.0}
    };
    sortByGPA(testRandom, 5);
    displayTable(testRandom, 5, "TEST 3: GPA NGAU NHIEN");

    printf("\nChuong trinh ket thuc. Cam on ban!\n");
    return 0;
}