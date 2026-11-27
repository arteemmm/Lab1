#include <stdio.h>
#include <math.h>
double degree(double x, int deg)
{
    double resd = 1.0;
    for(int i = 1; i<=deg; i++)
        resd *= x;
    return resd;
}

double factorial(int num)
{
    double resf = 1.0;
    for(int i = 1; i<=num;i++)
        resf*=i;
    return resf;
}

int main(void)
{
    int n;
    double x;
    double result = 0.0;
    printf("Enter n and x\n");
    scanf("%d %Lf",&n,&x);
    for(int i = 0; i<=n; i++)
    { 
        double exp = (degree(-1.0,i)/factorial(2*i+1))*degree(x,2*i+1);
        result += exp;
    }

    double eps = __DBL_EPSILON__;
    double sum = 0.0;
    int k=0;
    for(int i = 0;;i++)
    {   
        double exp = (degree(-1.0,i)/factorial(2*i+1))*degree(x,2*i+1);



        double new_sum = sum + exp;

        if(fabs(new_sum - sum) <= eps);
            break;


        sum = new_sum;
        k++;
    }

    printf("%Lf\n", result);
    printf("%Lf\n",sum);
    printf("%d",k);
    return 0;
}



