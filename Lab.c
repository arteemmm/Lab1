#include <stdio.h>



void print_signed_char(void)
{
    unsigned char umax = (unsigned char)-1;
    signed char   max  = (signed char)(umax / 2);
    signed char   min  = (signed char)(max + 1);
    printf("signed char: min=%d, max=%d\n", min, max);
}

void print_unsigned_char(void)
{
    unsigned char max = (unsigned char)-1;
    printf(" unsigned char: min=0, max=%d\n\n", max);
}



void print_signed_int(void)
{
    unsigned int umax = (unsigned int)-1;
    int          max  = (int)(umax / 2);
    int          min  = (int)(max + 1);
    printf("signed int: min=%d, max=%d\n", min, max);
}

void print_unsigned_int(void)
{
    unsigned int max = (unsigned int)-1;
    printf(" unsigned int: min=0, max=%u\n\n", max);
}




void print_signed_short(void)
{
    unsigned short umax = (unsigned short)-1;
    short          max  = (short)(umax / 2);
    short          min  = (short)(max + 1);
    printf("signed short: min=%hd, max=%hd\n", min, max);
}

void print_unsigned_short(void)
{
    unsigned short max = (unsigned short)-1;
    printf(" unsigned short: min=0, max=%hu\n\n", max);
}



void print_signed_long(void)
{
    unsigned long umax = (unsigned long)-1;
    long          max  = (long)(umax / 2);
    long          min  = (long)(max + 1);
    printf("signed long: min=%ld, max=%ld\n", min, max);
}

void print_unsigned_long(void)
{
    unsigned long max = (unsigned long)-1;
    printf(" unsigned long: min=0, max=%lu\n", max);
}



void main(void)
{
    print_signed_char();
    print_unsigned_char();
    
    print_signed_int();
    print_unsigned_int();

    print_signed_short();
    print_unsigned_short();

    print_signed_long();
    print_unsigned_long();

}