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

// 3. Hàm hiển thị bảng sinh viên (Dữ liệu trình bày đẹp trên console)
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

// 4. Hàm lưu danh sách vào file txt (Giữ nguyên định dạng bảng của bạn)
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

// 5. Hàm đọc dữ liệu từ file và lưu vào mảng
int loadFromFile(struct Student arr[], char* filename) {
    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        return 0;
    }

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

// --- HÀM MỚI BỔ SUNG: TÌM KIẾM SINH VIÊN ---
/**
 * @brief Tim kiem sinh vien trong danh sach dua tren ma ID.
 * * @param arr Mang cac cau truc Student dung de tim kiem.
 * @param n So luong sinh vien hien co trong mang.
 * @param searchId Ma ID cua sinh vien can tim.
 * @return struct Student* Tra ve con tro toi sinh vien neu tim thay, 
 * nguoc lai tra ve NULL neu ID khong ton tai hoac ID am.
 */
struct Student* findStudentById(struct Student arr[], int n, int searchId) {
    // Kiem tra truong hop ID am
    if (searchId < 0) {
        return NULL;
    }

    for (int i = 0; i < n; i++) {
        if (arr[i].id == searchId) {
            return &arr[i]; // Tra ve dia chi phan tu neu tim thay
        }
    }
    return NULL; // Tra ve NULL neu khong tim thay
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
    saveToFile(userList, n, "students.txt");

    // --- PHẦN 4: ĐỌC FILE VÀ IN KẾT QUẢ ĐƠN GIẢN ---
    struct Student loadedData[5];
    int count = loadFromFile(loadedData, "students.txt");

    printf("\nDanh sach doc tu file:\n");
    if (count > 0) {
        for (int i = 0; i < count; i++) {
            printf("%d %s %d %.1f\n", 
                   loadedData[i].id, loadedData[i].name, loadedData[i].age, loadedData[i].gpa);
        }
    } else {
        printf("Khong tim thay du lieu trong file.\n");
    }

    // --- PHẦN 5: KIỂM TRA TÌM KIẾM (TEST CASES) ---
    printf("\n>>> KIEM TRA TINH NANG TIM KIEM <<<\n");
    
    // Test Case 1: ID ton tai (Lay ID dau tien trong danh sach vua nhap)
    int idToSearch = userList[0].id;
    printf("[Test 1] Tim ID ton tai (%d): ", idToSearch);
    struct Student* res1 = findStudentById(userList, n, idToSearch);
    if (res1 != NULL) printf("TIM THAY -> Ten: %s\n", res1->name);
    else printf("KHONG TIM THAY\n");

    // Test Case 2: ID khong ton tai
    printf("[Test 2] Tim ID khong ton tai (999): ");
    struct Student* res2 = findStudentById(userList, n, 999);
    if (res2 != NULL) printf("TIM THAY -> Ten: %s\n", res2->name);
    else printf("KHONG TIM THAY\n");

    // Test Case 3: ID am
    printf("[Test 3] Tim ID am (-5): ");
    struct Student* res3 = findStudentById(userList, n, -5);
    if (res3 != NULL) printf("TIM THAY -> Ten: %s\n", res3->name);
    else printf("KHONG TIM THAY (ID hop le phai >= 0)\n");

    printf("\nChuong trinh ket thuc. Cam on ban!\n");
    return 0;
}