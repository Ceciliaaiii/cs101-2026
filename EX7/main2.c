#include <stdio.h>
#include <string.h>

#define BOOK_COUNT 6
#define TITLE_LEN  64

typedef struct Books {
    int  id;
    int  price;
    char title[TITLE_LEN];
} book_t;

/* 計算並輸出所有書籍總價 */
void total_price(const book_t books[], int n)
{
    int i, sum = 0;
    for (i = 0; i < n; i++)
        sum += books[i].price;
    printf("Total price: %d\n", sum);
}

/* 輸出書籍資料 */
void list_books(const book_t books[], int n)
{
    int i;
    printf("%-4s %-6s %s\n", "Id", "Price", "Title");
    for (i = 0; i < n; i++)
        printf("%-4d %-6d %s\n", books[i].id, books[i].price, books[i].title);
}

int main(void)
{
    book_t books[BOOK_COUNT] = {
        {1, 1000, "All the Light We Cannot See"},
        {2,  300, "The 38 Letters from J.D. Rockefeller to his son"},
        {3, 1000, "The Ballad of Songbirds and Snakes"},
        {4,  550, "Killers of the Flower Moon"},
        {5,  870, "Elon Musk"},
        {6, 1344, "Milk and Honey 12-Month 2024"}
    };
    book_t read_back[BOOK_COUNT];
    FILE *fp;

    /* 寫入 Book.bin */
    fp = fopen("Book.bin", "wb");
    if (fp == NULL) {
        printf("無法開啟 Book.bin\n");
        return 1;
    }
    fwrite(books, sizeof(book_t), BOOK_COUNT, fp);
    fclose(fp);

    /* 從 Book.bin 讀回 */
    fp = fopen("Book.bin", "rb");
    if (fp == NULL) {
        printf("無法讀取 Book.bin\n");
        return 1;
    }
    if (fread(read_back, sizeof(book_t), BOOK_COUNT, fp) != BOOK_COUNT) {
        printf("讀取 Book.bin 失敗\n");
        fclose(fp);
        return 1;
    }
    fclose(fp);

    list_books(read_back, BOOK_COUNT);
    total_price(read_back, BOOK_COUNT);
    return 0;
}
