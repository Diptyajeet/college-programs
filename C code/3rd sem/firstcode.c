// ! This for important message.
//* this is for alternate code
//? This is for alternate line.
//// this for not true thing.
// todo:some error in code
//!  This is all basic C program

//program:converting temperature from c to f.
/*#include<stdio.h>
int main()
{
    float f,c;
    printf("Enter the temperature in c:");
    scanf("%f",&c);
    f=((9/5)*c)+32;
    printf("Temparature in f:%f",f);
    return 0;
}*/
//program:simple interest.
/*#include<stdio.h>

int main()
{
    int p,t;
    float r,simple_interest;
    printf("Enter the all elements:");
    scanf("%d %d %f",&p,&t,&r);
    simple_interest=(p*r*t)/100;
    printf("simple interest:%f",simple_interest);
    
    return 0;
}*/
//program:printing two numbers
/*#include <stdio.h>

int main() {
    int num1, num2;

    printf("Enter two integers: ");
    scanf("%d %d", &num1, &num2);

    printf("You entered:\n %d and %d", num1, num2);

    return 0;
}*/
//program:calculating circle area and volume
/*#include<stdio.h>

int main()
{
    int radius,height;
    float area,volume;
    printf("Enter the required circle data:");
    scanf("%d %d",&radius,&height);
    area=3.14*radius*radius;
    volume=3.14*radius*radius*height;
    printf("circle area is:%f \n circle volume is:%f",area,volume);

    return 0;
}*/
//program:converting temperature from c to f.
/*#include<stdio.h>

int main()
{
    float c,f;
    printf("Enter the temparature in c:");
    scanf("%f",&c);
    f=((9.0/5.0)*c)+32;
    printf("Required temperature in f:%f",f);
    return 0;
}*/
//program:simple interest.
/*#include<stdio.h>

int main()
{
    int p,t;
    float si,r;
    
    printf("Enter the primary value and Enter the time: and Enter the rate of interest:");
    scanf("%d\n %d\n %f",&p,&t,&r);
    si=(p*r*t)/100;
    printf("\nso the simple interest is:%f",si);
    return 0;
}*/
//program:printing floating integer
/*#include<stdio.h>

int main()
{
    float a=3.0/8-2;
    printf("printing a is:%f",a);
    return 0;
}*/
//program:finding a number divisible or not.
/*#include<stdio.h>

int main()
{
    int a;
    printf("Enter the number:");
    scanf("%d",&a);
    int b=a%96;
    if(b==0)
      printf("a is divisible by 96.");
    else
      printf("a is not divisible by 96.");
    return 0;
}*/
//program:evaluate equation
/*#include<stdio.h>

int main()
{
    int x=2,y=3,z=3,k=1;
    float D;
    D=3*x/y-z+k;
    printf("evaluation of equation is:%f",D);
    return 0;
}*/
//program:printing float integer
/*#include<stdio.h>

int main()
{
    float a=3.0+1;
    printf("%f",a);
    return 0;
}*/
//program:checking a student whether pass or fail.
/*#include<stdio.h>

int main()
{
    float marks1,marks2,marks3;

    printf("Enter all 3 subjects marks:");
    scanf("%f %f %f",&marks1,&marks2,&marks3);
    printf("all 3 subjects respected numbers:\nmarks1:%f\nmarks2:%f\nmarks3:%f\n",marks1,marks2,marks3);

    if(marks1<33 || marks2<33 || marks3<33)
       printf("you are failed");
    else if((marks1+marks3+marks2)/3<40)
       printf("you are also failed:%f",(marks1+marks3+marks2)/3);
    else
       printf("you have passed successfully:%f(Respect++)",(marks1+marks3+marks2)/3);

    return 0;
}*/
//program:find out a person's taxable amount.
/*#include<stdio.h>

int main()
{
    int income;
    float tax=0;
    printf("Enter your taxable annual income:");
    scanf("%d",&income);

    if(income<=250000)
      tax=0;
    else if(income>250000 && income<=500000)
      tax=0.05*(income-250000);
    else if(income>500000 && income<=1000000)
      tax=0.05*(500000-250000)+0.2*(income-500000);
    else
      tax=0.05*(500000-250000)+0.2*(1000000-500000)+0.3*(income-1000000);
      printf("your taxable amount:%f",tax);
    return 0;
}*/
//program:leap year or not?
/*#include<stdio.h>

int main()
{
    int year;
    printf("Enter the year for checking:");
    scanf("%d",&year);
    if((year%4==0 && year%100!=0) || year%400==0)
      printf("%d year is leap-year.",year);
    else
      printf("%d year is not leap-year.",year);
    return 0;
}*/
//program:uppercase or lowercase
/*#include<stdio.h>

int main()
{
    char ch;
    printf("Enter your alphabet:");
    scanf("%c",&ch);
    printf("Entered alphabet value is %d\n",ch);
    if(ch>=97 && ch<=122)
      printf("entered alphabet is lowercase.");
    else
      printf("Entered alphabet is uppercase.");
    return 0;
}*/
//program:greatest among 4 numbers
/*#include<stdio.h>

int main()
{
    int a,b,c,d;
    printf("Enter any 4 numbers:");
    scanf("%d %d %d %d",&a,&b,&c,&d);
    printf("4 numbers are:\na=%d\nb=%d\nc=%d\nd=%d\n",a,b,c,d);

    if(a>b && a>c && a>d)
      printf("%d is the greatest among all 4 numbers. ",a);
    else if (b>a && b>c && b>d)
      printf("%d is the greatest among all 4 numbers." ,b);
    else if(c>b && c>a && c>d)
      printf("%d is the greatest among all 4 numbers. ",c);
    else
      printf("%d is the greatest among all 4 numbers. ",d);

    return 0;
}*/
//* Alternate code for greatest among 4 numbers.
/*#include <stdio.h>

int main() {
    int num1, num2, num3, num4, greatest;

    // Input 4 numbers
    printf("Enter four numbers: ");
    scanf("%d %d %d %d", &num1, &num2, &num3, &num4);

    // Assume the first number is the greatest
    greatest = num1;

    // Compare with the second number
    if (num2 > greatest) {
        greatest = num2;
    }

    // Compare with the third number
    if (num3 > greatest) {
        greatest = num3;
    }

    // Compare with the fourth number
    if (num4 > greatest) {
        greatest = num4;
    }

    // Print the greatest number
    printf("The greatest number is: %d\n", greatest);

    return 0;
}
*/
//program:Marking grade problem
/*#include<stdio.h>

int main()
{
  int marks,grade;
  
  printf("Enter your subject marks:");
  scanf("%d",&marks);

  if(marks<=100 && marks>=90)
    grade='A';
  else if(marks<=90 && marks>=80)
    grade='B';
  else if(marks<=80 && marks>=70)
    grade='C';
  else if(marks<=70 && marks>=60)
    grade='D';
  else if(marks<=60 && marks>=40)
    grade='E';
  else
    grade='F';
  printf("your grade is:%c",grade);
  return 0;
}*/
//program:Multiplication Table
/*#include<stdio.h>

int main()
{
  int n;
  printf("Enter the number for multiplication table:");
  scanf("%d",&n);

  for (int i = 0; i <=15; i++)
  {
    printf("%dx%d=%d\n",n,i,n*i);
  }
  
  return 0;
}*/
//program:multiplication table in reverse
/*#include<stdio.h>

int main()
{
  int n;
  printf("Enter the number for reversed multiplication table:");
  scanf("%d",&n);

  for (int i = 15; i >=0; i--)
  {
    printf("%dx%d=%d\n",n,i,n*i);
  }
  
  return 0;
}*/
//program:sum of first ten natural numbers
/*#include<stdio.h>

int main()
{
  int i,sum=0,n;
  printf("Enter a natural number:");
  scanf("%d",&i);
  n=(i+10);
  while(i<n)
{
      //sum+=i;
    sum=sum+i;
    i++;
}
printf("the sum of first ten natural numbers are:%d",sum);
  return 0;
}*/

//program:sum of first ten natural numbers using "for" and "Do-while"loop.
/*#include<stdio.h>

int main()
{
  int i,sumforloop=0,n;
  printf("Enter the number for getting sum in for loop:");
  scanf("%d",&i);
  n=(i+10);
  for ( i ; i < n; i++)
  {
   sumforloop+=i;
  }
  printf("The inputted number first of 10 natural numbers sum  using for loop:%d\n",sumforloop);
  
  int j,sumdowhile=0,x;
  printf("\nEnter the number for getting sum in Do While loop:");
  scanf("%d",&j);
  x=(j+15);
  do{
    sumdowhile+=j;
    j++;
  }while(j<x);

  printf("The inputted number first of 10 natural numbers sum  using Do while loop:%d\n",sumdowhile);
  return 0;
}*/

//program:calculate the sum of the numbers occurring in the multiplication table 
/*#include<stdio.h>

int main()
{
  int i,j,sum=0,n;
  printf("enter the required number for multiplication table:");
  scanf("%d",&i);
  printf("\nEnter the number:");
  scanf("%d",&j);
  n=(i+10);
  for ( i; i <n; i++)
  {
    //sum+=(i*j);
    sum=sum+(i*j);
  }
  printf("\nThe sum of the table of j is %d",sum);
  
  return 0;
}*/

//program: calculate the factorial of a given number using a for loop
/*#include<stdio.h>

int main()
{
  int product=1,n;
  printf("Enter the number for factorial:");
  scanf("%d",&n);
  for (int i = 1; i <= n; i++)
  {
    //product*=i;
    product=product*i;
  }
  printf("The product of the factorial is:%d",product);
  return 0;
}*/

//program:Repeat 8 using while loop.
/* #include<stdio.h>

int main()
{
  int product=1,n,i=1;
  printf("Enter the number for factorial:");
  scanf("%d",&n);

  while (i<=n)
  {
    //? product=product*i;
    product*=i;
    i++;
  }
  printf("The product of %d the factorial is:%d",n,product);
  return 0;
}*/

//program: a program to check whether a given number is prime or not using loops.
/*#include<stdio.h>

int main()
{
  int n,not_prime=0;
  printf("enter any number for checking:");
  scanf("%d",&n);
  for (int i = 2; i < n; i++)
  {
    //? we have to use n!=2 for input n=2,because n is prime number.
    if(n%i==0 && n!=2 && n==0)
    {
      not_prime=1;
      break;
    }
    }
  if(not_prime)
    printf("%d is not prime number",n);
  else if(n<=1)
    printf("%d is not prime number",n);
  else
    printf("%d is prime number",n);
  
  return 0;
}*/
//program:a program to check whether a given number is prime or not using other loops.
/*#include<stdio.h>

//*This is using while loop
int main()
{
  int i=2,n,not_prime=0;
  printf("Enter the number for checked:");
  scanf("%d",&n);
  while (i<n)
  {
    if (n%i==0 && n!=2)
    {
      not_prime=1;
      break;
    }
    i++;
  }
  if (not_prime)
  {
    printf("%d is not prime number\n",n);
  }
  else if(n<=1)
    printf("%d is not prime number\n",n);
  else
    printf("%d is prime number\n",n);

//* this is using do while loop.
    int j=2,m,Not_prime=0;
    printf("Enter the number for checked:");
    scanf("%d",&m);
    do
    {
       if (m%j==0 && m!=2)
    {
      Not_prime=1;
      break;
    }
    j++;
    } while (j<m);
    if (Not_prime)
  {
    printf("%d is not prime number\n",m);
  }
  else if(n<=1)
    printf("%d is not prime number\n",m);
  else
    printf("%d is prime number\n",m);

  return 0;
}*/
//program:a program using function to find average of three numbers.
/*#include<stdio.h>

float average(int a,int b,int c);

float average(int a,int b,int c)
{
  return (a+b+c)/3.0;
}

int main()
{
  int a,b,c;
  printf("Enter the 3 numbers for average:");
  scanf("%d %d %d",&a,&b,&c);
  printf("The average of a,b,c are:%f",average(a,b,c));
  return 0;
}*/
//program:a function to convert Celsius temperature into Fahrenheit.
/*#include<stdio.h>

float c2f(float);
float c2f(float c)
{
  //?return ((9.0/5.0)*c)+32;
  return ((9.0*c)/5.0)+32;
}
int main()
{
  float c;
  printf("Enter Temperature in C:");
  scanf("%f",&c);
  //? we can use %.2f for using for only two slots after point.
  printf("Temperature of %.2f degree celsius in Fahrenheit:%.2f degree",c,c2f(c));
  return 0;
}*/
//program: function to calculate force of attraction on a body of mass ‘m’ exerted by earth. Consider g = 9.8m/s2.
/*#include<stdio.h>
float force(float mass);
float force(float mass)
{
  return mass*9.8;
}

int main()
{
  float mass;
  printf("Enter the object mass(In kg):");
  scanf("%f",&mass);
  printf("force of attraction on a body of mass %.2f [kg] exerted by earth is:%.2f",mass,force(mass));
  return 0;
}*/
//program:using recursion to calculate nth element of Fibonacci series.
/*#include<stdio.h>

int fibonacci(int);
int fibonacci(int n)
{
  //? we have to use if statement for 1 st and 2nd element because there is no -1 or 0 th element in fibonacci series.
  //? fibonacci series formula=fibonacci(n-1)+fibonacci(n-2);
  if(n<=0)
  return 0;
  else if(n==1 || n==2)
  return n-1;
  else
  return fibonacci(n-1)+fibonacci(n-2);
}
int main()
{
  int n;
  printf("Enter the no. of element required for fibonacci series:");
  scanf("%d",&n);
  printf("using recursion %d element of Fibonacci series is:%d",n,fibonacci(n));
  return 0;
}*/
//program:following line produce in a C program:
/*#include <stdio.h>

int main(){
    int a = 4; 
    printf("%d %d %d \n", a, ++a, a++);
    // 6 6 4
    // 4 5 5
    return 0;
}*/
//program:e a recursive function to calculate the sum of first ‘n’ natural numbers
/*#include <stdio.h>


int sum_natural(int);

int sum_natural(int n){
    if(n==1){
        return 1;
    }
    //? sum_natural(n) = 1 + 2 + 3 + 4 + 5 + ... n-1 + n;
    //? sum_natural(n) = sum(n-1) + n;
    return sum_natural(n-1) + n;

}
int main(){
    printf("The sum of first 5 natural numbers is %d", sum_natural(5));
    return 0;
}*/
//program: a recursive function to calculate the sum of first ‘n’ natural numbers.
/*#include<stdio.h>

int sum_natural(int);
int sum_natural(int n)
{
  if (n==1)
  return 1;
  else
    //? sum_natural(n) = sum(n-1) + n;
    return sum_natural(n-1)+n;
}
int main()
{
  int n;
  printf("Enter the element for calculating sum:");
  scanf("%d",&n);
  printf("The sum of %d th term is:%d",n,sum_natural(n) ); 
  return 0;
}*/
//! program:using function to print the following pattern (first n lines)
        //? *
        //? ***
        //? *****

/*#include<stdio.h>

void print_pattern(int);
void print_pattern(int n)
{
  for (int i = 0; i < n; i++)
  {
     //? no_of_stars = (2*i+1).
    //? This for loop prints (2*i+1) stars. 
   for (int j = 0; j < i*2+1; j++)
   {
    printf("*");
   }
   printf("\n");
  }

}

int main()
{
  int n;
  printf("Enter the no. of rows for pattern:");
  scanf("%d",&n);
  print_pattern(n);
  return 0;
}*/

//! program:using function to print the following pattern (first n lines)
      //? * 
      //? **
      //? ***
/*#include<stdio.h>
void print_pattern(int);

void print_pattern(int n)
{
  for (int i = 0; i < n; i++)
  {
    //? This for loop prints (2+1) stars.
    for (int j = 0; j < i+1; j++)
    {
      printf("*");
    }
    printf("\n");
  }
  
}

int main()
{
  int n;
  printf("Enter the no. of rows for pattern:");
  scanf("%d",&n);
  print_pattern(n);
  return 0;
}*/
//! program:using function to print the following pattern (first n lines)
        //?     *
        //?   * *
        //? * * *
/*#include<stdio.h>
void print_pattern(int);

void print_pattern(int rows)
{
  for (int i = 0; i < rows; i++)
  {
    //? this loop for creating space in rows.
    for (int space = 0; space <2*(rows-i)+1; space++)
    {
      printf(" ");
    }
    //? This for loop prints  stars.
    for (int j = 0; j <= i; j++)
    {
      printf("* ");
    }
    printf("\n");
  }
  
}

int main()
{
  int rows;
  printf("Enter the no. of rows for pattern:");
  scanf("%d",&rows);
  print_pattern(rows);
  return 0;
}*/
//! program:using function to print the following pattern (first n lines)
      //?   *
      //?  * *
      //? * * *
/*#include<stdio.h>

int print_pattern(int);
int print_pattern(int rows)
{

}
int main()
{
  int rows;
  printf("Enter the no. of rows:");
  scanf("%d",&rows);
  print_pattern(rows);
  return 0;
}*/
//! program:using function to print the following pattern (first n lines).
      //?  * * * 
      //?   * * 
      //?    *   

  /*#include<stdio.h>
  
  int print_pattern(int);
  int print_pattern(int rows)
  {
    //?  Loop for each row
    for (int i = rows; i >= 1; --i)
    {
      //?  Print spaces to shift the pyramid to the right
      for (int space = 1; space <=rows-i;space++)
      {
        printf(" ");
      }
      //?  Print stars in decreasing order
      for (int j = 1; j <= i; j++)
      {
        printf("* ");
      }
      printf("\n");
    }
    
  }
  int main()
  {
    int rows;
    printf("Enter the no.of rows:");
    scanf("%d",&rows);
    print_pattern(rows);
    return 0;
  }*/
 //! program:using function to print the following pattern (first n lines).
          //?   * * *
          //?     * *
          //?       *

  /*#include<stdio.h>
  
  int print_pattern(int);
  int print_pattern(int rows)
  {
      for (int i = 0; i < rows; i++) {
        // Print leading spaces
        for (int j = 0; j < i; j++) {
            printf("  "); // Two spaces for proper alignment
        }
        
        // Print stars with spaces between them
        for (int k = 0; k < rows - i; k++) {
            printf("* ");
        }

        // Move to the next line
        printf("\n");
    }
  }
  int main()
  {
    int rows;
    printf("Enter the no. of rows:");
    scanf("%d",&rows);
    print_pattern(rows);
    return 0;
  }*/

// program: Basic knowledge for pointer.

/*#include<stdio.h>

int main()
{
  int i=63;
  //? j is a pointer pointing to i (j is an integer pointer)
  int *j;
  //?  &j is the address for integer i; 
  j=&i;
  int k=72;
  printf("Address of i is %u\n",&i);
  printf("address of i is %u\n",j);
  printf("Address of k is %u\n",&k);
  printf("Address of i is %p\n",&i);
  printf("address of i is %p\n",j);
  printf("Address of k is %p\n",&k);

//? this is syntax for printing the value of address:*(&i).
  printf("The value at address j is %d\n", *(&i));
  return 0;
}*/

//program:OTHER types in pointer.
/*#include<stdio.h>

int main()
{
  char i='A';
  char* j=&i;
  
  float k=1.57;
  float *k1=&k;

  printf("The address of I is: %p\n",&i);
  printf("The address of I is: %p\n",j);
  printf("The address of K is: %p\n",k1);

  printf("The value of address j is:%d",*(&i));


  return 0;
}*/

//program:for getting address of a address and print values.
/*#include<stdio.h>

int main()
{
  int i=6;
  int *j=&i;
  int **k=&j;

  printf("The address of I is:%d\n",&i);
  printf("The address of I is:%d\n",j);
  printf("The address of I is:%d\n",k);
  
  printf("The value of I is:%d\n",*(&i));
  printf("The value of I is:%d\n",**(&j));
  
  return 0;
}*/

//program:Call by value.

/*#include<stdio.h>


  int sum(int,int);

  int sum(int a,int b)
  {
   a=6;
   return a+b;

   
  }

#include<stdio.h>

int main()
{
  int x=1,y=6;
  printf("The sum of 1 and 6 is:%d\n",(Sumx ,))
  return 0;
}*/
//program:write a code for trinity viara false saq 

#include<stdio.h>

int main()
{
  int a=10,b=20;
  printf("The both numbers are: %d %d",a,b);
  return 0;
}

 #include<stdio.h>
 
 int main()
 {
  int a=78,B=85;
  INT J
  return 0;
 }