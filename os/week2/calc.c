int main(){
    int a, b;
    printf("enter 1  and 2\n");
    scanf("%d %d", &a, &b);
    int choice;
    printf("1)+  2)-  3)*  4)/ :");
    scanf("%d", &choice);
    switch (choice){
    case 1:
        printf("%d", a + b);
        break;
    case 2:
        printf("%d", a - b);
        break;
    case 3:
        printf("%d", a * b);
        break;
    case 4:{
        printf("%d", a / b);
    }
    break;
    default:
        printf("invalid!");
        break;
    }
}