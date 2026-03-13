#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <ctype.h>
#include "model.h"
#include "card_service.h"
#include"tool.c"

void add(void);
void query(void);

int getsize(const char* pinfo)
{
    int nSize = 0;
    while (*(pinfo + nSize) != '\0') {
        nSize++;
    }
    return nSize;
}

void copystr(char* dest, const char* src)
{
    while (*src != '\0') {
        *dest = *src;
        dest++;
        src++;
    }
    *dest = '\0';
}

void outputmenu(void) {
    printf("欢迎进入计费管理系统\n");
    printf("----------菜单----------\n");
    printf("1.添加卡\n");
    printf("2.查询卡\n");
    printf("3.上机\n");
    printf("4.下机\n");
    printf("5.充值\n");
    printf("6.退费\n");
    printf("7.查询统计\n");
    printf("8.注销卡\n");
    printf("0.退出\n");
    printf("请选择菜单项编号(0~8):");
}

int main() {
    int nSelection = -1;
    do
    {
        outputmenu();
        scanf("%d", &nSelection);
        switch (nSelection)
        {
        case 1:
            add();
            break;
        case 2:
            query();
            break;
        case 3:
            printf("上机\n");
            break;
        case 4:
            printf("下机\n");
            break;
        case 5:
            printf("充值\n");
            break;
        case 6:
            printf("退费\n");
            break;
        case 7:
            printf("查询统计\n");
            break;
        case 8:
            printf("注销卡\n");
            break;
        case 0:
            printf("退出\n");
            break;
        default:printf("输入的菜单序号错误!\n");
        }
        printf("\n");
    } while (nSelection != 0);
    return 0;
}

void add(void)
{
    struct Card card;
    printf("----------添加卡----------\n");

    printf("请输入卡号<长度为1-18字符>：");
    scanf("%s", card.aName);

    printf("请输入密码<长度为1-8字符>：");
    scanf("%s", card.aPwd);

    printf("请输入开卡金额<RMB>：");
    scanf("%f", &card.fBalance);

    card.fTotalUse = card.fBalance;
    card.nUseCount = 0;
    card.nStatus = 0;
    card.nDel = 0;
    card.tStart = card.tEnd = card.tLast = time(NULL);

	addCard(card);
    printf("\n");
    printf("-----添加的卡信息如下-----\n");
    printf("卡号\t密码\t卡状态\t余额\n");
    printf("%s\t%s\t%d\t%0.1f\n", card.aName, card.aPwd, card.nStatus, card.fBalance);
}

void query(void)
{
    char aName[18] = { 0 };
	Card* pCard = NULL;
    char timebuf[64];
    printf("请输入查询的卡号：");
	scanf("%s", aName);
	pCard = queryCard(aName);
    format_time_t(pCard->tLast, timebuf, sizeof timebuf);
    printf("查询到的卡信息如下：\n");
	printf("卡号\t卡状态\t余额\t累计使用\t使用次数\t上次使用时间\n");
	printf("%s\t%d\t%0.1f\t%0.1f\t%d\t%s\n", pCard->aName, pCard->nStatus, pCard->fBalance,pCard->fTotalUse,pCard->nUseCount, timebuf);
}