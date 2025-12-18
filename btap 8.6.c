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

// 4. Hàm lưu danh sách vào file txt (Giữ nguyên định dạng bảng)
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

// 6. Hàm tìm kiếm sinh viên dựa trên mã ID
struct Student* findStudentById(struct Student arr[], int n, int searchId) {
    if (searchId < 0) {
        return NULL;
    }

    for (int i = 0; i < n; i++) {
        if (arr[i].id == searchId) {
            return &arr[i]; 
        }
    }
    return NULL; 
}

// --- HÀM MỚI BỔ SUNG: TÍNH GPA TRUNG BÌNH ---
/**
 * @brief Tinh diem GPA trung binh cua ca danh sach.
 * @param n So luong sinh vien.
 * @return float Diem trung binh (tra ve 0 nhe neu n = 0).
 */
float calculateAverageGPA(struct Student arr[], int n) {
    if (n <= 0) return 0.0f;
    float sum = 0;
    for (int i = 0; i < n; i++) {
        sum += arr[i].gpa;
    }
    return sum / n;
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
        userList[i].gpa = (float)atof(temp);
    }

    // --- PHẦN 3: HIỂN THỊ VÀ LƯU FILE ---
    displayTable(userList, n, "DANH SACH SINH VIEN DA NHAP");
    saveToFile(userList, n, "students.txt");

    // --- PHẦN 4: ĐỌC FILE VÀ IN KẾT QUẢ ---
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

    // --- PHẦN 5: KIỂM TRA TÌM KIẾM ---
    printf("\n>>> KIEM TRA TINH NANG TIM KIEM <<<\n");
    int idToSearch = userList[0].id;
    printf("[Test 1] Tim ID ton tai (%d): ", idToSearch);
    struct Student* res1 = findStudentById(userList, n, idToSearch);
    if (res1 != NULL) printf("TIM THAY -> Ten: %s\n", res1->name);
    else printf("KHONG TIM THAY\n");

    // --- BỔ SUNG: KIỂM THỬ DANH SÁCH RỖNG ---
    printf("\n>>> KIEM THU TRUONG HOP DANH SACH RONG <<<\n");
    struct Student emptyList[1]; 
    int zeroCount = 0;
    printf("[Test 2] GPA trung binh danh sach rong: %.2f\n", calculateAverageGPA(emptyList, zeroCount));
    struct Student* resEmpty = findStudentById(emptyList, zeroCount, 10);
    if (resEmpty == NULL) printf("[Test 3] Tim kiem trong mang rong: NULL (Chinh xac)\n");

    // --- BỔ SUNG: 10 SINH VIÊN GIẢ LẬP ĐỂ KIỂM THỬ ---
    printf("\n>>> KIEM THU VOI 10 SINH VIEN GIA LAP <<<\n");
    struct Student mockData[10] = {
        {101, "Nguyen Hoang Nam", 18, 3.92},
        {102, "Tran Minh Thu",   19, 2.80},
        {103, "Le Quang Bao",    20, 3.45},
        {104, "Pham Thuy Linh",  21, 3.10},
        {105, "Vu Duc Huy",      22, 2.50},
        {106, "Do Thanh Hang",   19, 3.75},
        {107, "Ngo Quoc Tuan",   20, 3.20},
        {108, "Hoang Ngoc Diep", 21, 4.00},
        {109, "Bui Gia Khanh",   18, 2.95},
        {110, "Dang Thu Thao",   20, 3.68}
    };
    
    displayTable(mockData, 10, "BANG 10 SINH VIEN GIA LAP");
    printf("\n[Ket qua] GPA trung binh cua 10 sinh vien: %.2f\n", calculateAverageGPA(mockData, 10));

    printf("\nChuong trinh ket thuc. Cam on ban!\n");
    return 0;
}