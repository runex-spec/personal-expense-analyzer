#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 1000

#define INCOME  1
#define EXPENSE 2

#define MENU_EXIT   0
#define MENU_ADD    1
#define MENU_VIEW   2
#define MENU_UPDATE 3
#define MENU_DELETE 4

typedef struct {
    char date[11];      // YYYY-MM-DD
    int type;           // INCOME or EXPENSE
    char category[30];
    int amount;
    char memo[100];
} Record;


//기능별 함수 원형 선언.
//메인 제어 및 UI 입출력 기능
void printMainMenu(void);
int getValidIntInput(const char* prompt, int min, int max);
int validateDate(const char* date);
int isLeapYear(int year);

//가계부 내역 관리 (CRUD) 기능 
int addRecord(Record records[], int* count, int maxCount);
void viewAllRecords(const Record records[], int count);
void searchRecordsByCategory(const Record records[], int count, int categoryCode);
int updateRecord(Record records[], int count, int index);
int deleteRecord(Record records[], int* count, int index);

//소비 패턴 분석 및 예산 진단 기능
long calculateTotalByType(const Record records[], int count, int type);
void analyzeCategorySpending(const Record records[], int count, long totalExpense);
void sortRecordsByAmountDesc(Record records[], int count);
void checkBudgetStatus(long totalExpense, long monthlyBudget);

//파일 입출력 기능 
int saveRecordsToFile(const char* filename, const Record records[], int count, long monthlyBudget);
int loadRecordsFromFile(const char* filename, Record records[], int maxCount, long* monthlyBudget);


int main(void) {
    int menu;

    for (;;) {
        printMainMenu();
        menu = getValidIntInput("선택: ", MENU_EXIT, MENU_DELETE);

        switch (menu) {
        case MENU_ADD:
            printf("[추가] 아직 구현 전\n");
            break;
        case MENU_VIEW:
            printf("[조회] 아직 구현 전\n");
            break;
        case MENU_UPDATE:
            printf("[수정] 아직 구현 전\n");
            break;
        case MENU_DELETE:
            printf("[삭제] 아직 구현 전\n");
            break;
        case MENU_EXIT:
            printf("프로그램 종료합니다.\n");
            return 0;
        }
    }
}


//기능별 함수
//
//메인 제어 및 UI 입출력 기능
void printMainMenu(void) {
    printf("\n===== 가계부 =====\n");
    printf("1. 거래 추가\n");
    printf("2. 전체 조회\n");
    printf("3. 거래 수정\n");
    printf("4. 거래 삭제\n");
    printf("0. 종료\n");
    printf("==================\n");
}

int getValidIntInput(const char* prompt, int min, int max) {
    char buf[100];
    char extra;
    int value;

    for (;;) {
        printf("%s", prompt);

        if (!fgets(buf, sizeof(buf), stdin)) {
            printf("\n입력 오류\n");
            exit(1);
        }

        // 숫자 뒤에 다른 문자가 붙어 있으면 실패 (1개만 읽혀야함)
        if (sscanf(buf, "%d %c", &value, &extra) != 1) {
            printf("숫자를 입력해 주세요.\n");
            continue;
        }

        if (value < min || value > max) {
            printf("%d ~ %d 사이로 입력해 주세요.\n", min, max);
            continue;
        }

        return value;
    }
}

int validateDate(const char* date) {
    static const int days[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    int y, m, d, last, i;

    if (strlen(date) != 10 || date[4] != '-' || date[7] != '-')
        return 0;

    for (i = 0; i < 10; i++) {
        if (i == 4 || i == 7)
            continue;
        if (date[i] < '0' || date[i] > '9')
            return 0;
    }

    sscanf(date, "%4d-%2d-%2d", &y, &m, &d);

    if (y < 1 || m < 1 || m > 12)
        return 0;

    last = days[m - 1];
    if (m == 2 && isLeapYear(y))
        last = 29;

    return d >= 1 && d <= last;
}

int isLeapYear(int year) {
    //윤년 계산
    return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
}

//가계부 내역 관리 (CRUD) 기능 
//소비 패턴 분석 및 예산 진단 기능
//파일 입출력 기능 
