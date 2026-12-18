#include <stdio.h>

int main() {
    int numbers[4] = {10, 20, 30, 40};

    //1. WRITE OPERATION (Modify)
    numbers[0]=99;

    //2. READ OPERATION (Access)
    int val = numbers[2];

    //OUTPUTS
    printf("Modify 1st element: %d\n", numbers[0]);
    printf("Modify 3rd element stored in val: %d\n", val);

    return 0;

}
