#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 2500 


#define SIGN_IDX 0 //индекс знака
#define LEN_IDX  1 //индекс длины
#define NUM_START 2  //индекс начала числа


int A[MAX];
int B[MAX];
int Res[MAX];

//обнуление
void set_zero(int *n) {
    for (int i = 0; i < MAX; i++) 
    {
        n[i] = 0;
    }
    n[SIGN_IDX] = 1;
    n[LEN_IDX] = 1;
}


//строкиа в массив A
void from_string_A(char *s) {
    set_zero(A);
    if (*s == '-') 
    { 
        A[SIGN_IDX] = -1; 
        s++; 
    }

    int slen = strlen(s);
    A[LEN_IDX] = slen;
    for (int i = 0; i < slen; i++) {
        A[NUM_START + i] = s[slen - 1 - i] - '0';
    }
}

//строкиа в массив B
void from_string_B(char *s) {
    set_zero(B);
    if (*s == '-') 
    { 
        B[SIGN_IDX] = -1;
        s++; 
    }

    int slen = strlen(s);
    B[LEN_IDX] = slen;
    for (int i = 0; i < slen; i++) {
        B[NUM_START + i] = s[slen - 1 - i] - '0';
    }
}

//печать массива Res
void print_Res() {
    if (Res[SIGN_IDX] == -1 && !(Res[LEN_IDX] == 1 && Res[NUM_START] == 0)) 
    {
        printf("-");
    }
    for (int i = Res[LEN_IDX] - 1; i >= 0; i--) 
    {
        printf("%d", Res[NUM_START + i]);
    }
}

//сравнение модулей X и Y (1 если |X| > |Y|, -1 если |X| < |Y|, 0 если равны)
int compare_abs(int *x, int *y) {
    if (x[LEN_IDX] != y[LEN_IDX]) 
    {
        if (x[LEN_IDX] > y[LEN_IDX]) 
        {
            return 1;
        } else {
            return -1;
        }
    }
    for (int i = x[LEN_IDX] - 1; i >= 0; i--) 
    {
        if (x[NUM_START + i] != y[NUM_START + i]) 
        {
            if (x[NUM_START + i] > y[NUM_START + i]) 
            {
                return 1;
            } else {
                return -1;
            }
        }
    }
    return 0;
}


void sub_big();

//сложение
void add_big() {
    if (A[SIGN_IDX] == B[SIGN_IDX]) 
    {
        int temp_res[MAX];
        for (int i = 0; i < MAX; i++) temp_res[i] = 0;
        
        int carry = 0;
        int max_len;
        if (A[LEN_IDX] > B[LEN_IDX]) 
        {
            max_len = A[LEN_IDX];
        } else 
        {
            max_len = B[LEN_IDX];
        }

        for (int i = 0; i < max_len || carry; i++) 
        {
            int sum = A[NUM_START + i] + B[NUM_START + i] + carry;
            temp_res[NUM_START + i] = sum % 10;
            carry = sum / 10;
            temp_res[LEN_IDX] = i + 1;
        }
        
        temp_res[SIGN_IDX] = A[SIGN_IDX];
        for (int i = 0; i < MAX; i++) Res[i] = temp_res[i];
    } else 
    {
        B[SIGN_IDX] *= -1;
        sub_big();
        B[SIGN_IDX] *= -1; 
    }
}

//вычитание
void sub_big() {
    if (A[SIGN_IDX] == B[SIGN_IDX]) 
    {
        int temp_res[MAX];
        for (int i = 0; i < MAX; i++) temp_res[i] = 0;
        
        int cmp = compare_abs(A, B);
        
        int *greater;
        int *lesser;
        if (cmp >= 0) 
        {
            greater = A;
            lesser = B;
        } else 
        {
            greater = B;
            lesser = A;
        }
        
        int borrow = 0;
        for (int i = 0; i < greater[LEN_IDX]; i++) 
        {
            int diff = greater[NUM_START + i] - lesser[NUM_START + i] - borrow;
            if (diff < 0) 
            {
                diff += 10;
                borrow = 1;
            } else 
            {
                borrow = 0;
            }
            temp_res[NUM_START + i] = diff;
        }
        
        temp_res[LEN_IDX] = greater[LEN_IDX];
        while (temp_res[LEN_IDX] > 1 && temp_res[NUM_START + temp_res[LEN_IDX] - 1] == 0) 
        {
            temp_res[LEN_IDX]--;
        }
        

        if (cmp >= 0) 
        {
            temp_res[SIGN_IDX] = A[SIGN_IDX];
        } else 
        {
            temp_res[SIGN_IDX] = -A[SIGN_IDX];
        }
        
        if (temp_res[LEN_IDX] == 1 && temp_res[NUM_START] == 0) 
        {
            temp_res[SIGN_IDX] = 1; 
        }
        
        for (int i = 0; i < MAX; i++) Res[i] = temp_res[i];
    } else 
    {
        B[SIGN_IDX] *= -1;
        add_big();
        B[SIGN_IDX] *= -1; 
    }
}


//умножение
void mul_raw(int *x, int *y) {
    int temp[MAX]; 
    for (int i = 0; i < MAX; i++) temp[i] = 0;
    
    if (x[SIGN_IDX] == y[SIGN_IDX]) 
    {
        temp[SIGN_IDX] = 1;
    } else 
    {
        temp[SIGN_IDX] = -1;
    }
    
    temp[LEN_IDX] = 1;

    for (int i = 0; i < x[LEN_IDX]; i++) 
    {
        int carry = 0;
        for (int j = 0; j < y[LEN_IDX] || carry; j++) 
        {
            long long cur = temp[NUM_START + i + j] + (long long)x[NUM_START + i] * y[NUM_START + j] + carry;
            temp[NUM_START + i + j] = cur % 10;
            carry = cur / 10;
            if (i + j >= temp[LEN_IDX]) 
            {
                temp[LEN_IDX] = i + j + 1;
            }
        }
    }
    while (temp[LEN_IDX] > 1 && temp[NUM_START + temp[LEN_IDX] - 1] == 0) 
    {
        temp[LEN_IDX]--;
    }
    if (temp[LEN_IDX] == 1 && temp[NUM_START] == 0) temp[SIGN_IDX] = 1;
    for (int i = 0; i < MAX; i++) Res[i] = temp[i];
}

//степень
void power_big(int exp) {
    set_zero(Res);
    Res[NUM_START] = 1; 

    for (int i = 0; i < exp; i++) 
    {
        mul_raw(A,Res); 
    }
}

//фактариал
void factorial_big(int num) {
    set_zero(Res);
    Res[NUM_START] = 1; 

    for (int i = 2; i <= num; i++) 
    {
        set_zero(B);
        int temp_i = i;
        int idx = 0;
        while (temp_i > 0) 
        {
            B[NUM_START + idx] = temp_i % 10;
            temp_i /= 10;
            idx++;
        }
        B[LEN_IDX] = idx;

        mul_raw(B,Res); 
    }
}

//сумма диапазона
void sum_range_big() {
    int total_sum[MAX];
    for (int i = 0; i < MAX; i++) total_sum[i] = 0;
    total_sum[SIGN_IDX] = 1;
    total_sum[LEN_IDX] = 1;

    while (compare_abs(A, B) <= 0 || A[SIGN_IDX] != B[SIGN_IDX]) 
    {
        if (A[SIGN_IDX] == B[SIGN_IDX] && compare_abs(A, B) > 0) 
        {
            break;
        }

        int saved_B[MAX];
        for (int i = 0; i < MAX; i++) saved_B[i] = B[i]; 
        
        for (int i = 0; i < MAX; i++) B[i] = total_sum[i]; 
        add_big(); 
        for (int i = 0; i < MAX; i++) total_sum[i] = Res[i]; 

        set_zero(B);
        B[NUM_START] = 1;
        B[LEN_IDX] = 1;

        add_big();   
        for (int i = 0; i < MAX; i++) A[i] = Res[i]; 

        for (int i = 0; i < MAX; i++) B[i] = saved_B[i];
    }

    for (int i = 0; i < MAX; i++) Res[i] = total_sum[i];
}

int main() {
    char str1[1005], str2[1005];
    int choice, num;


    while (1) 
    {
        printf("1. Сложение\n");
        printf("2. Вычитание\n");
        printf("3. Умножение\n");
        printf("4. Степень\n");
        printf("5. Факториал\n");
        printf("6. Сумма диапазона\n");
        printf("0. Выход\n");
        printf("Выберите действие: ");
        
        if (scanf("%d", &choice) != 1 || choice == 0) 
        {
            break;
        }

        if (choice == 1) 
        {
            printf("Число A: "); scanf("%1000s", str1);
            printf("Число B: "); scanf("%1000s", str2);
            from_string_A(str1); from_string_B(str2);
            add_big();
            printf("Ответ: "); print_Res(); printf("\n");
        }
        else if (choice == 2) 
        {
            printf("Число A: "); scanf("%1000s", str1);
            printf("Число B: "); scanf("%1000s", str2);
            from_string_A(str1); from_string_B(str2);
            sub_big();
            printf("Ответ: "); print_Res(); printf("\n");
        }
        else if (choice == 3) 
        {
            printf("Число A: "); scanf("%1000s", str1);
            printf("Число B: "); scanf("%1000s", str2);
            from_string_A(str1); from_string_B(str2);
            mul_raw(A, B); 
            printf("Ответ: "); print_Res(); printf("\n");
        }
        else if (choice == 4) 
        {
            printf("Основание A: "); scanf("%1000s", str1);
            printf("Степень (обычное число): "); scanf("%d", &num);
            from_string_A(str1);
            power_big(num);
            printf("Ответ: "); print_Res(); printf("\n");
        }
        else if (choice == 5) 
        {
            printf("Введите число N: "); scanf("%d", &num);
            factorial_big(num);
            printf("Ответ: "); print_Res(); printf("\n");
        }
        else if (choice == 6) 
        {
            printf("Старт A: "); scanf("%1000s", str1);
            printf("Конец B: "); scanf("%1000s", str2);
            from_string_A(str1); from_string_B(str2);
            sum_range_big();
            printf("Ответ: "); print_Res(); printf("\n");
        }
    }
    return 0;
}