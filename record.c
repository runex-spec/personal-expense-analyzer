#include "record.h"

//가계부 내역 관리 (CRUD) 기능 
int addRecord(Record records[], int* count, int maxCount) {
    Record newRecord;
    char dateInput[100];

    if (*count >= maxCount) {
        printf("저장 가능한 최대치에 도달했습니다.\n");
        return 0;
    }

    printf("\n\n");
    printf("\n+++++++ 거래 내역 추가 +++++++\n");

    //날짜 입력 및 검증
    while (1) {
        printf("날    짜 ( YYYY-MM-DD ): ");

        if (fgets(dateInput, sizeof(dateInput), stdin) == NULL) {   //키보드 입력을 배열 크기만큼 읽음 (입력 오류 시 NULL 반환)
            printf("입력 오류\n");
            return 0;
        }

        dateInput[strcspn(dateInput, "\n")] = '\0';

        if (validateDate(dateInput)) {
            strcpy(newRecord.date, dateInput);
            break;
        }

        printf("올바르지 않은 날짜입니다.\n");
    }


    //수입과 지출 선택
    int type;
    type = getValidIntInput("구    분 (수입1, 지출2): ", INCOME, EXPENSE);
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
    newRecord.amount = getValidIntInput("금    액: ", 1, 2147483647);

    //메모 입력
    printf("메    모: ");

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
    printf("\n\n");
    printf("\n==================================== 전체 거래 내역 ====================================\n");
    if (count == 0) {
        printf("등록된 내역이 없습니다.\n");
        return;
    }

    printf("%-5s %-12s %-8s %-20s %-12s %s\n", "번호", "날짜", "구분", "카테고리", "금액", "메모");
    printf("----------------------------------------------------------------------------------------\n");

    int i;
    for (i = 0; i < count; i++) {
        printf("%-5d %-12s %-8s %-20s %-12d %s\n", i + 1, records[i].date, records[i].type == INCOME ? "수입" : "지출", records[i].category, records[i].amount, strlen(records[i].memo) > 0 ? records[i].memo : "-");
    }

    printf("----------------------------------------------------------------------------------------\n");
    printf("\t\t\t\t\t\t\t\t\t    총 %d건 조회 \n", count);
}

void searchRecordsByCategory(const Record records[], int count, int categoryCode) {
    int found = 0;

    if (categoryCode != INCOME && categoryCode != EXPENSE) {
        printf("잘못된 검색 조건입니다.\n");
        return;
    }

    printf("\n================================== %s 내역 검색 ==================================\n", categoryCode == INCOME ? "수입" : "지출");

    for (int i = 0; i < count; i++) {
        if (records[i].type == categoryCode) {

            if (!found) {
                printf("%-5s %-12s %-8s %-15s %-12s %s\n", "번호", "날짜", "구분", "카테고리", "금액", "메모");

                printf("------------------------------------------------------------------------------------\n");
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
        printf("------------------------------------------------------------------------------------\n");
    }
}

int updateRecord(Record records[], int count, int index) {
    Record newRecord;
    int type;
    char dateInput[100];

    if (index < 0 || index >= count) {
        printf("잘못된 거래 번호입니다.\n");
        return 0;
    }

    printf("\n============= 거래 내역 수정 =============\n");

    printf("기존 날    짜: %s\n", records[index].date);
    printf("기존 구    분: %s\n", records[index].type == INCOME ? "수입" : "지출");
    printf("기존 카테고리: %s\n", records[index].category);
    printf("기존 금    액: %d\n", records[index].amount);
    printf("기존 메    모: %s\n", records[index].memo);

    printf("------------------------------------------\n");

    while (1) {
        printf("새로운 날    짜 ( YYYY-MM-DD ): ");

        if (fgets(dateInput, sizeof(dateInput), stdin) == NULL) {
            printf("입력 오류\n");
            return 0;
        }

        dateInput[strcspn(dateInput, "\n")] = '\0';

        if (validateDate(dateInput)) {
            strcpy(newRecord.date, dateInput);
            break;
        }

        printf("올바르지 않은 날짜입니다. 다시 입력해 주세요.\n");
    }

    //printf("\n1. 수입 or 2. 지출\n");
    type = getValidIntInput("새로운 구    분 (수입1, 지출2): ", INCOME, EXPENSE);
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

    newRecord.amount = getValidIntInput("새로운 금    액: ", 1, 2147483647);

    printf("새로운 메    모: ");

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