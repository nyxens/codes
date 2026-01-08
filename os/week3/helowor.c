
int main(){
     printf("helo \n");
     char n = '+';

     int a,b,result;
     printf("ENTER NUMBER A N B N ENTER OPERATION [+,-,*,/ ] ");

     scanf("%d %d %c",&a,&b,&n);

     switch (n)
     {
     case '+' :
        result = a+b;
        break;
     
     case '-' :
     result = a-b;
      break;

     case '*' :
     result = a*b;
     break;

     default:
     {
        printf("IMPROPER OPERAION %c",n);
     }
        break;
     }
     printf("result is %d ",result);
}