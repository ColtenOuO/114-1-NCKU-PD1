#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <string.h>
int main() {

    while(1) {
        int opt;
        int input_count;
        printf("=================================\n");
        printf("Welcome IVE to NCKU CSIE!\n");
        printf("=================================\n");
        printf("1: Photocard Lucky Draw\n");
        printf("2: Album Sales\n");
        printf("3: Prize Claim System\n");
        printf("4: Calculator\n");
        printf("5: Exit\n");
        printf("please choose your operation: ");
        input_count = scanf("%d", &opt);
        while(getchar() != '\n');
        if( input_count != 1 ) {
            printf("[Error]: Option is invalid.\n");
            continue;
        }
        else {
            if( opt < 1 || opt > 5 ) {
                printf("[Error]: Option is invalid.\n");
                continue;
            }
        }

        if( opt == 1 ) {
            printf("please input N: ");
            int n;
            input_count = scanf("%d", &n);
            while(getchar() != '\n');
            
            if( input_count != 1 ) {
                printf("[Error]: Input is invalid.\n");
                continue;
            }

            int num = n + (1 << 12);

            if( num % 6 == 0 ) printf("Yujin\n");
            if( num % 6 == 1 ) printf("Wonyoung\n");
            if( num % 6 == 2 ) printf("Liz\n");
            if( num % 6 == 3 ) printf("Gaeul\n");
            if( num % 6 == 4 ) printf("Rei\n");
            if( num % 6 == 5 ) printf("Leeseo\n");
        }
        if( opt == 2 ) {
            printf("please input album quantities in the format: \"number,number,number\": ");
            char input_line[100];
            fgets(input_line, sizeof(input_line), stdin);
            
            // Remove newline character
            int len = strlen(input_line);
            if (len > 0 && input_line[len-1] == '\n') {
                input_line[len-1] = '\0';
            }
            
            int num1, num2, num3;
            char extra;
            input_count = sscanf(input_line, "\"%d,%d,%d\"%c", &num1, &num2, &num3, &extra);

            if( input_count != 3 ) {
                printf("[Error]: Input is invalid.\n");
                continue;
            }
            else {
                if( num1 > 5 || num2 > 5 || num3 > 5 ) {
                    int check = 0;
                    printf("[Error]: You cannot purchase more than 5 albums.(");
                    if( num1 > 5 ) printf("IVE EMPATHY"), check = 1;
                    if( num2 > 5 ) {
                        if( check == 1 ) printf(",");
                        printf("IVE SECRET");
                        check = 1;
                    }
                    if( num3 > 5 ) {
                        if( check == 1 ) printf(",");
                        printf("Be Alright");
                        check = 1;
                    }
                    printf(")\n");
                    continue;
                }
                else {
                    int total = num1 * 600 + num2 * 800 + num3 * 750;
                    printf("total price: %d\n", total);
                }
            }
        }
        if( opt == 3 ) {
            printf("Please input the 5 winning numbers: ");
            int num1,num2,num3,num4,num5;
            input_count = scanf("%d%d%d%d%d", &num1, &num2, &num3 ,&num4, &num5);
            while(getchar() != '\n');
            
            if( input_count != 5 ) {
                printf("[Error]: Input is invalid.\n");
                continue;
            }

            printf("Please input your 5 numbers (DIVE's numbers): ");
            int dive1, dive2, dive3, dive4, dive5;
            input_count = scanf("%d%d%d%d%d", &dive1, &dive2, &dive3 ,&dive4, &dive5);
            while(getchar() != '\n');
            
            if( input_count != 5 ) {
                printf("[Error]: Input is invalid.\n");
                continue;
            }

            int odd1 = 0, odd2 = 0, total1 = 0, total2 = 0, mx = 0, total_win = 0;
            if( num1 % 2 != 0 ) odd1++;
            if( num2 % 2 != 0 ) odd1++;
            if( num3 % 2 != 0 ) odd1++;
            if( num4 % 2 != 0 ) odd1++;
            if( num5 % 2 != 0 ) odd1++;

            if( dive1 % 2 != 0 ) odd2++;
            if( dive2 % 2 != 0 ) odd2++;
            if( dive3 % 2 != 0 ) odd2++;
            if( dive4 % 2 != 0 ) odd2++;
            if( dive5 % 2 != 0 ) odd2++;

            total1 = num1 + num2 + num3 + num4 + num5;
            total2 = dive1 + dive2 + dive3 + dive4 + dive5;

            if( total1 > total2 ) mx = 150, total_win += 150;
            if( odd1 == odd2 ) mx = 300, total_win += 300;

            int prime = 5;
            for(int i=2;i<dive1;i++) {
                if( dive1 % i == 0 ) {
                    prime--;
                    break;
                }
            }
            for(int i=2;i<dive2;i++) {
                if( dive2 % i == 0 ) {
                    prime--;
                    break;
                }
            }
            for(int i=2;i<dive3;i++) {
                if( dive3 % i == 0 ) {
                    prime--;
                    break;
                }
            }
            for(int i=2;i<dive4;i++) {
                if( dive4 % i == 0 ) {
                    prime--;
                    break;
                }
            }
            for(int i=2;i<dive5;i++) {
                if( dive5 % i == 0 ) {
                    prime--;
                    break;
                }
            }

            if( dive1 < 0 ) prime--;
            if( dive2 < 0 ) prime--;
            if( dive3 < 0 ) prime--;
            if( dive4 < 0 ) prime--;
            if( dive5 < 0 ) prime--;

            if( prime >= 2 ) {
                mx = 500;
                total_win += 500;
            }

            int neg = 0;
            if( dive1 < 0 ) neg = 1;
            if( dive2 < 0 ) neg = 1;
            if( dive3 < 0 ) neg = 1;
            if( dive4 < 0 ) neg = 1;
            if( dive5 < 0 ) neg = 1;

            if( neg == 0 ) {
                printf("total win: %d\n", total_win);
            }
            else {
                printf("total win: %d\n", mx);
            }
        }
        if( opt == 4 ) {
            long long a,b;
            printf("please input (a): ");
            input_count = scanf("%lld", &a);
            while(getchar() != '\n');
            
            if( input_count != 1 ) {
                printf("[Error]: Input is invalid.\n");
                continue;
            }
            
            printf("please input (b): ");
            input_count = scanf("%lld", &b);
            while(getchar() != '\n');
            
            if( input_count != 1 ) {
                printf("[Error]: Input is invalid.\n");
                continue;
            }

            unsigned long long c = llabs(a), d = llabs(b);
            if( a == LLONG_MIN && b == LLONG_MIN ) {
                printf("result: -18446744073709551616\n");
            }
            else if( a < 0 && b < 0 ) {
                printf("result: -%llu\n", c + d);
            }
            else if( a > 0 && b > 0 ) {
                printf("result: %llu\n", c + d);
            }
            else {
                printf("result: %lld\n", a + b);
            }
        }
        if( opt == 5 ) {
            break;
        }
    }

    return 0;
}