#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_COUNT 7     /* 每組 7 個數字 */
#define MAX_NUM   69    /* 數字範圍 01 ~ 69 */
#define MAX_SETS  5     /* 最多 5 組 */

static int cmp_int(const void *a, const void *b)
{
    return *(const int *)a - *(const int *)b;
}

/* 產生一組不重複的七個數字：前六個由小到大，第七個為特別號 */
static void gen_one_set(int set[NUM_COUNT])
{
    int used[MAX_NUM + 1] = {0};
    int i = 0, r;

    while (i < NUM_COUNT) {
        r = rand() % MAX_NUM + 1;
        if (!used[r]) {
            used[r] = 1;
            set[i++] = r;
        }
    }
    qsort(set, NUM_COUNT - 1, sizeof(int), cmp_int);
}

int main(void)
{
    int n, i, j;
    int sets[MAX_SETS][NUM_COUNT];
    time_t now;
    char *time_str;
    FILE *fp;

    srand((unsigned int)time(NULL));

    printf("歡迎光臨長庚樂透彩購買機台\n");
    printf("請問您要買幾組樂透彩：");
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX_SETS) {
        printf("輸入錯誤，請輸入 1 ~ %d 之間的整數！\n", MAX_SETS);
        return 1;
    }

    for (i = 0; i < n; i++)
        gen_one_set(sets[i]);

    fp = fopen("lotto.txt", "w");
    if (fp == NULL) {
        printf("無法開啟 lotto.txt\n");
        return 1;
    }

    now = time(NULL);
    time_str = ctime(&now);          /* 例如 "Wed Mar  2 14:12:47 2022\n" */

    fprintf(fp, "========= lotto649 =========\n");
    fprintf(fp, "= %.24s =\n", time_str);

    for (i = 0; i < MAX_SETS; i++) {
        fprintf(fp, "[%d]:", i + 1);
        for (j = 0; j < NUM_COUNT; j++) {
            if (i < n)
                fprintf(fp, " %02d", sets[i][j]);
            else
                fprintf(fp, " --");
        }
        fprintf(fp, "\n");
    }
    fprintf(fp, "========= csie@CGU =========\n");
    fclose(fp);

    printf("以為您購買的 %d 組樂透組合輸出至 lotto.txt\n", n);
    return 0;
}
