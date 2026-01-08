#include <stdio.h>
#include <ctype.h>

int main() {
    char ch;
    int vowels = 0, digits = 0;

    printf("Enter text (press CTRL+D / CTRL+Z to stop):\n");

    while ((ch = getchar()) != EOF) {
        ch = tolower(ch);  
          if (ch == 'a' || ch == 'e' || ch == 'i' || ch == 'o' || ch == 'u')
            vowels++;
        else if (isdigit(ch))
            digits++;
    }

    printf("\nNumber of vowels: %d\n", vowels);
    printf("Number of digits: %d\n", digits);

    return 0;
}
