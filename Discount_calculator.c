#include <stdio.h>
#include <string.h>

int main() {
    char itemNames[30][35];
    float itemPrices[30];
    float itemDiscPct[30];
    int itemCount = 0;

    char coupons[5][20] = {"SAVE10", "FIRST20", "WELCOME5", "VIP15", "STUDENT10"};
    float couponDiscPct[5] = {10.0f, 20.0f, 5.0f, 15.0f, 10.0f};

    printf("How many items (max 30)? ");
    scanf("%d", &itemCount);
    getchar(); // eat leftover newline

    if (itemCount <= 0 || itemCount > 30) {
        printf("Invalid item count!\n");
        return 0;
    }

    
    for (int i = 0; i < itemCount; i++) {
        printf("\n--- Item %d ---\n", i + 1);
        printf("Name: ");
        fgets(itemNames[i], 35, stdin);
        itemNames[i][strcspn(itemNames[i], "\n")] = '\0';  

        printf("Price: ");
        scanf("%f", &itemPrices[i]);
        if (itemPrices[i] < 0) {
            printf("Price cannot be negative. Setting to 0.\n");
            itemPrices[i] = 0;
        }

        printf("Discount %% (0-100): ");
        scanf("%f", &itemDiscPct[i]);
        if (itemDiscPct[i] < 0) itemDiscPct[i] = 0;
        if (itemDiscPct[i] > 100) itemDiscPct[i] = 100;

        getchar(); 
    }

    
    char choice;
    printf("\nUpdate any item's price or discount? (y/n): ");
    scanf(" %c", &choice);
    if (choice == 'y' || choice == 'Y') {
        int idx;
        printf("Enter item number (1 to %d): ", itemCount);
        scanf("%d", &idx);
        if (idx >= 1 && idx <= itemCount) {
            printf("New price: ");
            scanf("%f", &itemPrices[idx - 1]);
            if (itemPrices[idx - 1] < 0) itemPrices[idx - 1] = 0;

            printf("New discount %% (0-100): ");
            scanf("%f", &itemDiscPct[idx - 1]);
            if (itemDiscPct[idx - 1] < 0) itemDiscPct[idx - 1] = 0;
            if (itemDiscPct[idx - 1] > 100) itemDiscPct[idx - 1] = 100;
        } else {
            printf("Invalid item number.\n");
        }
    }
    getchar();

    float originalTotal = 0.0f;
    float discountedTotal = 0.0f;
    float discountedUnit[30];

    int maxIdx = 0;
    int minIdx = 0;

    printf("\nItem\t\tOrig\tDisc%%\tAfter Disc\n");
    for (int i = 0; i < itemCount; i++) {
        discountedUnit[i] = itemPrices[i] * (1.0f - itemDiscPct[i] / 100.0f);
        originalTotal += itemPrices[i];
        discountedTotal += discountedUnit[i];

        if (discountedUnit[i] > discountedUnit[maxIdx]) maxIdx = i;
        if (discountedUnit[i] < discountedUnit[minIdx]) minIdx = i;

        printf("%-15s %.2f\t%.1f\t%.2f\n",
               itemNames[i], itemPrices[i], itemDiscPct[i], discountedUnit[i]);
    }

    printf("\nMost expensive item (after discount): %s (%.2f)\n",
           itemNames[maxIdx], discountedUnit[maxIdx]);
    printf("Least expensive item (after discount): %s (%.2f)\n",
           itemNames[minIdx], discountedUnit[minIdx]);

    
    char enteredCoupon[20];
    printf("\nEnter coupon code (or press Enter to skip): ");
    fgets(enteredCoupon, 20, stdin);
    enteredCoupon[strcspn(enteredCoupon, "\n")] = '\0';

    float extraDisc = 0.0f;
    int found = 0;

    if (strlen(enteredCoupon) > 0) {
        for (int i = 0; i < 5; i++) {
            if (strcmp(enteredCoupon, coupons[i]) == 0) {
                extraDisc = couponDiscPct[i];
                found = 1;
                break;
            }
        }
        if (found) {
            printf("Coupon applied! Extra %.1f%% off.\n", extraDisc);
        } else {
            printf("Invalid coupon code! No extra discount applied.\n");
        }
    }

    float couponDiscountAmt = discountedTotal * (extraDisc / 100.0f);
    float finalPrice = discountedTotal - couponDiscountAmt;
    float totalSavings = originalTotal - finalPrice;

    printf("\n--- Bill Summary ---\n");
    printf("Original Total:       %.2f\n", originalTotal);
    printf("After Item Discounts: %.2f\n", discountedTotal);
    printf("Coupon Savings:       %.2f\n", couponDiscountAmt);
    printf("Total Savings:        %.2f\n", totalSavings);
    printf("Final Price:          %.2f\n", finalPrice);

    return 0;
}