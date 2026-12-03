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
    Record records[MAX_RECORDS] = { 0 };
    int recordCount = 0;
    int menu;

    for (;;) {
        printMainMenu();
        menu = getValidIntInput("선택: ", MENU_EXIT, MENU_DELETE);

        switch (menu) {
        case MENU_ADD:
            if (addRecord(records, &recordCount, MAX_RECORDS)) {
                printf("추가 완료\n");
            }
            break;
        case MENU_VIEW:
            viewAllRecords(records, recordCount);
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
    printf("\n\n========= 가계부 =========\n");
    printf("1. 거래 추가\n");
    printf("2. 전체 조회\n");
    printf("3. 거래 수정\n");
    printf("4. 거래 삭제\n");
    printf("0. 종료\n");
    printf("--------------------------\n");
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
int addRecord(Record records[], int* count, int maxCount) {
    Record newRecord;

    if (*count >= maxCount) {
        printf("저장 가능한 최대치에 도달했습니다.\n");
        return 0;
    }

    printf("\n+++++++ 거래 내역 추가 +++++++\n");

    //날짜 입력 및 검증
    while (1) {
        printf("날짜 (YYYY-MM-DD): ");

        if (fgets(newRecord.date, sizeof(newRecord.date), stdin) == NULL) {   //키보드 입력을 배열 크기만큼 읽음 (입력 오류 시 NULL 반환)
            printf("입력 오류\n");
            return 0;
        }

        newRecord.date[strcspn(newRecord.date, "\n")] = '\0';  //\n 제거해서 저장

        if (validateDate(newRecord.date))
            break;

        printf("올바르지 않은 날짜입니다.\n");
    }


    //수입과 지출 선택
    printf("\n1. 수입\n");
    printf("2. 지출\n");

    int type;
    type = getValidIntInput("수입 or 지출 선택: ", INCOME, EXPENSE);
    newRecord.type = type;

    //카테고리 입력
    while (1) {
        printf("카테고리: ");

        if (fgets(newRecord.category, sizeof(newRecord.category), stdin) == NULL) {
            printf("입력 오류\n");
            return 0;
        }

        newRecord.category[strcspn(newRecord.category, "\n")] = '\0';

        if (strlen(newRecord.category) > 0)
            break;

        printf("카테고리를 입력해 주세요.\n");
    }

    //금액 입력
    newRecord.amount = getValidIntInput("금액: ", 1, 2147483647);

    //메모 입력
    printf("메모: ");

    if (fgets(newRecord.memo, sizeof(newRecord.memo), stdin) == NULL) {
        printf("입력 오류\n");
        return 0;
    }

    newRecord.memo[strcspn(newRecord.memo, "\n")] = '\0';

    
    records[*count] = newRecord;
    (*count)++;

    printf("\n등록되었습니다.\n");

    return 1;
}

void viewAllRecords(const Record records[], int count) {

    printf("\n============================ 전체 거래 내역 ============================\n");
    if (count == 0) {
        printf("등록된 내역이 없습니다.\n");
        return;
    }

    printf("%-5s %-12s %-8s %-15s %-12s %s\n", "번호", "날짜", "구분", "카테고리", "금액", "메모");
    printf("------------------------------------------------------------------------\n");

    int i;
    for (i = 0; i < count; i++) {
        printf("%-5d %-12s %-8s %-15s %-12d %s\n", i + 1, records[i].date, records[i].type == INCOME ? "수입" : "지출", records[i].category, records[i].amount, strlen(records[i].memo) > 0 ? records[i].memo : "-");
    }

    printf("------------------------------------------------------------------------\n");
    printf("총 %d건\n", count);
}


 
//소비 패턴 분석 및 예산 진단 기능
//파일 입출력 기능 
