#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <windows.h>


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