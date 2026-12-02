#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TITLE 100

struct Book {
    int id;
    char title[MAX_TITLE];
    float price;
    int quantity;
};

struct Book *allocateBooks(int n) {
    if (n <= 0) {
        return NULL;
    }
    struct Book *books = (struct Book *)malloc((size_t)n * sizeof(struct Book));
    return books;
}

void inputBooks(struct Book *books, int n) {
    for (int i = 0; i < n; i++) {
        printf("\nBook %d:\n", i + 1);

        printf("ID: ");
        scanf("%d", &books[i].id);
        getchar(); // consume trailing newline before fgets

        printf("Title: ");
        if (fgets(books[i].title, MAX_TITLE, stdin) != NULL) {
            size_t len = strlen(books[i].title);
            if (len > 0 && books[i].title[len - 1] == '\n') {
                books[i].title[len - 1] = '\0';
            }
        }

        printf("Price: ");
        scanf("%f", &books[i].price);

        printf("Quantity: ");
        scanf("%d", &books[i].quantity);
    }
}

void displayBooks(struct Book *books, int n) {
    printf("\n%-8s %-30s %-12s %-8s\n", "ID", "Title", "Price", "Qty");
    printf("--------------------------------------------------------------\n");
    for (int i = 0; i < n; i++) {
        printf("%-8d %-30s %-12.2f %-8d\n",
               books[i].id,
               books[i].title,
               books[i].price,
               books[i].quantity);
    }
}

float calculateTotalValue(struct Book *books, int n) {
    float total = 0.0f;
    for (int i = 0; i < n; i++) {
        total += books[i].price * (float)books[i].quantity;
    }
    return total;
}

int findMostExpensive(struct Book *books, int n) {
    int maxIndex = 0;
    for (int i = 1; i < n; i++) {
        if (books[i].price > books[maxIndex].price) {
            maxIndex = i;
        }
    }
    return maxIndex;
}

float calculateMedianPrice(struct Book *books, int n) {
    float *tempPrices = (float *)malloc((size_t)n * sizeof(float));
    if (tempPrices == NULL) {
        fprintf(stderr, "Error: Memory allocation failed for median calculation.\n");
        return 0.0f;
    }

    for (int i = 0; i < n; i++) {
        tempPrices[i] = books[i].price;
    }

    // Sort temporary copy in ascending order
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (tempPrices[j] > tempPrices[j + 1]) {
                float swap = tempPrices[j];
                tempPrices[j] = tempPrices[j + 1];
                tempPrices[j + 1] = swap;
            }
        }
    }

    float median;
    if (n % 2 != 0) {
        median = tempPrices[n / 2];
    } else {
        median = (tempPrices[(n / 2) - 1] + tempPrices[n / 2]) / 2.0f;
    }

    free(tempPrices);
    return median;
}

float calculateReorderCost(struct Book *books, int n, int *reorderCount) {
    *reorderCount = 0;
    float totalReorderCost = 0.0f;

    printf("\nReorder report (stock below 5, restock to 10 copies):\n");

    for (int i = 0; i < n; i++) {
        if (books[i].quantity < 5) {
            int copiesToOrder = 10 - books[i].quantity;
            float orderCost = (float)copiesToOrder * (books[i].price * 0.80f);

            printf("%s - order %d copies - Rs. %.2f\n",
                   books[i].title,
                   copiesToOrder,
                   orderCost);

            (*reorderCount)++;
            totalReorderCost += orderCost;
        }
    }

    if (*reorderCount == 0) {
        printf("No books need to be reordered.\n");
    }

    return totalReorderCost;
}

int main(void) {
    int n = 0;

    do {
        printf("Number of books: ");
        if (scanf("%d", &n) != 1) {
            // Clear invalid non-numeric input
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
            n = 0;
        }
        if (n <= 0) {
            printf("Invalid input. Number of books must be greater than 0.\n");
        }
    } while (n <= 0);

    struct Book *books = allocateBooks(n);
    if (books == NULL) {
        fprintf(stderr, "Error: Memory allocation failed.\n");
        return 1;
    }

    inputBooks(books, n);
    displayBooks(books, n);

    float totalValue = calculateTotalValue(books, n);
    int expensiveIdx = findMostExpensive(books, n);
    float medianPrice = calculateMedianPrice(books, n);

    printf("\nTotal inventory value: Rs. %.2f\n", totalValue);
    printf("Most expensive book: %s (Rs. %.2f)\n",
           books[expensiveIdx].title,
           books[expensiveIdx].price);
    printf("Median price: Rs. %.2f\n", medianPrice);

    int reorderCount = 0;
    float totalReorderCost = calculateReorderCost(books, n, &reorderCount);

    if (reorderCount > 0) {
        printf("Books to reorder: %d\n", reorderCount);
        printf("Total reorder cost: Rs. %.2f\n", totalReorderCost);
    }

    free(books);
    return 0;
}
