#include <stdio.h>

int main(void)
{
    int number = 2;
    char name[8];
    sprintf(name, "%03d.jpg", number);
    printf("%s\n", name);
}
