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
#define MENU_SEARCH 5
#define MENU_ANALYSIS 6
#define MENU_SORT     7
#define MUNU_BUDGET 8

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
    int menu, monthlyBudget = 1000000;

    while(1) {
        printMainMenu();
        menu = getValidIntInput("선택: ", MENU_EXIT, MUNU_BUDGET);

        int index, searchCode;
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
            viewAllRecords(records, recordCount);

            if (recordCount == 0)
                break;

            index = getValidIntInput("수정할 거래 번호: ", 1, recordCount) - 1;
            updateRecord(records, recordCount, index);
            break;
        case MENU_DELETE:
            viewAllRecords(records, recordCount);

            if (recordCount == 0)
                break;

            index = getValidIntInput("삭제할 거래 번호: ", 1, recordCount) - 1;
            deleteRecord(records, &recordCount, index);
            break;
        case MENU_SEARCH: 
            searchCode = getValidIntInput("조회할 카테고리 선택(수입 1, 지출 2) :", 1, 2);
            searchRecordsByCategory(records, recordCount, searchCode);
            break;
        case MENU_ANALYSIS: {
            long totalExpense;

            totalExpense = calculateTotalByType(records, recordCount, EXPENSE);

            analyzeCategorySpending(records, recordCount, totalExpense);
            checkBudgetStatus(totalExpense, monthlyBudget);
            break;
        }

        case MENU_SORT:
            sortRecordsByAmountDesc(records, recordCount);
            viewAllRecords(records, recordCount);
            break;
        case MUNU_BUDGET:
            monthlyBudget = getValidIntInput("이번 달 예산을 입력하세요: ", 0, 100000000);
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
    printf("5. 수입/지출별 조회\n");
    printf("6. 소비 패턴 및 예산 분석\n");
    printf("7. 금액별 내림차순 정렬\n");
    printf("8. 현월 예산 설정\n");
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

void searchRecordsByCategory(const Record records[], int count, int categoryCode) {
    int found = 0;

    if (categoryCode != INCOME && categoryCode != EXPENSE) {
        printf("잘못된 검색 조건입니다.\n");
        return;
    }

    printf("\n========= %s 내역 검색 =========\n",
        categoryCode == INCOME ? "수입" : "지출");

    for (int i = 0; i < count; i++) {
        if (records[i].type == categoryCode) {

            if (!found) {
                printf("%-5s %-12s %-8s %-15s %-12s %s\n",
                    "번호", "날짜", "구분", "카테고리", "금액", "메모");

                printf("-----------------------------------------------------------------------\n");
            }

            printf("%-5d %-12s %-8s %-15s %-12d %s\n",
                i + 1,
                records[i].date,
                records[i].type == INCOME ? "수입" : "지출",
                records[i].category,
                records[i].amount,
                strlen(records[i].memo) > 0 ? records[i].memo : "-");

            found = 1;
        }
    }

    if (!found) {
        printf("해당 내역이 없습니다.\n");
    }
    else {
        printf("-----------------------------------------------------------------------\n");
    }
}   

int updateRecord(Record records[], int count, int index) {
    Record newRecord;
    int type;

    if (index < 0 || index >= count) {
        printf("잘못된 거래 번호입니다.\n");
        return 0;
    }

    printf("\n========= 거래 내역 수정 =========\n");

    printf("기존 날짜: %s\n", records[index].date);
    printf("기존 구분: %s\n",
        records[index].type == INCOME ? "수입" : "지출");
    printf("기존 카테고리: %s\n", records[index].category);
    printf("기존 금액: %d\n", records[index].amount);
    printf("기존 메모: %s\n", records[index].memo);

    while (1) {
        printf("\n새로운 날짜 (YYYY-MM-DD): ");

        if (fgets(newRecord.date, sizeof(newRecord.date), stdin) == NULL) {
            printf("입력 오류\n");
            return 0;
        }

        newRecord.date[strcspn(newRecord.date, "\n")] = '\0';

        if (validateDate(newRecord.date))
            break;

        printf("올바르지 않은 날짜입니다. 다시 입력해 주세요.\n");
    }

    printf("\n1. 수입\n");
    printf("2. 지출\n");

    type = getValidIntInput("새로운 구분: ", INCOME, EXPENSE);
    newRecord.type = type;

    while (1) {
        printf("새로운 카테고리: ");

        if (fgets(newRecord.category, sizeof(newRecord.category), stdin) == NULL) {
            printf("입력 오류\n");
            return 0;
        }

        newRecord.category[strcspn(newRecord.category, "\n")] = '\0';

        if (strlen(newRecord.category) > 0)
            break;

        printf("카테고리를 입력해 주세요.\n");
    }

    newRecord.amount = getValidIntInput("새로운 금액: ", 1, 2147483647);

    printf("새로운 메모: ");

    if (fgets(newRecord.memo, sizeof(newRecord.memo), stdin) == NULL) {
        printf("입력 오류\n");
        return 0;
    }

    newRecord.memo[strcspn(newRecord.memo, "\n")] = '\0';

    records[index] = newRecord;

    printf("\n거래 내역이 수정되었습니다.\n");

    return 1;
}

int deleteRecord(Record records[], int* count, int index) {

    if (index < 0 || index >= *count) {
        printf("잘못된 거래 번호입니다.\n");
        return 0;
    }

    for (int i = index; i < *count - 1; i++) {
        records[i] = records[i + 1];
    }

    (*count)--;

    printf("거래 내역이 삭제되었습니다.\n");

    return 1;
}


//소비 패턴 분석 및 예산 진단 기능
long calculateTotalByType(const Record records[], int count, int type) {
    long total = 0;

    if (type != INCOME && type != EXPENSE) {
        return 0;
    }

    for (int i = 0; i < count; i++) {
        if (records[i].type == type) {
            total += records[i].amount;
        }
    }

    return total;
}

void analyzeCategorySpending(const Record records[], int count, long totalExpense) {
    int found;
    int barLength;
    long categoryTotal;
    double percentage;

    printf("\n\n========================= 카테고리별 소비 분석 =========================\n");

    //지출 내역이 없는 경우
    if (totalExpense <= 0) {
        printf("분석할 지출 내역이 없습니다.\n");
        return;
    }

    printf("%-15s %-8s %-3s\t%s\n", "카테고리", "금액", "지출 비율", "그래프");
    printf("------------------------------------------------------------------------\n");

    //각 카테고리별 지출 금액 계산
    for (int i = 0; i < count; i++) {

        //지출 내역만 분석
        if (records[i].type != EXPENSE) {
            continue;
        }

        found = 0;

        //이전에 동일한 카테고리가 등장했는지 확인
        for (int j = 0; j < i; j++) {
            if (records[j].type == EXPENSE &&
                strcmp(records[i].category, records[j].category) == 0) {
                found = 1;
                break;
            }
        }

        //이미 분석한 카테고리라면 건너뛰기
        if (found) {
            continue;
        }

        categoryTotal = 0;

        //동일한 카테고리의 지출 금액 합산
        for (int j = 0; j < count; j++) {
            if (records[j].type == EXPENSE &&
                strcmp(records[i].category, records[j].category) == 0) {
                categoryTotal += records[j].amount;
            }
        }

        //전체 지출 대비 비율 계산
        percentage = (double)categoryTotal / totalExpense * 100;

        //막대 그래프 길이 계산 (2%당 별표 1개)
        barLength = (int)(percentage / 2);

        printf("%-10s %9ld\t (%5.1f%%)\t", records[i].category, categoryTotal, percentage);

        //텍스트 막대 그래프 출력
        for (int j = 0; j < barLength; j++) {
            printf("*");
        }

        printf("\n");
    }

    printf("------------------------------------------------------------------------\n");
    printf("\t\t\t\t\t\t총 지출 금액: %8ld원\n", totalExpense);
    printf("========================================================================\n");
}

void sortRecordsByAmountDesc(Record records[], int count) {
    Record temp;
    int maxIndex;

    //금액이 큰 거래부터 순서대로 정렬
    for (int i = 0; i < count - 1; i++) {
        maxIndex = i;

        //현재 위치 이후에서 가장 큰 금액 찾기
        for (int j = i + 1; j < count; j++) {
            if (records[j].amount > records[maxIndex].amount) {
                maxIndex = j;
            }
        }

        //가장 큰 금액의 거래 내역과 위치 교환
        if (maxIndex != i) {
            temp = records[i];
            records[i] = records[maxIndex];
            records[maxIndex] = temp;
        }
    }

    printf("\n금액 기준 내림차순 정렬이 완료되었습니다.\n");
}

void checkBudgetStatus(long totalExpense, long monthlyBudget) {
    double percentage;
    long remainingBudget;

    printf("\n============================= 월 예산 진단 =============================\n");

    if (monthlyBudget <= 0) {
        printf("올바른 월 예산이 설정되지 않았습니다.\n");
        return;
    }

    //예산 사용률 및 잔여 예산 계산
    percentage = (double)totalExpense / monthlyBudget * 100;
    remainingBudget = monthlyBudget - totalExpense;

    printf("  월   예산: %-8ld원\n", monthlyBudget);
    printf("현재   지출: %-8ld원\n", totalExpense);
    printf("예산 사용률: %-8.1f%%\n", percentage);

    //예산 사용 상태 진단
    if (percentage > 100) {
        printf("[%%경고%%] 월 예산을 초과했습니다.\n");
        printf("------------------------------------------------------------------------\n");
        printf("\t\t\t\t\t\t   초과 금액: %8ld원\n", -remainingBudget);
    }
    else if (percentage >= 80) {
        printf("[주의] 월 예산의 80%% 이상을 사용했습니다.\n");
        printf("------------------------------------------------------------------------\n");
        printf("\t\t\t\t\t\t   남은 예산: %8ld원\n", remainingBudget);
    }
    else {
        printf("[정상] 예산 범위 내에서 소비하고 있습니다.\n");
        printf("------------------------------------------------------------------------\n");
        printf("\t\t\t\t\t\t   남은 예산: %8ld원\n", remainingBudget);
    }

    printf("========================================================================\n");
}

//파일 입출력 기능 
