#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NAME_SIZE 20
#define DATA_SIZE 17
#define CHAIN_LIST_SIZE 20

typedef struct listItem
{
    struct listItem *prior;
    char name[NAME_SIZE];
    int data[DATA_SIZE];
    int actualCount;
    struct listItem *next;
}listItem_t;

listItem_t **chainList = NULL;

void chainListInit(void)
{
    chainList = (listItem_t **)malloc(sizeof(listItem_t*) * CHAIN_LIST_SIZE);
    memset(chainList, 0, sizeof(listItem_t*) * CHAIN_LIST_SIZE);
}

void creatList(int index)
{
    listItem_t *head;
    head = (listItem_t *)malloc(sizeof(listItem_t));
    head->prior = NULL;
    memset(head->data, 0, sizeof(head->data));
    strcpy(head->name, "");
    head->actualCount = 0;
    head->next = NULL;
    chainList[index] = head;
}

int ifListNull(int index)
{
    if(chainList[index] != NULL)
    {
        return 0;
    }
    else
    {
        return 1;
    }
}

void creatListItemToLast(int index, char *name, int *data, int count)
{
    listItem_t *head = chainList[index];
    listItem_t *last = head;
    while(last->next != NULL)
    {
        last = last->next;
    }
    
    listItem_t *item = (listItem_t *)malloc(sizeof(listItem_t));
    strncpy(item->name, name, NAME_SIZE - 1);
    item->name[NAME_SIZE - 1] = '\0';
    memmove(item->data, data, sizeof(int) * DATA_SIZE);
    item->actualCount = count;
    item->prior = last;
    item->next = NULL;
    last->next = item;
}

int* findListItem(int index, char *name, int *count)
{
    listItem_t *head = chainList[index];
    head = head->next;
    while(head != NULL)
    {
        if(strncmp(head->name, name, NAME_SIZE) == 0)
        {
            if(count != NULL) {
                *count = head->actualCount;  // 返回实际位数
            }
            return head->data;
        }
        head = head->next;
    }
    if(count != NULL) {
        *count = 0;  // 没找到时设为0
    }
    return NULL;
}

int splitDigits(long long number, int *digits, int maxDigits)
{
    // 初始化整个数组为0
    for (int i = 0; i < maxDigits; i++) {
        digits[i] = 0;
    }

    if (number == 0) {
        if (maxDigits > 0) {
            digits[0] = 0;
            return 1;
        }
        return 0;
    }
    
    int temp[DATA_SIZE]; // 临时存储，因为先得到的是低位数字
    int count = 0;
    
    // 处理负数
    if (number < 0) {
        number = -number;
    }
    
    // 提取各位数字
    while (number > 0 && count < maxDigits) {
        temp[count] = (int)number % 10;
        number /= 10;
        count++;
    }
    
    // 反转数组，使高位在前
    for (int i = 0; i < count; i++) {
        digits[i] = temp[count - 1 - i];
    }
    
    return count;
}

int main(void)
{
    chainListInit();
    while(1)
    {
        int index;
        printf("\n请输入想想访问/创建的链的指引：");
        scanf("%d", &index);
        if(ifListNull(index) == 0)
        {
            char name[NAME_SIZE];
            printf("\n成功访问到 %d 号链，请输入想要获取/创建的数据的名称：", index);
            scanf("%s", name);
            int count;
            int* data = findListItem(index, name, &count);
            if(data == NULL)
            {
                printf("\n没找到 %d 号链下名为 %s 的链项，是否要创建（1为是，0为否）：", index, name);
                int choose;
                scanf("%d", &choose);
                if(choose == 0)
                {
                    printf("\n已退出");
                }
                else
                {
                    int localData[DATA_SIZE];
                    long long inputNumber;
                    printf("\n请输入想创建的链项的数据：");
                    scanf("%lld", &inputNumber);
                    int actualCount = splitDigits(inputNumber, localData, DATA_SIZE);
                    creatListItemToLast(index, name, localData, actualCount);
                    printf("\n创建链项成功（尾插），位于 %d 号链末尾，名字是 %s \n数据是：", index, name);
                    for(int i = 0; i < actualCount; i++)
                    {
                        printf("%d", localData[i]);
                    }
                    printf("\n已退出");
                }
            }
            else
            {
                printf("\n成功找到 %d 号链下名为 %s 的链项的数据为：", index, name);
                for(int i = 0; i < count; i++)
                {
                    printf("%d", data[i]);
                }
                printf("\n已退出");
            }
        }
        else
        {
            creatList(index);
            char name[NAME_SIZE];
            printf("\n成功创建 %d 号链，请输入想创建的链项的名字：", index);
            scanf("%s", name);
            int data[DATA_SIZE];
            long long inputNumber;
            printf("\n请输入想创建的链项的数据：");
            scanf("%lld", &inputNumber);
            int actualCount = splitDigits(inputNumber, data, DATA_SIZE);
            creatListItemToLast(index, name, data, actualCount);
            printf("\n创建链项成功（尾插），位于 %d 号链末尾，名字是 %s \n数据是：", index, name);
            for(int i = 0; i < actualCount; i++)
            {
                printf("%d", data[i]);
            }
            printf("\n已退出");
        }
    }

    return 0;
}
