#include "record.h"

//파일 입출력 기능 
// 
// 해당 기능들은 주제 특성상, 매번 많은 데이터를 입력하기 어려워 추가적으로 도전하는 기능
// 파일 오픈 및 저장 기능에 대해 잘 모르기 때문에 외부 검색 등 활용해서 작성함.
// 
// 한 줄을 읽고 개행 문자를 제거
static int readLine(FILE* fp, char* buffer, int size) {
    size_t length;

    if (fgets(buffer, size, fp) == NULL) {
        return 0;
    }

    length = strlen(buffer);

    if (length > 0 && buffer[length - 1] == '\n') {
        buffer[length - 1] = '\0';
    }
    else if (!feof(fp)) {
        int ch;

        while ((ch = fgetc(fp)) != '\n' && ch != EOF) {
            // 남은 문자 제거하는 반복문
        }

        return 0;
    }

    // Windows 개행 문자 처리하는 기능이라고 함 (검색)
    length = strlen(buffer);

    if (length > 0 && buffer[length - 1] == '\r') {
        buffer[length - 1] = '\0';
    }

    return 1;
}

// 문자열을 long 정수로 변환
static int parseLong(const char* str, long* value) {
    char* end;
    long result;

    result = strtol(str, &end, 10);

    if (str == end) {
        return 0;
    }

    while (*end == ' ' || *end == '\t') {
        end++;
    }

    if (*end != '\0') {
        return 0;
    }

    *value = result;
    return 1;
}

// 가계부 내역 및 예산을 파일에 저장
int saveRecordsToFile(const char* filename, const Record records[],
    int count, long monthlyBudget) {
    FILE* fp;
    int i;

    if (filename == NULL || records == NULL ||
        count < 0 || monthlyBudget < 0) {
        return 0;
    }

    fp = fopen(filename, "w");

    if (fp == NULL) {
        return 0;
    }

    // 월 예산과 전체 내역 수 저장
    if (fprintf(fp, "%ld\n%d\n", monthlyBudget, count) < 0) {
        fclose(fp);
        return 0;
    }

    // 각 거래 내역 저장
    for (i = 0; i < count; i++) {
        if (fprintf(fp, "%s\n%d\n%s\n%d\n%s\n", records[i].date, records[i].type, records[i].category, records[i].amount, records[i].memo) < 0) {
            fclose(fp);
            return 0;
        }
    }

    if (fclose(fp) != 0) {
        return 0;
    }

    return 1;
}

// 파일에 저장된 가계부 내역 및 예산 불러오기
int loadRecordsFromFile(const char* filename, Record records[], int maxCount, long* monthlyBudget) {
    FILE* fp;
    Record* tempRecords;
    char buffer[256];
    long budget, countValue, value;
    int count, i;

    if (filename == NULL || records == NULL || monthlyBudget == NULL || maxCount < 0) {
        return -1;
    }

    fp = fopen(filename, "r");

    if (fp == NULL) {
        return -1;
    }

    // 월 예산 읽기
    if (!readLine(fp, buffer, sizeof(buffer)) || !parseLong(buffer, &budget) || budget < 0) {
        fclose(fp);
        return -1;
    }

    // 전체 내역 수 읽기
    if (!readLine(fp, buffer, sizeof(buffer)) || !parseLong(buffer, &countValue) || countValue < 0 || countValue > maxCount || countValue > INT_MAX) {
        fclose(fp);
        return -1;
    }

    count = (int)countValue;

    // 임시 배열에 먼저 저장하여 읽기 실패 시 기존 데이터 보호
    tempRecords = NULL;

    if (count > 0) {
        tempRecords = malloc(sizeof(Record) * count);

        if (tempRecords == NULL) {
            fclose(fp);
            return -1;
        }
    }

    //// 거래 내역 읽기
    for (i = 0; i < count; i++) {
        // 날짜
        if (!readLine(fp, buffer, sizeof(buffer)) || strlen(buffer) >= sizeof(tempRecords[i].date)) {
            free(tempRecords);
            fclose(fp);
            return -1;
        }
        strcpy(tempRecords[i].date, buffer);

        // 거래 유형
        if (!readLine(fp, buffer, sizeof(buffer)) || !parseLong(buffer, &value) || (value != INCOME && value != EXPENSE)) {
            free(tempRecords);
            fclose(fp);
            return -1;
        }
        tempRecords[i].type = (int)value;

        // 카테고리
        if (!readLine(fp, buffer, sizeof(buffer)) || strlen(buffer) >= sizeof(tempRecords[i].category)) {
            free(tempRecords);
            fclose(fp);
            return -1;
        }
        strcpy(tempRecords[i].category, buffer);

        // 금액
        if (!readLine(fp, buffer, sizeof(buffer)) || !parseLong(buffer, &value) || value < 0 || value > INT_MAX) {
            free(tempRecords);
            fclose(fp);
            return -1;
        }
        tempRecords[i].amount = (int)value;

        // 메모
        if (!readLine(fp, buffer, sizeof(buffer)) || strlen(buffer) >= sizeof(tempRecords[i].memo)) {
            free(tempRecords);
            fclose(fp);
            return -1;
        }
        strcpy(tempRecords[i].memo, buffer);
    }

    if (fclose(fp) != 0) {
        free(tempRecords);
        return -1;
    }

    // 모든 데이터를 정상적으로 읽은 경우에만 기존 배열에 반영
    if (count > 0) {
        memcpy(records, tempRecords, sizeof(Record) * count);
    }

    *monthlyBudget = budget;

    free(tempRecords);

    return count;
}