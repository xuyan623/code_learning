#include <stdio.h>

typedef enum{
   MON = 1,
   TUE = 2,
   WED = 3,
   THU = 4,
   FRI = 5,
}DAY;

void query_course(DAY day){
   switch(day){
      case 1:
         printf("语文 数学 英语\n");
         break;
      case 2:
         printf("体育 体育 体育\n");
         break;
      case 3:
         printf("自习\n");
         break;
      case 4:
         printf("数学 数学 数学\n");
         break;
      case 5:
         printf("自由活动\n");
         break;
      default:
         printf("请输入1~5查询周一到周五的课程");
         break;
   }
}

int main(void)
{
   query_course(MON); 
   return 0;
}