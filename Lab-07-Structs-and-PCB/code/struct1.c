#include <stdio.h>
struct Student {
    int id;
    char name[20];
    char subject[10];
    char email[50];
    char phone[20];
    char address[50];
    char faculty[20];
    char grade;
    char major[20];
    int semester;
};
int main() {
    struct Student s1 = { 101, "Sammy", "Ethics", "Sammy@gmai.com", "980714451", "Nepal, Lalitpur", "Cyber Security", 'A', "Science", 1 };

    printf("--- Student S1 Details ---\n\n");
    printf("ID: %d\n", s1.id);
    printf("NAME: %s\n", s1.name);
    printf("SUBJECT: %s\n", s1.subject);
    printf("EMAIL: %s\n", s1.email);
    printf("PHONE: %s\n", s1.phone);
    printf("ADDRESS: %s\n", s1.address);
    printf("FACULTY: %s\n", s1.faculty);
    printf("GRADE: %c\n", s1.grade);
    printf("MAJOR: %s\n", s1.major);
    printf("SEMESTER: %d\n", s1.semester);

    printf("\n----- Individual Memory Sizes -----\n\n");
    printf("Size of int id: %zu bytes\n", sizeof(s1.id));
    printf("Size of char name: %zu bytes\n", sizeof(s1.name));
    printf("Size of char subject: %zu bytes\n", sizeof(s1.subject));
    printf("Size of char email: %zu bytes\n", sizeof(s1.email));
    printf("Size of char phone: %zu bytes\n", sizeof(s1.phone));
    printf("Size of char address: %zu bytes\n", sizeof(s1.address));
    printf("Size of char faculty: %zu bytes\n", sizeof(s1.faculty));
    printf("Size of char grade: %zu bytes\n", sizeof(s1.grade));
    printf("Size of char major: %zu bytes\n", sizeof(s1.major));
    printf("Size of int semester: %zu bytes\n", sizeof(s1.semester));

    printf("\nTotal Struct Size: %zu bytes\n", sizeof(s1));

    return 0;
}
