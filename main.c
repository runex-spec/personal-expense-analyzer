#include "record.h"

int main(void) {
    //파일 문자열 인코딩
    //SetConsoleOutputCP(CP_UTF8);
    //SetConsoleCP(CP_UTF8);

    Record records[MAX_RECORDS] = { 0 };
    int recordCount = 0;
    int menu, monthlyBudget = 1000000;
    int loadedCount;

    loadedCount = loadRecordsFromFile("test_records.txt", records, MAX_RECORDS, &monthlyBudget);

    if (loadedCount >= 0) {
        recordCount = loadedCount;
        printf("데이터 불러오기 완료 (%d건)\n", recordCount);
    }
    else {
        printf("데이터 불러오기 실패\n");
    }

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
            if (saveRecordsToFile("save_records.txt", records, recordCount, monthlyBudget)) {
                printf("데이터 저장 완료\n");
            }
            else {
                printf("데이터 저장 실패\n");
            }

            printf("프로그램 종료합니다.\n");
            return 0;
        }
    }
}
