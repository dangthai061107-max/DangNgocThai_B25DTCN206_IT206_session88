#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

// ==========================================================
// 1. ĐỊNH NGHĨA CẤU TRÚC VÀ CÁC HÀM CƠ BẢN (KHÔNG SỬA)
// ==========================================================

struct Student {
    int id;
    char name[50];
    int age;
    float gpa;
};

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

// Hàm tìm kiếm sinh viên dựa trên mã ID
struct Student* findStudentById(struct Student arr[], int n, int searchId) {
    for (int i = 0; i < n; i++) {
        if (arr[i].id == searchId) return &arr[i]; 
    }
    return NULL; 
}

// Hàm tính GPA trung bình của danh sách
float calculateAverageGPA(struct Student arr[], int n) {
    if (n <= 0) return 0.0f;
    float sum = 0;
    for (int i = 0; i < n; i++) sum += arr[i].gpa;
    return sum / n;
}

// Hàm sắp xếp Selection Sort
void sortByGPA(struct Student arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int max_idx = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j].gpa > arr[max_idx].gpa) {
                max_idx = j;
            }
        }
        struct Student temp = arr[i];
        arr[i] = arr[max_idx];
        arr[max_idx] = temp;
    }
}

// ==========================================================
// 2. XỬ LÝ FILE (LƯU VÀ ĐỌC NHIỀU FILE)
// ==========================================================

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

// ==========================================================
// 3. PHẦN BỔ SUNG: SINH DỮ LIỆU GIẢ VÀ ĐIỀU KHIỂN CHÍNH
// ==========================================================

/**
 * Bước 1: Sinh dữ liệu mẫu cho 3 lớp học khác nhau
 * Mỗi lớp sẽ được lưu vào một file riêng biệt (.txt)
 */
void generateMockData() {
    struct Student classA[3] = {{101, "Nguyen Van An", 19, 3.2}, {102, "Tran Thi Binh", 20, 3.9}, {103, "Le Van Cuong", 19, 2.5}};
    struct Student classB[2] = {{201, "Hoang Duc Dung", 21, 3.7}, {202, "Pham Minh Em", 20, 3.1}};
    struct Student classC[4] = {{301, "Vu Thi Hoa", 18, 4.0}, {302, "Do Hoang Long", 19, 2.8}, {303, "Bui Van Nam", 22, 3.4}, {304, "Ngo Thi Yen", 20, 3.6}};

    saveToFile(classA, 3, "classA.txt");
    saveToFile(classB, 2, "classB.txt");
    saveToFile(classC, 4, "classC.txt");
    printf("[He thong] Da khoi tao du lieu mau: classA.txt, classB.txt, classC.txt\n");
}

int main() {
    generateMockData();

    struct Student currentList[100]; 
    char fileName[100];
    char tempInput[100];
    int studentCount = 0;
    int choice;

    do {
        printf("\n========== HE THONG QUAN LY LOP HOC MULTI-FILE ==========\n");
        printf("1. Mo file lop hoc (Nhap ten file)\n");
        printf("2. Tinh GPA trung binh cua lop dang mo\n");
        printf("3. Tim kiem sinh vien theo ID trong lop\n");
        printf("4. Thoat\n");
        get_valid_input("Lua chon cua ban: ", tempInput, sizeof(tempInput));
        choice = atoi(tempInput);

        switch (choice) {
            case 1:
                // Bước 2: Nhập tên file từ người dùng
                printf("Nhap ten file muon mo (vd: classA.txt, classB.txt, classC.txt): ");
                if (fgets(fileName, sizeof(fileName), stdin) != NULL) {
                    fileName[strcspn(fileName, "\n")] = 0; 
                }

                // Bước 3: Đọc dữ liệu từ file được chỉ định
                studentCount = loadFromFile(currentList, fileName);

                if (studentCount > 0) {
                    printf("\n[Thanh cong] Da tai %d sinh vien tu file %s.\n", studentCount, fileName);
                    // Bước 4: Sắp xếp tự động sau khi đọc file
                    sortByGPA(currentList, studentCount);
                    displayTable(currentList, studentCount, "DANH SACH LOP (DA SAP XEP GPA)");
                } else {
                    printf("[Loi] Khong the doc file '%s'. Vui long kiem tra lai!\n", fileName);
                }
                break;

            case 2:
                if (studentCount > 0) {
                    printf("\nGPA Trung binh cua lop hien tai: %.2f\n", calculateAverageGPA(currentList, studentCount));
                } else {
                    printf("\n[!] Chua co du lieu lop hoc. Vui long chon chuc nang 1 truoc.\n");
                }
                break;

            case 3:
                if (studentCount > 0) {
                    get_valid_input("Nhap ID can tim: ", tempInput, sizeof(tempInput));
                    int sid = atoi(tempInput);
                    struct Student *s = findStudentById(currentList, studentCount, sid);
                    if (s) {
                        printf("\n[Tim thay] SV: %s | Tuoi: %d | GPA: %.2f\n", s->name, s->age, s->gpa);
                    } else {
                        printf("\n[!] Khong tim thay sinh vien co ID %d trong lop nay.\n", sid);
                    }
                } else {
                    printf("\n[!] Chua co du lieu lop hoc.\n");
                }
                break;

            case 4:
                printf("\nChuong trinh ket thuc. Tam biet!\n");
                break;

            default:
                printf("\nLua chon khong hop le!\n");
        }
    } while (choice != 4);

    return 0;
}