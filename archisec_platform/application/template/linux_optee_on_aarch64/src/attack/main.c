#include <stdio.h>
#include <unistd.h>
int main() {
   // printf() displays the string inside quotation
   printf("hello i'm an attack\n");
   while(1){
       sleep(1);
       printf("Attack : hi i'm still running\n");
   }
   return 0;
}