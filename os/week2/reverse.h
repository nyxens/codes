char *reverseString(char a[]){
    int i = 0;
    while (a[i] != '\0')
        i++;
    i--;
    for (int j = 0; j < i / 2; j++){
        char temp = a[i - j];
        a[i - j] = a[j];
        a[j] = temp;
    }
    return a;
}
