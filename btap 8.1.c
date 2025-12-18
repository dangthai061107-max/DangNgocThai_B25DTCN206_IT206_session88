#include <stdio.h>

// 1. Khai báo struct Student
struct Student {
    int id;
    char name[50];
    int age;
    float gpa;
};

int main() {
    // 2. Khởi tạo mảng 3 sinh viên mẫu
    struct Student students[3] = {
        {1, "Nguyen Van An", 20, 3.5},
        {2, "Tran Thi Binh", 21, 3.8},
        {3, "Le Van Cuong", 19, 3.2}
    };

    // 3. In danh sách dưới dạng bảng
    printf("============================================================\n");
    printf("| %-5s | %-20s | %-5s | %-5s |\n", "ID", "Ho va Ten", "Tuoi", "GPA");
    printf("------------------------------------------------------------\n");

    for (int i = 0; i < 3; i++) {
        printf("| %-5d | %-20s | %-5d | %-5.2f |\n", 
               students[i].id, 
               students[i].name, 
               students[i].age, 
               students[i].gpa);
    }

    printf("============================================================\n");

    return 0;
}