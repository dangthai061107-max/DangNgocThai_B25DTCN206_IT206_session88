#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

// ==========================================================
// 1. GIỮ NGUYÊN CẤU TRÚC VÀ CÁC HÀM CŨ (KHÔNG THAY ĐỔI)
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

int loadFromFile(struct Student arr[], char* filename) {
    FILE *f = fopen(filename, "r");
    if (f == NULL) return 0;
    char buffer[256];
    fgets(buffer, sizeof(buffer), f); // Bỏ qua dòng tiêu đề 1
    fgets(buffer, sizeof(buffer), f); // Bỏ qua dòng gạch ngang
    int count = 0;
    while (fscanf(f, " %d | %[^|] | %d | %f", 
           &arr[count].id, arr[count].name, &arr[count].age, &arr[count].gpa) == 4) {
        // Xóa khoảng trắng thừa ở cuối tên do fscanf để lại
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
// 2. PHẦN BỔ SUNG: XỬ LÝ NHIỀU LỚP HỌC (FILE RIÊNG)
// ==========================================================

/**
 * Bước 1: Hàm sinh dữ liệu mẫu cho 3 file lớp học khác nhau.
 * Việc này giúp người dùng có sẵn file để test mà không cần nhập tay ban đầu.
 */
void generateMockData() {
    struct Student classA[3] = {
        {101, "Nguyen Van A", 19, 3.2},
        {102, "Tran Thi B", 20, 3.9},
        {103, "Le Van C", 19, 2.5}
    };
    struct Student classB[2] = {
        {201, "Hoang Duc D", 21, 3.7},
        {202, "Pham Minh E", 20, 3.1}
    };
    struct Student classC[4] = {
        {301, "Vu Thi F", 18, 4.0},
        {302, "Do Hoang G", 19, 2.8},
        {303, "Bui Van H", 22, 3.4},
        {304, "Ngo Thi I", 20, 3.6}
    };

    saveToFile(classA, 3, "classA.txt");
    saveToFile(classB, 2, "classB.txt");
    saveToFile(classC, 4, "classC.txt");
    printf("--- Da khoi tao du lieu mau cho classA.txt, classB.txt, classC.txt ---\n\n");
}

int main() {
    // Tự động tạo dữ liệu giả lập cho 3 lớp khi chạy chương trình
    generateMockData();

    struct Student currentList[100]; // Mảng chứa dữ liệu lớp hiện tại
    char fileName[100];
    int studentCount = 0;
    int choice;

    do {
        printf("\n========== MENU QUAN LY NHIEU LOP HOC ==========\n");
        printf("1. Doc du lieu tu file lop hoc (vd: classA.txt)\n");
        printf("2. Thoat\n");
        printf("Chon chuc nang: ");
        
        char temp[10];
        fgets(temp, sizeof(temp), stdin);
        choice = atoi(temp);

        if (choice == 1) {
            /**
             * Bước 2: Nhập tên file từ người dùng.
             * Cursor AI: Cho phép xử lý linh hoạt bất kỳ tên file nào được nhập vào.
             */
            printf("Nhap ten file muon mo (vd: classA.txt, classB.txt, classC.txt): ");
            if (fgets(fileName, sizeof(fileName), stdin) != NULL) {
                fileName[strcspn(fileName, "\n")] = 0; // Xóa ký tự xuống dòng
            }

            /**
             * Bước 3: Đọc dữ liệu từ file đã nhập.
             * Hàm loadFromFile sẽ trả về số lượng sinh viên nếu đọc thành công.
             */
            studentCount = loadFromFile(currentList, fileName);

            if (studentCount > 0) {
                printf("\n[Thanh cong] Da tim thay %d sinh vien trong file %s.\n", studentCount, fileName);
                
                // Bước 4: Sắp xếp theo GPA như yêu cầu cũ trước khi hiển thị
                sortByGPA(currentList, studentCount);
                
                // Bước 5: Hiển thị bảng dữ liệu của lớp đó
                char title[150];
                sprintf(title, "DANH SACH SINH VIEN LOP: %s (Da sap xep GPA)", fileName);
                displayTable(currentList, studentCount, title);
            } else {
                /**
                 * Bước 6: Xử lý lỗi nếu không tìm thấy file hoặc file rỗng.
                 */
                printf("[Loi] Khong the doc file '%s'. Vui long kiem tra lai ten file!\n", fileName);
            }
        }
    } while (choice != 2);

    printf("\nChuong trinh ket thuc. Cam on ban!\n");
    return 0;
}