#include <stdio.h>
#include <string.h>

struct Student {
    char name[50];
    int age;
    float grade;
};

void findStudentByName(struct Student students[], int n, char name[]) {
    int found = 0;
    for(int i=0; i<n; i++) {
        if(strcmp(students[i].name, name) == 0) {
            printf("\nThong tin hoc sinh tim thay:\n");
            printf("Ten: %s\n", students[i].name);
            printf("Tuoi: %d\n", students[i].age);
            printf("Diem trung binh: %.2f\n", students[i].grade);
            found = 1;
            break;
        }
    }
    if(!found) {
        printf("\nKhong tim thay hoc sinh voi ten '%s'\n", name);
    }
}

int main() {
    struct Student students[5];
    char searchName[50];

    for(int i=0; i<5; i++) {
        printf("Nhap thong tin hoc sinh thu %d:\n", i+1);
        fgets(students[i].name, sizeof(students[i].name), stdin);
        students[i].name[strcspn(students[i].name, "\n")] = 0;
        printf("Tuoi: ");
        scanf("%d", &students[i].age);
        printf("Diem trung binh: ");
        scanf("%f", &students[i].grade);
        getchar();
    }

    printf("\nNhap ten hoc sinh can tim: ");
    fgets(searchName, sizeof(searchName), stdin);
    searchName[strcspn(searchName, "\n")] = 0;

    findStudentByName(students, 5, searchName);

    return 0;
}

