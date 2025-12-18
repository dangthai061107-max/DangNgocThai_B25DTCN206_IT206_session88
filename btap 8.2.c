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
    for (int i = 0; i < strlen(str); i++) {
        if (!isspace((unsigned char)str[i])) return 0; 
    }
    return 1; 
}

void get_valid_input(char *prompt, char *buffer, int size) {
    do {
        printf("%s", prompt);
        if (fgets(buffer, size, stdin) != NULL) {
            buffer[strcspn(buffer, "\n")] = 0; // Loại bỏ ký tự xuống dòng

            if (is_blank(buffer)) {
                printf("Loi: Khong duoc de trong. Vui long nhap lai!\n");
            } else {
                break; 
            }
        }
    } while (1);
}

// 3. Hàm hiển thị bảng sinh viên (Dùng chung cho cả dữ liệu mẫu và dữ liệu nhập)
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

int main() {
    // --- PHẦN 1: HIỂN THỊ DỮ LIỆU MẪU ---
    struct Student sampleData[3] = {
        {1, "Nguyen Van An", 20, 3.5},
        {2, "Tran Thi Binh", 21, 3.8},
        {3, "Le Van Cuong", 19, 3.2}
    };
    displayTable(sampleData, 3, "DANH SACH SINH VIEN MAU");

    // --- PHẦN 2: NHẬP DỮ LIỆU MỚI TỪ NGƯỜI DÙNG ---
    int n;
    char temp[100];
    struct Student userList[5]; // Mảng tối đa 5 sinh viên

    printf("\n>>> BAT DAU NHAP DU LIEU MOI <<<\n");
    
    // Nhập số lượng có kiểm tra
    do {
        get_valid_input("Nhap so luong sinh vien muon them (1-5): ", temp, sizeof(temp));
        n = atoi(temp); 
        if (n < 1 || n > 5) printf("Loi: So luong phai nam trong khoang 1 den 5!\n");
    } while (n < 1 || n > 5);

    for (int i = 0; i < n; i++) {
        printf("\nNhap sinh vien thu %d:\n", i + 1);
        
        get_valid_input(" - ID: ", temp, sizeof(temp));
        userList[i].id = atoi(temp);

        get_valid_input(" - Ho va Ten: ", userList[i].name, sizeof(userList[i].name));

        get_valid_input(" - Tuoi: ", temp, sizeof(temp));
        userList[i].age = atoi(temp);

        get_valid_input(" - GPA: ", temp, sizeof(temp));
        userList[i].gpa = atof(temp);
    }

    // --- PHẦN 3: HIỂN THỊ KẾT QUẢ NHẬP ---
    displayTable(userList, n, "DANH SACH SINH VIEN DA NHAP");

    printf("\nChuong trinh ket thuc. Cam on ban!\n");
    return 0;
}