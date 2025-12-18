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

// 4. HÀM MỚI: Lưu danh sách vào file txt
void saveToFile(struct Student arr[], int n, char* filename) {
    FILE *f = fopen(filename, "w"); // Mở file ở chế độ ghi (write)
    
    if (f == NULL) {
        printf("Loi: Khong the tao hoac mo file %s de ghi!\n", filename);
        return;
    }

    // Ghi tiêu đề cột vào file cho dễ đọc (Tùy chọn)
    fprintf(f, "%-5s | %-20s | %-5s | %-5s\n", "ID", "Ho va Ten", "Tuoi", "GPA");
    fprintf(f, "------------------------------------------------------------\n");

    for (int i = 0; i < n; i++) {
        fprintf(f, "%-5d | %-20s | %-5d | %-5.2f\n", 
                arr[i].id, arr[i].name, arr[i].age, arr[i].gpa);
    }

    fclose(f); // Đóng file sau khi ghi xong
    printf("\n[Thong bao] Da luu thanh cong %d sinh vien vao file '%s'!\n", n, filename);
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
    char temp[100];
    struct Student userList[5]; 

    printf("\n>>> BAT DAU NHAP DU LIEU MOI <<<\n");
    
    do {
        get_valid_input("Nhap so luong sinh vien muon them (1-5): ", temp, sizeof(temp));
        n = atoi(temp); 
        if (n < 1 || n > 5) printf("Loi: So luong phai tu 1 den 5!\n");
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

    // --- PHẦN 3: HIỂN THỊ VÀ LƯU FILE ---
    displayTable(userList, n, "DANH SACH SINH VIEN DA NHAP");
    
    // Gọi hàm lưu file ở đây
    saveToFile(userList, n, "students.txt");

    printf("\nChuong trinh ket thuc. Cam on ban!\n");
    return 0;
}