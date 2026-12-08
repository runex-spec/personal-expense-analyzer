#include "record.h"

//메인 제어 및 UI 입출력 기능
void printMainMenu(void) {
    printf("\n\n\n\n========= 가계부 =========\n");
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
    char* end;
    int value;

    for (;;) {
        printf("%s", prompt);

        if (!fgets(buf, sizeof(buf), stdin)) {
            printf("\n입력 오류\n");
            exit(1);
        }

        value = strtol(buf, &end, 10);

        // 숫자가 입력되지 않은 경우
        if (buf == end) {
            printf("숫자를 입력해 주세요.\n");
            continue;
        }

        // 숫자 뒤에 공백 이외의 문자가 있는 경우
        while (*end == ' ' || *end == '\t' ||
            *end == '\n' || *end == '\r') {
            end++;
        }

        if (*end != '\0') {
            printf("숫자만 입력해 주세요.\n");
            continue;
        }

        // 입력 범위 검사
        if (value < min || value > max) {
            printf("%d ~ %d 사이로 입력해 주세요.\n", min, max);
            continue;
        }

        return (int)value;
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