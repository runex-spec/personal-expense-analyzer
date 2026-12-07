#include "../Project1/record.h"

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