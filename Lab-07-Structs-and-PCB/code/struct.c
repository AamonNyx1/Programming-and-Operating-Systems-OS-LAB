#include <stdio.h>

struct Student {
    int id;
    int grade;
};
int main() {

    struct Student s1 = {101, 'A'};

    printf("--- Student s1 Details---\n");
    printf("ID: %d\n", s1.id);
    printf("Grade: %d\n",s1.grade);



    printf("Size of int id:  %lu bytes\n", sizeof(s1.id));
    printf("Size of char grade: %lu byte\n", sizeof(s1.grade));


    printf("Total Struct Size: lu bytes\n", sizeof(s1));

    return 0;
}
