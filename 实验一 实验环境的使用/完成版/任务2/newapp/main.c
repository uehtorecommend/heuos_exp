#include<stdio.h>
int add(int x,int y);
int main(){

int a;
int b;
scanf("%d %d",&a,&b);
printf("%d +%d = %d\n",a,b,add(a,b));
return 0;
}
